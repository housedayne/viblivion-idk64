idk64: a fork of viblivion, the native 64-bit port of Oblivion on Vulkan, with features of its own.

- A launcher that sets up Mod Organizer 2 profiles and settings, starts the game and updates idk64.
- Distant grass, parallax on texture packs without patched meshes, mod files that win over the game's archives.
- Visible weapons on the body, bow draw cancel, first person weapon inertia, a movable HUD.
- Everything viblivion has: big mod lists, no frame cap, live video settings, controller support, OBSE script mods.

Needs the original 2006 Oblivion (Game of the Year Deluxe, Steam or GOG), not Oblivion Remastered, and Vulkan 1.2.

### Linux

Extract into your Oblivion folder and run ./idk64-launcher (or ./Oblivion64 to start the game directly). Needs glibc
2.35 or newer: Ubuntu 22.04, Debian 12, Fedora 36 or later. The launcher's Update button gets new versions.

```
tar -xzf idk64-<version>-linux-x86_64.tar.gz -C /path/to/Oblivion
```

### Windows

When a Windows download is listed: extract into your Oblivion folder and run Oblivion64.exe. idk64 is made and tried
on Linux; its additions haven't been tried on Windows, and the launcher is Linux only.
