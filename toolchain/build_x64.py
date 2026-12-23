# Native x64 build with VS2022 (MSVC 14.4x), driven by the VS2005/VS2003 .vcproj files.
#   python -I toolchain\build_x64.py                    compile what is out of date
#   python -I toolchain\build_x64.py -p NiMain,BSShared only these projects
#   python -I toolchain\build_x64.py -f TESForm         only files whose path contains "TESForm"
#   python -I toolchain\build_x64.py --link             also archive libs and link build\x64\Oblivion.exe
#   python -I toolchain\build_x64.py --clean            delete build\x64 first
# Builds the SDL2/OpenAL platform layer (deps from toolchain\tools\get_deps.py) and copies SDL2.dll and
# OpenAL32.dll next to the exe. VIBLIVION_SDL=0 builds the DirectX/Win32 platform into build\x64-win32.
# SDL builds also get the controller-driven menus. Their DLLs go in build\x64\viblivion: the exe
# delay-loads them and loads DLLs only from there and System32 (PlatformSDL.cpp), never from the game folder.
# Uses each vcproj's includes, defines, EH/RTTI and per-file settings; incremental via /sourceDependencies.
# Results: build\x64\report.json and build\x64\<project>\log\*.log.
# No DirectX SDK: the D3D9 vocabulary and D3DX math come from src/RHI (D3D9Defs.h, D3DXMath.h).
import argparse, glob, hashlib, json, os, re, shutil, subprocess, sys, time
import xml.etree.ElementTree as ET
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TC = os.path.join(ROOT, 'toolchain')
SDL = (os.environ.get('VIBLIVION_SDL') or os.environ.get('TES4_SDL')) != '0'   # TES4_SDL: the old name
OUT = os.path.join(ROOT, 'build', 'x64' if SDL else 'x64-win32')
EXTRA_DEFINES = ['VIBLIVION', 'VIBLIVION_OBSE', '_WIN32_WINNT=0x0601', 'WINVER=0x0601']
DEPS = os.path.join(TC, 'deps')
SDL_DIR = os.path.join(DEPS, 'SDL2-2.30.12')
OAL_DIR = os.path.join(DEPS, 'openal-soft-1.25.2-bin')
SDL_INCLUDES = [os.path.join(SDL_DIR, 'include'), os.path.join(OAL_DIR, 'include'), os.path.join(DEPS, 'minimp3-48e3a08')]
# OpenAL Soft's own import library is MinGW's, which link.exe cannot delay-load: link_all makes one from its .def.
OAL_DEF = os.path.join(OAL_DIR, 'libs', 'Win64', 'OpenAL32.def')
SDL_LIBS = [os.path.join(SDL_DIR, 'lib', 'x64', 'SDL2.lib'), os.path.join(OUT, 'lib', 'OpenAL32.lib')]
SDL_DLLS = {'SDL2.dll': os.path.join(SDL_DIR, 'lib', 'x64', 'SDL2.dll'),
            'OpenAL32.dll': os.path.join(OAL_DIR, 'bin', 'Win64', 'soft_oal.dll')}
if SDL:
    EXTRA_DEFINES.append('VIBLIVION_SDL')   # also the 360 pad UI code, fed by SDL game controllers
# NO_STRICT: hkBsdSocket passes void* as HWND (as in build_havok.py).
FILE_DEFINES = {'hkBsdSocket.cpp': ['NO_STRICT']}
# Movies play through FFmpeg (minimal LGPL shared build from tools/build_ffmpeg.py); only these files see its headers.
FFMPEG = os.path.join(TC, 'ffmpeg')
FFMPEG_FILES = ('BinkFFmpeg.cpp', 'MovieDecoder.cpp')
FFMPEG_LIBS = ('avformat', 'avcodec', 'avutil', 'swscale')


def load_env():
    cache = os.path.join(OUT, 'env.json')
    if os.path.exists(cache):
        return json.load(open(cache))
    out = subprocess.run(['cmd.exe', '/c', os.path.join(TC, 'vcvars64-dump.cmd')], capture_output=True, text=True).stdout
    env = dict(l.split('=', 1) for l in out.splitlines() if '=' in l and not l.startswith('='))
    if 'VCToolsInstallDir' not in env:
        sys.exit('vcvarsall x64 failed')
    os.makedirs(OUT, exist_ok=True)
    json.dump(env, open(cache, 'w'), indent=0)
    return env


def projects():
    """(name, vcproj path, configuration) for every project in Oblivion.sln and Havok.sln."""
    res = []
    for sln, cfg in (('Havok.sln', 'Release|Win32'), ('Oblivion.sln', 'Release GOG|Win32')):
        text = open(os.path.join(ROOT, sln), encoding='utf-8-sig').read()
        for name, path in re.findall(r'Project\("[^"]*"\) = "([^"]+)", "([^"]+\.vcproj)"', text):
            res.append((name, os.path.join(ROOT, path), cfg))
    return res


def truthy(v):
    return v is not None and v.lower() in ('true', '1')


def cl_flags(t):
    # /Zc:threadSafeInit-: VS2005 local statics (the decomp names their guard variables)
    f = ['/O2', '/Oi', '/GF', '/Gy', '/Z7', '/MT', '/W3', '/bigobj', '/Zc:wchar_t', '/Zc:forScope', '/Zc:threadSafeInit-']
    eh = t.get('ExceptionHandling', '1')
    f.append('/EHsc' if eh in ('1', 'TRUE', 'true', '2') else '/EHs-c-')
    if t.get('RuntimeTypeInfo', 'true').lower() in ('false', '0'):
        f.append('/GR-')
    for d in filter(None, (t.get('PreprocessorDefinitions') or '').split(';')):
        f.append('/D' + d)
    if t.get('CompileAs') == '1':
        f.append('/TC')
    elif t.get('CompileAs') == '2':
        f.append('/TP')
    f += (t.get('AdditionalOptions') or '').split()
    return f


class Unit:
    def __init__(self, project, pdir, src, flags, includes):
        self.project, self.pdir, self.src, self.flags, self.includes = project, pdir, src, flags, includes
        stem = os.path.splitext(os.path.basename(src))[0]
        self.obj = os.path.join(OUT, project, 'obj', stem + '.obj')
        self.log = os.path.join(OUT, project, 'log', stem + '.log')
        self.dep = os.path.join(OUT, project, 'dep', stem + '.json')

    def args(self, cl):
        return ([cl, '/nologo', '/c'] + self.flags + ['/D' + d for d in EXTRA_DEFINES] +
                ['/I' + i for i in self.includes] + ['/Fo' + self.obj, '/sourceDependencies', self.dep, self.src])

    def key(self):
        return hashlib.sha1(' '.join(self.flags + self.includes + EXTRA_DEFINES).encode()).hexdigest()

    def up_to_date(self):
        if not (os.path.exists(self.obj) and os.path.exists(self.dep)):
            return False
        try:
            dep = json.load(open(self.dep, encoding='utf-8', errors='replace'))
        except ValueError:
            return False
        if dep.get('_key') != self.key():
            return False
        t = os.path.getmtime(self.obj)
        files = [self.src] + dep.get('Data', {}).get('Includes', [])
        return all(os.path.exists(p) and os.path.getmtime(p) <= t for p in files)


def collect(selected, file_filter):
    units = []
    for name, vcproj, cfgname in projects():
        rhi = name == 'Oblivion' and (not selected or 'RHI' in selected)
        if selected and name not in selected and not rhi:
            continue
        root = ET.parse(vcproj).getroot()
        cfg = next(c for c in root.iter('Configuration') if c.get('Name') == cfgname)
        tool = next(t for t in cfg.iter('Tool') if t.get('Name') == 'VCCLCompilerTool')
        pdir = os.path.dirname(vcproj)
        inc = [os.path.normpath(os.path.join(pdir, i))
               for i in filter(None, (tool.get('AdditionalIncludeDirectories') or '').split(';'))
               if 'dxsdk_oct2005' not in i] + (SDL_INCLUDES if SDL else [])
        for fe in root.iter('File'):
            rel = fe.get('RelativePath')
            if not rel.lower().endswith(('.cpp', '.c')):
                continue
            attrs = dict(tool.attrib)
            excluded = False
            for fc in fe.iter('FileConfiguration'):
                if fc.get('Name') == cfgname:
                    excluded = truthy(fc.get('ExcludedFromBuild'))
                    for t in fc.iter('Tool'):
                        if t.get('Name') == 'VCCLCompilerTool':
                            attrs.update(t.attrib)
            src = os.path.normpath(os.path.join(pdir, rel))
            if excluded or (selected and name not in selected) or (file_filter and file_filter.lower() not in src.lower()):
                continue
            flags = cl_flags(attrs) + ['/D' + d for d in FILE_DEFINES.get(os.path.basename(src), [])]
            finc = inc
            if os.path.basename(src) in FFMPEG_FILES:
                finc = inc + [os.path.join(FFMPEG, 'include')]
            units.append(Unit(name, pdir, src, flags, finc))
        if rhi:
            units += rhi_units(flags_base=cl_flags(dict(tool.attrib)), inc=inc, file_filter=file_filter)
    return units


# The render hardware interface (src\RHI) and its backends are not in the VS2005 projects (the Vulkan backend
# needs a modern compiler): they build as project "RHI" with the Oblivion project's settings plus C++17 and the
# vendored Vulkan headers, volk and VMA.
RHI_DIR = os.path.join(ROOT, 'src', 'RHI')
THIRD_PARTY = os.path.join(ROOT, 'src', 'ThirdParty')


def rhi_units(flags_base, inc, file_filter):
    extra_inc = [os.path.join(THIRD_PARTY, 'vulkan-headers', 'include'), os.path.join(THIRD_PARTY, 'volk'),
                 os.path.join(THIRD_PARTY, 'vma'), os.path.join(THIRD_PARTY, 'shaderc', 'include')]
    srcs = []
    for d, _, fs in os.walk(RHI_DIR):
        srcs += [os.path.join(d, f) for f in fs if f.endswith(('.cpp', '.c'))]
    srcs.append(os.path.join(THIRD_PARTY, 'volk', 'volk.c'))
    # Dear ImGui without its backends, for the HUD Framework's overlay (src\OBSE\HUDFramework).
    srcs += [os.path.join(THIRD_PARTY, 'imgui', f)
             for f in ('imgui.cpp', 'imgui_draw.cpp', 'imgui_tables.cpp', 'imgui_widgets.cpp')]
    res = []
    for src in sorted(srcs):
        if file_filter and file_filter.lower() not in src.lower():
            continue
        flags = [f for f in flags_base if f not in ('/TC', '/TP')]
        flags += ['/TC'] if src.endswith('.c') else ['/std:c++17', '/Zc:__cplusplus']
        flags += ['/DVK_NO_PROTOTYPES', '/DVK_USE_PLATFORM_WIN32_KHR', '/DNOMINMAX']
        res.append(Unit('RHI', os.path.dirname(src), src, flags, inc + extra_inc))
    return res


ERR = re.compile(r'(?:error|fatal error) (C\d+|LNK\d+):')
WARN = re.compile(r'warning (C\d+):')


def compile_unit(u, cl, env):
    for d in (os.path.dirname(u.obj), os.path.dirname(u.log), os.path.dirname(u.dep)):
        os.makedirs(d, exist_ok=True)
    p = subprocess.run(u.args(cl), cwd=u.pdir, env=env, capture_output=True, text=True, errors='replace')
    out = p.stdout + p.stderr
    open(u.log, 'w', encoding='utf-8').write(out)
    if p.returncode == 0 and os.path.exists(u.dep):
        dep = json.load(open(u.dep, encoding='utf-8', errors='replace'))
        dep['_key'] = u.key()
        json.dump(dep, open(u.dep, 'w', encoding='utf-8'))
    elif os.path.exists(u.obj):
        os.remove(u.obj)
    errors = [l.strip() for l in out.splitlines() if ERR.search(l)]
    warns = WARN.findall(out)
    return {'project': u.project, 'file': os.path.relpath(u.src, ROOT), 'ok': p.returncode == 0,
            'errors': len(errors), 'error_codes': sorted(set(ERR.search(e).group(1) for e in errors)),
            'first_errors': errors[:5], 'warnings': warns}


def run(cmd, env, cwd=None):
    p = subprocess.run(cmd, env=env, cwd=cwd, capture_output=True, text=True, errors='replace')
    return p.returncode, p.stdout + p.stderr


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('-p', '--projects', default='')
    ap.add_argument('-f', '--files', default='')
    ap.add_argument('-j', '--jobs', type=int, default=os.cpu_count())
    ap.add_argument('--link', action='store_true')
    ap.add_argument('--clean', action='store_true')
    a = ap.parse_args()
    if SDL and not all(os.path.exists(p) for p in SDL_INCLUDES + SDL_LIBS[:1] + [OAL_DEF] + list(SDL_DLLS.values())):
        sys.exit(r'VIBLIVION_SDL deps missing: run python -I toolchain\tools\get_deps.py --force')
    if a.clean and os.path.isdir(OUT):
        shutil.rmtree(OUT)
    env = load_env()
    if not os.path.isdir(os.path.join(FFMPEG, 'include')):
        sys.exit('no FFmpeg in toolchain/ffmpeg: run python -I toolchain/tools/build_ffmpeg.py')
    cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
    units = collect(set(filter(None, a.projects.split(','))), a.files)
    todo = [u for u in units if not u.up_to_date()]
    print(f'{len(units)} units, {len(todo)} to compile ({a.jobs} jobs)', flush=True)
    t0 = time.time()
    results = []
    with ThreadPoolExecutor(a.jobs) as ex:
        for i, r in enumerate(ex.map(lambda u: compile_unit(u, cl, env), todo), 1):
            results.append(r)
            if not r['ok']:
                print(f"  FAIL {r['file']}: {r['errors']} errors {r['error_codes']}", flush=True)
                for e in r['first_errors']:
                    print(f'      {e}', flush=True)
            if i % 100 == 0:
                print(f'  {i}/{len(todo)}', flush=True)

    # merge into the persistent report (files not rebuilt keep their last result)
    rpath = os.path.join(OUT, 'report.json')
    report = json.load(open(rpath)) if os.path.exists(rpath) else {}
    for r in results:
        report[r['file']] = r
    json.dump(report, open(rpath, 'w'), indent=1)
    allr = [report.get(os.path.relpath(u.src, ROOT)) for u in units]
    fails = [r for r in allr if r and not r['ok']]
    per = {}
    for r in allr:
        if r:
            s = per.setdefault(r['project'], [0, 0])
            s[0 if r['ok'] else 1] += 1
    codes, wcodes = {}, {}
    for r in allr:
        if not r:
            continue
        for c in r['error_codes']:
            codes[c] = codes.get(c, 0) + 1
        for w in r['warnings']:
            wcodes[w] = wcodes.get(w, 0) + 1
    print(f'compiled {len(todo)} in {time.time() - t0:.0f}s')
    for p_, (ok, bad) in sorted(per.items()):
        print(f'  {p_:22s} ok {ok:4d}  fail {bad:3d}')
    print('error codes (files):', dict(sorted(codes.items(), key=lambda kv: -kv[1])))
    print('64-bit warnings:', {k: wcodes.get(k, 0) for k in ('C4311', 'C4312', 'C4302', 'C4267', 'C4244')})

    if a.link:
        if fails:
            sys.exit(f'{len(fails)} units failed; not linking')
        link_all(units, env)
        if SDL:
            build_launcher(env)
        precompile_shaders(env)


# Build-time SPIR-V of the game's shader packages (build/x64/VkShaders, installed next to the exe) so a first launch
# compiles nothing. Needs the game data: OBLIVION_DIR (skipped without it).
def precompile_shaders(env):
    game = os.environ.get('OBLIVION_DIR', '')
    shaders = os.path.join(game, 'Data', 'Shaders')
    if not game or not os.path.isdir(shaders):
        print('shader precompile skipped (set OBLIVION_DIR to the game folder)')
        return
    tool_dir = os.path.join(TC, 'tools', 'shader_precompile')
    srcs = [os.path.join(tool_dir, 'shader_precompile.cpp'), os.path.join(RHI_DIR, 'Vulkan', 'DxsoTranslator.cpp'),
            os.path.join(RHI_DIR, 'Vulkan', 'ShaderCompiler.cpp')]
    deps = srcs + [os.path.join(RHI_DIR, 'Vulkan', h) for h in ('DxsoTranslator.h', 'ShaderCompiler.h')]
    obj = os.path.join(OUT, 'shader_precompile')
    exe = os.path.join(obj, 'shader_precompile.exe')
    newest = max(os.path.getmtime(f) for f in deps)
    if not os.path.exists(exe) or os.path.getmtime(exe) < newest:
        os.makedirs(obj, exist_ok=True)
        cl = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64', 'cl.exe')
        code, out = run([cl, '/nologo', '/std:c++17', '/O2', '/EHsc', '/MT', '/DNOMINMAX', '/I' + os.path.join(RHI_DIR, 'Vulkan'),
                         '/I' + os.path.join(THIRD_PARTY, 'shaderc', 'include'), '/Fo' + obj + os.sep, '/Fe' + exe] + srcs, env)
        if code:
            sys.exit(f'shader_precompile build failed: {out[-3000:]}')
    dst = os.path.join(OUT, 'VkShaders')
    stamp = os.path.join(dst, 'stamp.txt')
    key = f'{os.path.getmtime(exe)}|' + '|'.join(f'{f}:{os.path.getsize(os.path.join(shaders, f))}'
                                                  for f in sorted(os.listdir(shaders)) if f.endswith('.sdp'))
    # Pipeline manifest seeded from a suite run (suite.py --seed-pipelines); the game prewarms its entries.
    manifest = os.path.join(OUT, 'pipelines.manifest')
    if os.path.exists(manifest):
        key += f'|manifest:{os.path.getsize(manifest)}:{os.path.getmtime(manifest)}'
    if os.path.exists(stamp) and open(stamp).read() == key:
        return
    shutil.rmtree(dst, ignore_errors=True)
    t0 = time.time()
    code, out = run([exe, shaders, dst], env)
    print(out.strip().splitlines()[-1] if out.strip() else 'shader_precompile: no output', f'({time.time() - t0:.0f}s)')
    if code:
        sys.exit('shader precompile failed')
    if os.path.exists(manifest):
        shutil.copy2(manifest, os.path.join(dst, 'pipelines.manifest'))
    open(stamp, 'w').write(key)


def link_all(units, env):
    bindir = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64')
    libdir = os.path.join(OUT, 'lib')
    os.makedirs(libdir, exist_ok=True)
    byproj = {}
    for u in units:
        byproj.setdefault(u.project, []).append(u.obj)
    libs = []
    for proj, objs in byproj.items():
        if proj == 'Oblivion':
            continue
        lib = os.path.join(libdir, proj + '.lib')
        rsp = os.path.join(libdir, proj + '.rsp')
        open(rsp, 'w').write('\n'.join(f'"{o}"' for o in objs))
        code, out = run([os.path.join(bindir, 'lib.exe'), '/nologo', '/MACHINE:X64', '/OUT:' + lib, '@' + rsp], env)
        if code:
            sys.exit(f'lib {proj} failed:\n{out}')
        libs.append(lib)
    if SDL:
        code, out = run([os.path.join(bindir, 'lib.exe'), '/nologo', '/MACHINE:X64', '/NAME:OpenAL32.dll',
                         '/DEF:' + OAL_DEF, '/OUT:' + os.path.join(libdir, 'OpenAL32.lib')], env)
        if code:
            sys.exit(f'OpenAL32 import library failed:\n{out}')
    exe = os.path.join(OUT, 'Oblivion.exe')
    syslibs = ('kernel32 user32 gdi32 advapi32 shell32 ole32 version winmm comctl32 wsock32 uuid dxguid strmiids').split()
    delay = []
    if SDL:
        # Not KnownDLLs, so Windows would look in the game folder first, where mods leave 32-bit DLLs of these names.
        delay = ['SDL2.dll', 'OpenAL32.dll', 'winmm.dll', 'version.dll', 'wsock32.dll']
        delay += sorted(os.path.basename(p) for p in glob.glob(os.path.join(FFMPEG, 'bin', '*.dll')))
        syslibs.append('delayimp')
    else:
        syslibs += ['dinput8', 'dsound']
    rsp = os.path.join(OUT, 'link.rsp')
    open(rsp, 'w').write('\n'.join([f'"{o}"' for o in byproj.get('Oblivion', [])] + [f'"{l}"' for l in libs] +
                                    [l + '.lib' for l in syslibs] + ([f'"{l}"' for l in SDL_LIBS] if SDL else []) +
                                    [f'"{os.path.join(FFMPEG, "lib", l + ".lib")}"' for l in FFMPEG_LIBS] +
                                    [f'"{os.path.join(ROOT, "build", "link", "Oblivion.res")}"']))
    code, out = run([os.path.join(bindir, 'link.exe'), '/nologo', '/MACHINE:X64', '/SUBSYSTEM:WINDOWS', '/DEBUG',
                     '/OPT:REF', '/OPT:ICF', '/MAP:' + os.path.join(OUT, 'Oblivion.map'), '/OUT:' + exe, '@' + rsp] +
                    ['/DELAYLOAD:' + d for d in delay], env)
    open(os.path.join(OUT, 'link.log'), 'w').write(out)
    unresolved = len(re.findall(r'LNK2001|LNK2019', out))
    if code == 0 and 'LNK4199' in out:   # a /DELAYLOAD skipped: that DLL would load at start, from the game folder
        sys.exit('link: ' + ''.join(l for l in out.splitlines(True) if 'LNK4199' in l))
    if SDL and code == 0:
        os.makedirs(os.path.join(OUT, 'viblivion'), exist_ok=True)
        for name, src in SDL_DLLS.items():
            shutil.copy2(src, os.path.join(OUT, 'viblivion', name))
    print(f'link exit {code}; {unresolved} unresolved-symbol errors; log {os.path.relpath(OUT, ROOT)}\\link.log')


# idk64-launcher.exe: src/Launcher with Dear ImGui on SDL2's renderer, like the Linux one. It goes next to the game's
# exe and, as the game does, delay-loads SDL2.dll from the viblivion folder. IDK64_VERSION: the version its updater
# compares with the latest release.
def build_launcher(env):
    bindir = os.path.join(env['VCToolsInstallDir'], 'bin', 'Hostx64', 'x64')
    src, tp = os.path.join(ROOT, 'src', 'Launcher'), os.path.join(ROOT, 'src', 'ThirdParty')
    sources = sorted(glob.glob(os.path.join(src, '*.cpp')) + glob.glob(os.path.join(tp, 'imgui', '*.cpp')) +
                     glob.glob(os.path.join(tp, 'imgui', 'backends', '*.cpp')))
    obj = os.path.join(OUT, 'launcher')
    os.makedirs(obj, exist_ok=True)
    version = os.environ.get('IDK64_VERSION') or 'dev'
    flags = ['/nologo', '/std:c++17', '/O2', '/EHsc', '/MT', '/utf-8', '/W3', '/DNOMINMAX', '/D_CRT_SECURE_NO_WARNINGS',
             '/DVK_NO_PROTOTYPES', '/DSDL_MAIN_HANDLED', f'/DIDK64_VERSION="{version}"',
             '/I' + os.path.join(tp, 'imgui'), '/I' + os.path.join(tp, 'stb'),
             '/I' + os.path.join(tp, 'vulkan-headers', 'include'), '/I' + os.path.join(SDL_DIR, 'include')]
    t0 = time.time()
    objs = []
    with ThreadPoolExecutor(os.cpu_count()) as ex:
        def one(f):
            o = os.path.join(obj, os.path.splitext(os.path.basename(f))[0] + '.obj')
            return o, run([os.path.join(bindir, 'cl.exe'), '/c', f, '/Fo' + o] + flags, env)
        for o, (code, out) in ex.map(one, sources):
            if code:
                sys.exit(f'launcher compile failed:\n{out}')
            objs.append(o)
    exe = os.path.join(OUT, 'idk64-launcher.exe')
    code, out = run([os.path.join(bindir, 'link.exe'), '/nologo', '/MACHINE:X64', '/SUBSYSTEM:WINDOWS',
                     '/ENTRY:mainCRTStartup', '/OPT:REF', '/OPT:ICF', '/OUT:' + exe, '/DELAYLOAD:SDL2.dll',
                     '/MANIFEST:EMBED', '/MANIFESTINPUT:' + os.path.join(src, 'Launcher.manifest')] + objs +
                    [SDL_LIBS[0]] + [l + '.lib' for l in
                                     'delayimp kernel32 user32 gdi32 shell32 ole32 uuid advapi32'.split()], env)
    if code:
        sys.exit(f'launcher link failed:\n{out}')
    print(f'launcher {os.path.relpath(exe, ROOT)} ({time.time() - t0:.0f}s)')


if __name__ == '__main__':
    main()
