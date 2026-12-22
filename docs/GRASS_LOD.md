# Distant grass

Oblivion draws grass only near you, so it ends in a ring a few squares of land away. Distant grass, built in from
GrassLOD 1.0.1, puts grass on the land beyond that, out to 8 squares by default. It follows the game's own grass rules
(which ground textures grow grass, slopes, water), each grass type's colour and height, the land's tint, the sun and
time of day, the fog and the wind.

## Grass maps

It needs a map of where grass grows, one per world: `Data\GrassLOD\<world>.glod` (Tamriel is `0000003C.glod`).

- In the launcher: **Settings → Distant grass → Make grass maps.** With mods from MO2 it reads your profile, exactly as
  the game sees it, and writes to MO2's overwrite folder. Without MO2 it reads the game's Data folder.
- Or run `glodbake` from the build folder yourself: `glodbake --help` lists its options.

Make them again after you change mods that edit the land or grass. Maps made by GrassLOD's own glodbake work too.

## Settings

- The launcher's switch is `[Grass] bGrassLOD` in Oblivion.ini.
- Everything else is in `Data\OBSE\Plugins\GrassLOD.ini`, as in the mod: reach, density, card size, colours, light,
  fade, fog and wind. Without that file it uses the mod's defaults.
- One setting the mod doesn't have: `[Grass] fTranslucency` (default 0.8, 0 to turn off) lets sunlight through the
  blades when you look towards the sun, so backlit distant grass isn't darker than the ground around it.
- In the game, **Shift+F9** turns it on and off and **Shift+F5** reloads the ini and the map.
- `Data\OBSE\Plugins\GrassLOD.log` says which map was loaded and when the first grass was drawn.

The 32-bit `GrassLOD.dll` isn't needed and isn't loaded; you can leave it out.

## How it is built in

`src/GrassLOD`: the map reading, cell streaming and card building (`glod_*.cpp`) and the shaders are GrassLOD's own.
`GrassLod.cpp` reads the player, sky, fog and grass settings from the engine on the main thread, and draws on the render
thread at the end of the world pass, before the first person arms, putting back every device state it changed.
The baker is `src/GrassLOD/baker`, built as `glodbake` when zlib is installed.
