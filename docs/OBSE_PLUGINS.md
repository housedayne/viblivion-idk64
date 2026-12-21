# OBSE plugins built into the game

The game can't load 32-bit OBSE plugins (.dll). These are written into it instead, with the names, versions and opcodes
mods look for. Nothing needs to be installed, and the plugins' own files are ignored.

## MenuQue (`OBSE_Kyoma_MenuQue`, version 16)

Written from kyoma's command documentation. Works:

- `tile_GetFloat`, `tile_GetString`, `tile_SetFloat`, `tile_SetString`, `tile_HasTrait`, `tile_FadeFloat`,
  `tile_GetInfo`, `tile_GetName`, with `name#2` paths and menu types 1 (strings) and 2 (active tile)
- the older `mqGetMenu...`, `mqSetMenu...` and `mqCreateMenu...` commands
- `InsertXML`, `InsertXMLTemplate`
- `SetMenuEventHandler`, `RemoveMenuEventHandler`, `GetMenuEventType`: OnOpen, OnClose, OnClick, OnMouseover, OnTextEdit,
  OnTextEditDone
- `ShowGenericMenu`, `GetGenericButtonPressed`, `ShowTrainingMenu`, `GetTrainingMenu...`, `ShowLevelUpMenu`,
  `ShowTextEditMenu`, and the text box commands
- the quest commands, `GetAllSkills`, `GetSkillForm`, the skill commands ending in C, `GetWorldMapData`, `GetMousePos`,
  `GetMouseImage`, `SetMouseImage`
- fonts in `Data\Fonts\Extra` (`GetFontLoaded`, `GetLoadedFonts`), texts in `Data\Menus\Strings`
- `&Scroll;`, `&DragHorizontal;`, `&DragVertical;`, `&DragRect;` and `&TextEdit;` in menu files

Not there. A script that calls one gets 0, and the log names it:

- new skills, and the skill commands ending in F: they need the AddActorValues plugin
- `UpdateLocalMap`, `GetLocalMapSeen`, `GetWorldMapDoor`, `SetWorldMapData`, `mqGetMapMarkers`, `mqSetMessageBoxSource`,
  `tile_GetVar`
- `ShowMagicPopupMenu 1` does nothing; `ShowMagicPopupMenu 0` hides the popup
- `&FocusBox;` and the text operators (`append`, `prepend`, `cmp`) in menu files
- MenuQue.ini

Where the documentation doesn't say: `#1` is the tile made last, as in the game's own list, and `&DragRect;` moves `user9`
across and `user10` down.

## EditorIDMapper (`REID`, version 1)

`GetRuntimeEditorID`, `GetRuntimeEditorIDFromString` and `GetRuntimeForm`. OBSE's `GetEditorID` and the console know the
names too. Other plugins that build on it (Base Object Swapper, OBSE Keywords and so on) are .dll files themselves, so they
still don't work.

## Blockhead (`Blockhead`, version 11.1)

Written anew against the game's own classes, after shadeMe's plugin and its manual; none of its code is used. Works:

- head models and textures by sex (`HeadHuman_F.nif`), for one NPC (`Characters\HeadAssetOverrides\PerNPC`), and for parts a
  race lacks (`PerRace`), with their .egm, .egt, .tri and normal maps
- body models, textures and .egt files by race and sex or for one NPC (`Characters\BodyAssetOverrides`)
- hair by sex (`Name-F.nif`, `Name-F.dds`), age textures for one NPC (`Characters\AgeTextureOverrides`)
- `_BLKD_PERRACE_` and `_BLKD_PERNPC_` animations in `SpecialAnims`. They are loose files, as with the plugin.
- all 14 commands, equipment handlers included, under the plugin's opcodes
- the switches and inventory idles in `Data\OBSE\Plugins\Blockhead.ini`, if there is one. The game doesn't write it.

`bBlockhead=0` under [Characters] in Oblivion.ini turns the replacements off.

Different from the plugin: the free camera in the character creation menu isn't there, because its keys are the ones that
move through menus here. Replaced animations don't show up in `GetSpecialAnims`.

## HUD Framework (`HUDFramework`, version 122)

All 27 `HFW...` commands, the layout file and the spell bar. See [HUD_FRAMEWORK.md](HUD_FRAMEWORK.md).

## Forget Spell (`ForgetSpell`, version 8)

The key in the magic menu, and two console commands for many spells at once: `FSList [filter]` numbers your spells and
powers, `FSDelete 3 7 12` removes them by number. Racial powers, abilities and diseases can't be removed. A forgotten spell
also leaves the quick keys. The settings are in Oblivion.ini under [Menus]; ForgetSpell.ini isn't read. The commands moved to
opcode 0x2040, which matters only to a script that uses them.

## Faster Sleep Wait

`bFasterSleepWait` and `fSleepWaitHourSeconds` under [Menus] in Oblivion.ini; FasterSleepWait.ini isn't read.

## LOD Seams Be Gone

`bLODSeamFix=1` under [Display] in Oblivion.ini, on by default.
