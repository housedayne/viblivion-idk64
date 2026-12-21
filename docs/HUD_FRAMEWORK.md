# HUD Framework

Bars, texts, panels and a spell bar on top of the game's HUD. It started as an OBSE plugin (`HUDFramework.dll`) that hooked
Direct3D 9; here version 1.2.2 is part of the engine and draws with the game's own Vulkan renderer. The plugin isn't
needed. Its ini files, saved spell bars and script commands work as they are, and mods made for it need no change.

The launcher's **HUD** page turns it on or off and has its settings.

## HUD editor

Press **F10** while you play. The game keeps running but gets no keys or mouse until you close the editor, so open it
somewhere safe.

- **Drag** a piece to move it. It snaps to the middle, the edges and the other pieces.
- **Wheel** over a piece to resize it, **right-click** to hide or show it, **arrow keys** to nudge the selected one.
- The panel does the same with a slider and buttons, and puts one piece or everything back.
- It also has the spell bar's options and all keys. Click a key, then press the new one, or a mouse button.
- **F10**, **Esc** or **Done** closes it.

It moves the game's own bars, weapon, spell, compass, active effects and level up sign, whatever HUD mod draws them. The
spell bar, each widget of `HUDFramework_Layout.ini` and each mod's widgets move too. A piece must be on the screen to be
moved, so have an effect active to move the active effects. The journal's menus use the HUD as their frame, so the pieces
are back in their old places while a menu is open.

Places are kept in `Data\OBSE\Plugins\HUDFramework\Placement.ini`, for all characters.

## Spell bar

Three rows of ten slots on **Shift**, **Ctrl** and **Alt** with **1 to 0**, unless you choose other keys.

- **Tap** to select that spell and cast it, or only select it if you prefer.
- **Hold** for 0.6 seconds to store the spell you have selected. Hold a slot that already has it to clear the slot.

A row without spells shows only while you hold its key. A grey icon with a red cost means you lack the magicka, and **?**
means the spell is gone or you don't know it. While a row's key is held, the game doesn't see the slots' keys, so its own quick
keys don't fire too. Ctrl still sneaks unless you move Sneak to another key.

Slots are saved for each character name in `Data\OBSE\Plugins\HUDFramework\SpellBars`; with MO2 that lands in its
overwrite folder. When the load order changes, spells are found again by name.

## Your own look

Both files are optional and go in `Data\OBSE\Plugins`, or in an MO2 mod. They reload while you play, a second after you
save them. Mistakes are listed in `obse.log`.

- [HUDFramework.ini](hud-framework/HUDFramework.ini): place, size, colours and textures of the spell bar, and the font.
- [HUDFramework_Layout.ini](hud-framework/HUDFramework_Layout.ini): bars, texts and panels with your live stats, without
  any scripting.

```ini
[Health]
Type=Bar
Anchor=BottomLeft
X=26
Y=-60
Width=280
Height=14
Color=180,35,35
Value=Health
ShowNumbers=1
```

## For mod authors

[An example quest script](hud-framework/HFWExampleQuestScript.txt) builds a small health, magicka and fatigue panel.

### Concepts

**Ids.** Every widget has a string id. Prefix ids with your mod name (`"MyMod.health"`) so mods never
collide. `HFWRemoveByPrefix "MyMod."` removes all of a mod's widgets.

**Lifetime.** Widgets exist only for the current play session. The framework clears them when a save
is loaded and on exit to the main menu. Build them when `GetGameLoaded` returns 1 (see the example).
Calling a create command on an existing id just updates its position and size, so it's safe to call
repeatedly.

**Coordinates.** Positions and sizes are in *virtual units*: 1 unit = 1 pixel at 1080p
(`ReferenceHeight`). Everything scales uniformly with screen height × `UIScale`, so layouts look the
same at 720p, 1440p and 4K. On ultrawide screens, anchors keep things in the corners.

**Anchors.** The anchor picks a point on the screen and the *same* point on the widget. The position
is the offset between them (+x right, +y down).

| Anchor | | | |
|---|---|---|---|
| top | 0 TopLeft | 1 Top | 2 TopRight |
| middle | 3 Left | 4 Center | 5 Right |
| bottom | 6 BottomLeft | 7 Bottom | 8 BottomRight |

For example, anchor 8 with position (-20, -20) puts the widget's bottom-right corner 20 units from the
screen's bottom-right corner. Text widgets use their measured text size for this, so right-anchored text
grows leftwards and centred text stays centred.

**Visibility.** A widget is drawn only when all of these are true:
- its own `visible` flag is on;
- its group is visible;
- the global overlay is visible;
- its alpha is above 0;
- the game is not in menu mode, unless the widget has `HFWSetHideInMenus id 0`.

**Draw order.** Lower `z` is drawn first (behind). Widgets with equal `z` draw in creation order.

### Commands

All commands return `1` on success and `0` if the id wasn't found or the arguments were invalid,
unless noted otherwise. Colours are 0–255 integers, and alpha defaults to 255 when omitted.

#### Lifetime
| Command | Args | Notes |
|---|---|---|
| `HFWGetVersion` | – | Returns 122 for 1.2.2 |
| `HFWCreateBar` | id x y width height | Returns 1 = created, 2 = existed (geometry updated), 0 = rejected |
| `HFWCreateRect` | id x y width height | Filled panel. Default colour is black at 50% |
| `HFWCreateText` | id x y [fontSize] | Font size in virtual units, default 20 |
| `HFWRemove` | id | |
| `HFWRemoveByPrefix` | prefix | Returns the number removed. An empty prefix is ignored |
| `HFWExists` | id | |
| `HFWCount` | – | Total number of widgets (debugging) |

#### Layout and visibility
| Command | Args |
|---|---|
| `HFWSetPos` | id x y |
| `HFWSetSize` | id width height (ignored for text) |
| `HFWSetAnchor` | id anchor (0–8) |
| `HFWSetZ` | id z |
| `HFWSetVisible` | id 0/1 |
| `HFWSetHideInMenus` | id 0/1 (default from INI, normally 1) |
| `HFWSetGroup` | id "group" |
| `HFWSetGroupVisible` | "group" 0/1 |
| `HFWSetHUDVisible` | 0/1. Hides or shows the whole overlay (all mods) |

#### Appearance
| Command | Args | Notes |
|---|---|---|
| `HFWSetColor` | id r g b [a] | Bar fill, text colour, or rect fill |
| `HFWSetBgColor` | id r g b [a] | Bar background (default black at ~63%) |
| `HFWSetBorder` | id thickness r g b [a] | Box border. On text widgets this sets the **outline colour** (thickness ignored) |
| `HFWSetAlpha` | id alpha (0–1) | Opacity multiplier. Cancels any fade |
| `HFWFadeTo` | id alpha seconds | Linear fade. Use 0 seconds to snap |

#### Bars
| Command | Args | Notes |
|---|---|---|
| `HFWSetBarValue` | id current [max] | With max: fill = current/max, and the numbers show "cur / max". Without max: current is a 0–1 fraction |
| `HFWSetBarStyle` | id direction [smoothSeconds] [showNumbers] | direction: 0 left→right, 1 right→left, 2 bottom→top, 3 top→bottom. smoothing: the fill eases to new values over about that many seconds |

#### Text
| Command | Args | Notes |
|---|---|---|
| `HFWSetText` | id "format" [args…] | Same format-string rules as `MessageEx`: `%.0f`, `%g`, `%z` for string_vars, up to 20 args. accented characters work |
| `HFWSetFontSize` | id size | |
| `HFWSetOutline` | id 0/1 | 1-pixel-per-scale outline, on by default |

The commands have the plugin's opcodes, 0x2000 to 0x201A. That is OBSE's shared testing range, so another mod made for a
plugin in that range would clash.

Different from the plugin: `DumpMenuTextures` and `FontSize` do nothing, and messages go to `obse.log`.
