<div align="center">

# idk64 (Viblivion Fork)

A personal fork of [viblivion](https://github.com/new-coke/viblivion), the native 64-bit Vulkan port of
*The Elder Scrolls IV: Oblivion*, with new features built straight into the engine and a launcher to set them up. I personally decided to build something out of this and along with necessary improvements for vanilla game. It's meant to be a full Vanilla+ experience with modding support in mind, especially MO2. This fork will work with your MO2 Oblivion mod folder. No additional settings or editing is necessary.

OBSE Plugins (.dlls) are not compatible with the 64 bit version but with this fork, nearly all necessary plugins are built-in.

[![Latest release](https://img.shields.io/github/v/release/housedayne/viblivion-idk64?label=download&color=2b6cb0)](https://github.com/housedayne/viblivion-idk64/releases/latest)
![Platform](https://img.shields.io/badge/platform-Linux%20%7C%20Windows-informational)
![Renderer](https://img.shields.io/badge/renderer-Vulkan-ac162c)

[Download](#download) · [Features](#features) · [Build it yourself](#build-it-yourself) · [Mods from MO2](#mods-from-mo2) ·
[Settings](docs/SETTINGS.md)

![The idk64 launcher, open on the Camera settings](docs/launcher.png)

</div>

> [!NOTE]
> You need your own copy of the **original 2006 Oblivion** (Game of the Year Deluxe, Steam or GOG). Oblivion Remastered
> won't work, and no game data is included.

> [!WARNING]
> **Too Early.** This fork is built on Viblivion. I had encountered a few bugs like high fps and lockpicking issues, they are now fixed and the game is almost fully playable. There are also new features and currently, this project needs a lot of testing. Linux and Windows versions are both playable; Windows has had less testing.
> Keep a copy of your saves.

## Download

Get the latest archive for your system from the
[releases page](https://github.com/housedayne/viblivion-idk64/releases/latest).

**Linux**

1. Extract `idk64-*-linux-x86_64.tar.gz` into your Oblivion folder, next to `Data`:
   ```sh
   tar -xzf idk64-*-linux-x86_64.tar.gz -C /path/to/Oblivion
   ```
2. Run `./idk64-launcher`, check the **Start** page and press **Play**.
3. (OPTIONAL) You can also launch it from Steam with a simple argument.

Needs Vulkan 1.2 and glibc 2.35 or newer (Ubuntu 22.04, Debian 12, Fedora 36 or later).

**Windows**

1. Extract `idk64-*-windows-x64.zip` into your Oblivion folder, next to `Oblivion.exe` and `Data`.
2. Run `idk64-launcher.exe`, check the **Start** page and press **Play**. `Oblivion64.exe` starts the game without it.

Needs Vulkan 1.2 and Windows 10 version 1803 or later. The distant grass map maker isn't in the Windows launcher yet;
maps made on Linux work.

New versions arrive through the launcher's **Update** button on both systems.

## Features

Every feature can be turned off or tuned on the launcher's **Settings** tab, or in Oblivion.ini.

### ⚔️ Combat

| | |
|---|---|
| **Visible weapons** | Weapons and a shield on your quick keys that you aren't holding show on your body: on both hips, in two spots on the back, and a shield on the back. Each spot is optional and adjustable. NPCs carry their best other weapons too. |
| **Bow draw cancel** | Press Ready Weapon (R) while drawing a bow to lower it without shooting. |
| **Skyrim-style archery** | Zoom with Block while aiming, faster and flatter arrows, headshots, x3 sneak shots, slower walking with a bow drawn. One switch turns it all off. |
| **Steady enemies at high frame rates** | The combat AI rolls its dice (attack, leap, shoot, dodge, stop blocking) at most 30 times a second, so enemies don't attack and leap back to back at 144 FPS. |
| **Decapitation** | A killing blow can sever the head. Choose the chance, which weapons can do it, and how long heads last. |

### 🍖 Survival mode

| | |
|---|---|
| **Hunger, thirst and tiredness** | Optional. Eat, drink and sleep, or your attributes drop, and with them your fatigue and magicka regeneration. It never kills you. Vanilla food and drinks count, and every rate and penalty can be changed. |
| **Water and bottles** | Drink from lakes and rivers with a key, and fill the empty bottles your drinks leave behind. |
| **Camping** | Gather firewood, build campfires, pitch tents and lay out bedrolls, made from wood and pelts or bought from merchants. Sleeping outside rests you less and can bring trouble; a tent and a fire help. |
| **Cooking** | At a campfire or fireplace, cook raw food into meals with recipes, as at Fallout: New Vegas's campfires. Meals fill hunger far better than raw food; soups and stews quench thirst too. |
| **Woodcutting and crafting** | Chop firewood from trees with an axe; craft torches, and arrows from firewood and old weapons melted down. |
| **Alchemy bench** | Build a bench anywhere, at camp or at home, like Fallout 4's workbenches: it stores ingredients and apparatus, and you make potions from what it stores. |

### 🎥 Camera and movement

| | |
|---|---|
| **First-person body** | Look down and see your own body and legs. Hoods, helmets and what hangs on your back stay out of the view. |
| **Arms and weapon field of view** | Your first-person hands and weapon can keep a field of view of their own. |
| **Weapon inertia** | In first person your arms and weapon trail behind when you turn, and bob as you walk. |
| **Free camera** | In third person the mouse moves the camera around your character. Face where the camera looks, or run whichever way you press. |
| **Diagonal movement** | Legs turn toward the way you walk while the chest keeps facing ahead. |
| **Head tracking** | Your character's head follows the camera. |
| **Player physics** | Movement with momentum (off by default): steer in the air, carry speed from jump to jump, feel hard landings. Pick Responsive, Grounded or Heavy, or tune it yourself. |

### 🌄 Graphics

| | |
|---|---|
| **Distant grass** | Grass reaches far past the game's own, out to 8 land squares, from the GrassLOD mod. Make its maps once with the button on the launcher's Graphics page. [More](docs/GRASS_LOD.md) |
| **Parallax everywhere** | Parallax texture packs work without patched meshes: an object gets parallax when its texture holds a height map. The ground too. |
| **Sun shadows** | The world casts sun shadows, trees and their leaves included, fading out at dusk. Choose the distance, detail and how often they redraw. |
| **Ambient occlusion and contact shadows** | Corners, creases and the ground under objects darken, and small things cast short shadows. |
| **LOD Seam Be Gone** | No more lines between the squares of distant land. |
| **All graphics options in one place** | HDR, bloom, texture quality, anti-aliasing, shadows, water and draw distances on the launcher's Graphics page. |

### 🔊 Sound

| | |
|---|---|
| **Reverb** | Sounds echo like the place you're in: long and hollow in caves, stony in forts and ruins, short in houses, open outdoors. Each kind of place has its own strength. |

### 🧭 HUD and menus

| | |
|---|---|
| **HUD editor** | Press F10 while you play to move, resize or hide the bars, icons, compass, spell bar and mods' widgets with the mouse. |
| **Spell bar** | 30 spells on Shift, Ctrl and Alt with 1 to 0. Tap to cast, hold to store the selected spell. Every key can be changed. |
| **Skill notices** | An animated Skyrim-style notice when a skill rises, and progress bars for skills as you use them; both move with F10. |
| **Survival bars** | Hunger, thirst and tiredness as bars in the game's own style, in colours you choose. |
| **HUD Framework** | Add your own bars and texts with a text file or from a mod's scripts. [More](docs/HUD_FRAMEWORK.md) |
| **Keyboard menus** | Move through menus with WASD, select with E, go back with Q, change tabs with Z and C. |
| **Faster sleeping and waiting** | A tenth of a second per hour instead of a full second, or any speed you choose. |
| **Keyboard lockpicking** | Pick locks with the keyboard: A and D (or the arrows) move between tumblers, W lifts the pick, E or Space sets the tumbler. The mouse still works. |
| **Forget spells** | Point at a spell or power in the magic menu and press Delete. |

### 🧩 Mods

| | |
|---|---|
| **Mod files win, like in Skyrim** | Loose files take precedence over archives, and a plugin's archive over the game's and earlier plugins'. No file dates or archive invalidation, as with SkyBSA. |
| **Mod Organizer 2, without copying** | Pick your MO2 folder and profile in the launcher and the game loads mods from their own folders, on Linux and Windows. [More](#mods-from-mo2) |
| **OBSE plugins built in** | MenuQue, Blockhead (needed by Oblivion Character Overhaul 2) and EditorIDMapper work out of the box. [More](docs/OBSE_PLUGINS.md) |

### 🖥️ The launcher

A small program in the style of an early-2000s PC utility, with an LCD that shows whether the game is ready.

- Finds your Oblivion folder and checks that the game can start.
- Every setting of the game and of idk64, with a backup of your original Oblivion.ini.
- Plays with your Mod Organizer 2 profiles.
- Updates idk64 with one button.
- Collects the logs into one file when something goes wrong.
- Your own picture at the top: press **Change picture...** or drop an image onto the window.

### From viblivion

Everything the port underneath already does:

- **Native 64-bit on Vulkan**, so big mod lists no longer run out of memory.
- **No frame cap**, with stable physics at any frame rate, and fewer open-world stutters.
- **Resolution scale, adaptive resolution and UI scale**, with video settings that apply live.
- **HDR and anti-aliasing together.**
- **Controller support** in every menu.
- **OBSE script mods work without OBSE.** OBSE plugins (.dll) don't load, because they patch the original 32-bit
  program; idk64 has a few of them built in.

viblivion also runs on macOS and Nintendo Switch. idk64 keeps that code, but its additions haven't been tried there.

## Build it yourself

You need Vulkan 1.2, Git, Python 3, CMake, Ninja, Clang, LLD, SDL2, OpenAL Soft, FFmpeg and shaderc, with their
development files.

```sh
git clone https://github.com/housedayne/viblivion-idk64.git
cd viblivion-idk64
python3 toolchain/tools/get_deps.py
cmake -G Ninja -B build/linux-dev -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++
cmake --build build/linux-dev
./build/linux-dev/idk64-launcher
```

The first build takes a while; later ones only rebuild what changed. In a build like this, the launcher's **Update**
button pulls the latest changes and builds again. To build only the launcher, add `--target idk64-launcher`.

On Windows, with Visual Studio 2022's C++ tools, Python 3 and the Vulkan SDK, run
`python toolchain\tools\get_deps.py` once, then `python toolchain\build_x64.py --link` builds the game and the launcher
into `build\x64`. For other platforms, see viblivion's
[Building the project](https://github.com/new-coke/viblivion/wiki/Building-the-project).

## Mods from MO2

On the launcher's **Mods** tab, choose your Mod Organizer 2 folder (the one with `mods` and `profiles`) and a profile.
Each time you press **Play**, the launcher reads that profile's mods, plugins and load order, and the game loads the mods
from their own folders.

- You still install and sort mods in MO2. The game never changes them; files it creates or changes in Data go to MO2's
  overwrite folder.
- If the profile has its own saves or ini file, those are used. Otherwise the game's usual ones are (on Linux, those in
  MO2's Proton prefix if there is one).
- OBSE plugins (.dll) don't load, and the Mods tab names the mods that need one. You can leave MenuQue, EditorIDMapper,
  Blockhead, LOD Seams Be Gone, HUD Framework, Forget Spell, Faster Sleep Wait, SkyBSA and GrassLOD turned on: idk64
  does their job and ignores their files.
- Root Builder mods, which put files next to the game program, aren't supported.

## Saves and settings

idk64 uses the original game's saves, Oblivion.ini and Plugins.txt. For a Steam install on Linux they're in the game's
Proton prefix, otherwise in the game folder. If an earlier build made `~/.local/share/viblivion`, that folder is used
instead, and `VIBLIVION_USER_DIR` overrides all of these.

Before its first change, the launcher copies Oblivion.ini to `Oblivion.ini.before-launcher`. Ctrl with + or - makes the
launcher bigger or smaller. Every setting is listed in [docs/SETTINGS.md](docs/SETTINGS.md).

## Credits

- [viblivion](https://github.com/new-coke/viblivion) by new-coke: the 64-bit port idk64 is built on.
- [tes4decomp-public](https://github.com/SurDno/tes4decomp-public) by [SurDno](https://github.com/SurDno): the
  decompilation behind it. All decompilation credit goes to that project.
- GrassLOD by housedayne: distant grass, built in.
- DiaMoveOBSE, from DiaMoveNVSE by cOJzZ (public domain): diagonal movement, free camera and head tracking.
- Player Physics for Fallout: New Vegas by [AltimorTASDK](https://github.com/AltimorTASDK/fnv-player-physics) and
  [victorkozhokin](https://github.com/victorkozhokin/fnv-player-physics): the idea behind player physics. The code here
  is separate.
- [Faster Sleep Wait](https://www.nexusmods.com/oblivion/mods/50517) by lStewieAl: the idea behind faster sleeping and
  waiting.
- MenuQue by kyoma, [EditorIDMapper](https://github.com/googlepox/EditorIDMapper) by googlepox, LOD Seams Be Gone by
  slowpard, and SkyBSA: what the built-in versions do comes from them. The code here is separate.
- [Dear ImGui](https://github.com/ocornut/imgui) and [SDL](https://www.libsdl.org): the launcher's interface, and ImGui
  also the HUD Framework's. Fonts: [DejaVu](https://dejavu-fonts.github.io). Pictures:
  [stb_image](https://github.com/nothings/stb).

<sub>An unofficial fan project, not connected to or endorsed by Bethesda Softworks or the viblivion team. The Elder
Scrolls and Oblivion are trademarks of their owners.</sub>
