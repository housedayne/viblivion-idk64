# idk64

A personal fork of [viblivion](https://github.com/new-coke/viblivion), the native 64-bit port of The Elder Scrolls IV:
Oblivion. It adds new gameplay features inside the engine itself, with no plugins to install, and a launcher to set them
up.

You need your own copy of the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered. No
game data is included.

![The idk64 launcher, open on the Camera settings](docs/launcher.png)

> **Early days:** the additions below are new and have had little testing in play. They are built and tried on Linux only.
> Keep a copy of your saves.

## What idk64 adds

**Camera**
- **First-person body:** look down and see your own body and legs.
- **Free camera:** in third person the mouse circles your character. Face where the camera looks, or run whichever way
  you press.

**Movement**
- **Diagonal movement:** legs turn toward the way you walk, while the chest keeps facing ahead.
- **Head tracking:** your character's head follows the free camera.
- **Weapon inertia:** in first person your arms and weapon lag behind when you turn, and bob as you walk.

**Physics**
- **Player physics (off by default):** movement with momentum. You can steer in the air and carry speed from jump to
  jump, and hard landings slow you down. Choose Responsive, Grounded or Heavy, or tune it yourself.

**Combat**
- **Bow draw cancel:** press Ready Weapon (R) while drawing a bow to put the arrow back without shooting.
- **Decapitation:** a killing blow can take an NPC's head. Choose the chance, the weapons that can do it and how long
  heads stay.

**World**
- **Mod files win, like in Skyrim:** loose files always beat archives, and a later plugin's .bsa beats earlier ones and
  the game's own. No file dates or archive invalidation needed, as with SkyBSA.
- **Visible weapons:** weapons and a shield on your quick keys that you aren't using show on your body: both hips,
  two spots on the back and a shield on the back, each one optional and adjustable. NPCs carry their best other weapons
  the same way.
- **Update button:** on the launcher's Start page: a download gets the latest release from GitHub; a build from a
  git checkout pulls and builds again. Then it restarts the launcher.
- **Parallax everywhere:** parallax texture packs work without patched meshes. An object gets parallax when the alpha of
  its texture holds a height map; masks, glow maps, skin and hair are left alone.
- **Distant grass:** grass goes on past the game's own, out to 8 squares of land, from the author's GrassLOD mod. Make
  its maps once with the button on the launcher's Distant grass page. See docs/GRASS_LOD.md.
- **No lines in distant land:** the seams between squares of distant terrain are gone, as with LOD Seams Be Gone.

**HUD**
- **HUD editor:** press F10 while you play to move, resize or hide the bars, icons, compass, spell bar and mods' widgets
  with the mouse.
- **Spell bar:** 30 spells on Shift, Ctrl and Alt with 1 to 0. Tap to cast, hold to store the selected spell.
  All keys can be changed.
- **HUD Framework:** add your own bars and texts with a text file, or from a mod's scripts. See
  [docs/HUD_FRAMEWORK.md](docs/HUD_FRAMEWORK.md).

**Sleep, wait and magic menus**
- **Faster sleeping and waiting:** a tenth of a second for each hour instead of a full one, or any time you choose.
- **Forget spells:** point at a spell or power in the magic menu and press Delete. The game asks first.

**Mods that need OBSE plugins**
- **MenuQue:** its script commands, menu events, extra fonts and extra texts are built in. A few rarely used parts are
  missing; see [docs/OBSE_PLUGINS.md](docs/OBSE_PLUGINS.md).
- **Blockhead:** men and women can have different heads, and mods can change the look and animations of single characters.
  Oblivion Character Overhaul 2 and the mods built on it need this.
- **EditorIDMapper:** the game remembers every object's editor name, so scripts and the console can use it.

**Menus**
- **Keyboard menus:** move through menus with WASD, select with E, go back with Q, and change tabs with Z and C. All of
  the keys can be changed.

**Launcher (Linux)**
- Looks like a PC utility from the early 2000s, with a little LCD that shows whether the game is ready and how many
  mods are on.
- Finds your Oblivion folder and checks that the game can start.
- Changes picture and control settings and everything idk64 adds, and keeps a copy of your original Oblivion.ini.
- Starts the game straight from the build folder, so nothing has to be copied into Oblivion's folder.
- Plays with your [Mod Organizer 2](https://github.com/ModOrganizer2/modorganizer) mods: choose the MO2 folder and a
  profile on the Mods tab. See [Mods from MO2](#mods-from-mo2).
- Collects the logs into one file when something goes wrong.

Every addition can be turned off, in the launcher or in Oblivion.ini.

## What comes from viblivion

- Native 64-bit on Vulkan, so big mod lists no longer run out of memory.
- No frame cap, with stable physics at any frame rate, and fewer open-world stutters.
- Resolution scale, adaptive resolution and UI scale, with video settings that apply live.
- HDR and anti-aliasing together.
- Controller support in every menu.
- OBSE script mods work without OBSE. OBSE plugins (.dll) don't load, because they patch the original 32-bit program;
  idk64 has a few of them built in.

viblivion also runs on Windows, macOS and Nintendo Switch. idk64 keeps that code, but its additions haven't been tried
there. For ready-made downloads of the original port, see
[viblivion's releases](https://github.com/new-coke/viblivion/releases). They don't include anything idk64 adds.

## Download

Linux downloads are on the [releases page](https://github.com/housedayne/viblivion-idk64/releases). Extract one into
your Oblivion folder and run `./idk64-launcher`; its Update button gets new versions.

## Build and play on Linux

To build it yourself, you need Vulkan 1.2, Git, Python 3, CMake, Ninja, Clang, LLD, SDL2, OpenAL Soft, FFmpeg and
shaderc, with their development files. The launcher's Update button then pulls and rebuilds.

```sh
git clone https://github.com/housedayne/viblivion-idk64.git
cd viblivion-idk64
python3 toolchain/tools/get_deps.py
cmake -G Ninja -B build/linux-dev -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build/linux-dev
./build/linux-dev/idk64-launcher
```

The first build takes a while. Later ones only rebuild what changed. To build just the launcher, add
`--target idk64-launcher` to the build command.

For other platforms, see viblivion's
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project).

## Saves and settings

idk64 uses the original game's saves, Oblivion.ini and Plugins.txt. For a Steam install on Linux they are in the game's
Proton prefix, otherwise in the game folder. If an earlier build made `~/.local/share/viblivion`, that folder is used
instead, and `VIBLIVION_USER_DIR` overrides all of these.

Before its first change the launcher copies Oblivion.ini to `Oblivion.ini.before-launcher`. Ctrl and + or - make the
launcher bigger or smaller.

To show your own picture at the top of the launcher, press **Change picture...** on it or drop a PNG, JPG or BMP file onto
the window.

Every setting is listed in [docs/SETTINGS.md](docs/SETTINGS.md).

## Mods from MO2

The game on Linux can load mods from their own folders, without copying them into Data. On the launcher's **Mods** tab,
choose your Mod Organizer 2 folder (the one with `mods` and `profiles`) and a profile. Each time you press Play, the
launcher reads that profile's mods, plugins and load order.

- You still install and sort mods in MO2. The game never changes the mods; files it makes or changes in Data go to MO2's
  overwrite folder.
- If the profile has its own saves or ini file, those are used. Otherwise the ones of the Proton prefix MO2 is in are used,
  or the game's usual ones when it isn't in one.
- OBSE plugins (.dll) don't load. The Mods tab names the mods that have one the game doesn't replace. You can leave
  MenuQue, EditorIDMapper, Blockhead, LOD Seams Be Gone, HUD Framework,
  Forget Spell and Faster Sleep Wait turned on; their own files are ignored.
- Root Builder mods, which put files next to the game program, aren't supported.

## Credits

- [viblivion](https://github.com/new-coke/viblivion) by new-coke: the 64-bit port this is built on.
- [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno): the
  decompilation behind it. All decompilation credit goes to that project.
- DiaMoveOBSE, from DiaMoveNVSE by cOJzZ (public domain): diagonal movement, free camera and head tracking.
- Player Physics for Fallout: New Vegas by [AltimorTASDK](https://github.com/AltimorTASDK/fnv-player-physics) and
  [victorkozhokin](https://github.com/victorkozhokin/fnv-player-physics): the idea behind player physics. The code here is
  separate.
- [Faster Sleep Wait](https://www.nexusmods.com/oblivion/mods/50517) by lStewieAl: the idea behind the faster sleep and wait
  menu.
- MenuQue by kyoma, [EditorIDMapper](https://github.com/googlepox/EditorIDMapper) by googlepox and LOD Seams Be Gone by
  slowpard: what the built-in versions do comes from them. The code here is separate.
- [Dear ImGui](https://github.com/ocornut/imgui) and [SDL](https://www.libsdl.org): the launcher's interface, and ImGui also
  the HUD Framework's. Its fonts are
  [DejaVu](https://dejavu-fonts.github.io), and [stb_image](https://github.com/nothings/stb) reads the pictures.

This is an unofficial fan project, not connected to or endorsed by Bethesda Softworks or the viblivion team. The Elder
Scrolls and Oblivion are trademarks of their owners.
