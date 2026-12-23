idk64: a fork of viblivion, the native 64-bit port of Oblivion on Vulkan, with features of its own.

- A launcher that sets up Mod Organizer 2 profiles and settings, starts the game and updates idk64.
- Distant grass, parallax on texture packs without patched meshes, mod files that win over the game's archives.
- Visible weapons on the body, bow draw cancel, first person weapon inertia, a movable HUD.
- New in this version: Mod Organizer 2 profiles work on Windows too, read in place as on Linux.
- Recently added: survival mode (hunger, thirst, sleep, camping) with HUD bars in the game's style, ground parallax,
  sun shadows for the world, ambient occlusion and contact shadows, better distant grass, keyboard lockpicking, spell
  bar fixes, and the launcher on Windows.
- Everything viblivion has: big mod lists, no frame cap, live video settings, controller support, OBSE script mods.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2.

### Linux

Extract into your Oblivion folder and run ./idk64-launcher (or ./Oblivion64 to start the game directly). Needs glibc
2.35 or newer: Ubuntu 22.04, Debian 12, Fedora 36 or later. The launcher's Update button gets new versions.

```
tar -xzf idk64-<version>-linux-x86_64.tar.gz -C /path/to/Oblivion
```

### Windows

Extract into your Oblivion folder, next to Oblivion.exe, and run idk64-launcher.exe (or Oblivion64.exe to start the
game directly). The Update button needs Windows 10 version 1803 or later. idk64 is made and tried on Linux, so the
Windows launcher and idk64's additions haven't been tried much there; the grass map maker isn't in it yet.
