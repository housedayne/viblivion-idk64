# Settings

Most settings change in-game, in the Video and Controls menus. Oblivion.ini keys added by the port:

- [Display] iMaxFPS=0: frame cap, 0 for none
- [Display] bShowFPS=0: show rolling FPS and average frame time in the top-right corner
- [Display] iRefreshRate=0: fullscreen refresh rate in Hz, 0 for the driver default
- [Display] bNativeResolution=1: render at the display's own resolution
- [Display] iSceneScale=100: resolution scale in percent
- [Display] bAdaptiveResolution=0: lower the resolution scale to hold the frame rate
- [Display] fAdaptiveTargetFPS=0: frame rate adaptive resolution holds, 0 for iMaxFPS or else 60
- [Display] iAdaptiveMinScale=60: lowest resolution scale adaptive resolution drops to
- [Display] iUIScale=100: interface size in percent, 75 to 150
- [Display] bLODSeamFix=1: no lines between the squares of distant land
- [Display] bShowStats=0: performance overlay, toggled with L + R + Minus on a pad
- [Display] bFSR=0: Switch only (on in the Switch preset, toggled in the Video menu): upscale a scaled scene with AMD FSR 1 instead of bilinear filtering
- [Display] fFSRSharpness=0.2: Switch only: FSR sharpening in stops, 0 the sharpest
- [Controls] fJoystickLookSensitivity=0.002: stick look sensitivity, apart from the mouse's
- [Controls] bSwapJoystickLookAxes=0: swap horizontal and vertical look on a 4-axis legacy joystick
  that reports the two axes the other way round; the Controls menu's "Swap Look Axes" option writes it
- Controls menu: every row shows Keyboard & Mouse, Game Controller and Joystick columns; a raw joystick
  binds to its own column and saves as the leading byte (offset by one) of the same [Controls] INI value,
  so files written before the split keep working unchanged. The columns never cross: a Game Controller
  drives only the controller row, a raw pad only the joystick row. A fresh raw pad starts with the Xbox
  layout in generic DirectInput button order (A, B, X, Y, LB, RB, LT, RT, Back, Start, L3, R3, with the
  hat on the quick keys; Start stays unbound). Movement rows cannot be rebound - the engine reads the
  stick axes hardwired there; the trade and drop shortcuts do bind raw buttons too. In menus the raw
  column's bindings act like the console's (Menu Mode closes the menus again); the menu's 2D cursor
  follows the stick (a controller's right one, a raw pad's X/Y pair) and the raw pad's Button 1
  presses the left mouse button
- The Controls menu's port-only texts (controller type row, "Controller Type", "Controller Sensitivity",
  "Swap Look Axes", column headers and hints) take language-pack overrides from Data\Menus\strings.xml
  keys (_nocontroller, _gamecontroller, _joystickcontroller, _controllertype, _padsensitivity,
  _swaplookaxes, _padheader, _joystickheader, _clearcolumn, _deletehint, _padcancelhint, _keyscancelhint,
  _paddevicename, _joydevicename, _joycancelhint, _dropaction, _rightdropaction, _dropverb, _confirmverb,
  _shiftdrophint, _holdclickhint), keeping the built-in English until a pack defines them
- [Controls] bAnalogMovement=1: move at the stick's angle, 0 for the original 8 directions
- [Controls] fJoystickLookAccelStart=0.5, fJoystickLookAccelTime=0.4: stick look starts at half speed and reaches
  full speed after 0.4 seconds; a time of 0 turns it off
- [Controls] iConsoleKey=41: the console's key as a DirectInput code (41 is the key left of 1)
- [Controls] MenuTransferOne=001DFF04, MenuTransferAll=002AFF05, MenuDropOne=001DFF08, MenuDropAll=0038FF05: the
  item shortcut modifiers as keyboard, mouse and controller bytes (FF unbound); set in Options > Controls
- [Controls] bMenuKeyboardNav=1: move through menus with letter keys, alongside the arrows and mouse
- [Controls] bMenuKeysFollowMovement=1: use the movement keys (WASD); 0 uses iMenuKeyUp=17, iMenuKeyLeft=30,
  iMenuKeyDown=31, iMenuKeyRight=32
- [Controls] iMenuKeySelect=18 (E), iMenuKeyBack=16 (Q), iMenuKeyPrevTab=44 (Z), iMenuKeyNextTab=46 (C): DirectInput
  codes in decimal, 0 for none
- [Camera] bFirstPersonBody=1: see your own body in first person
- [Display] bViewmodelFOV=0, fViewmodelFOV=65: first person arms and weapon drawn with a field of view of their own
- [Camera] fFirstPersonBodyOffset=14: units the neck is drawn behind the camera
- [Camera] bFirstPersonBodyArms=0: also draw the body's own arms while your hands are free
- [Camera] bWeaponInertia=1: in first person your arms and weapon trail behind turns and bob and tilt while you walk;
  fWeaponInertia=1 and fWeaponSway=1 set how much (0 to 3)
- [Gameplay] bCombatDecisionRate=1: the combat AI rolls each of its dice at most 30 times a second: to attack or
  hold, to leap at you, to cast or shoot, to release a drawn bow, to dodge and sidestep, to stop blocking. At high
  frame rates it otherwise rolls them every frame, and every enemy attacks, leaps, dodges and shoots far more often
- [Combat] bBowDrawCancel=1: Ready Weapon (R) while drawing a bow puts the arrow back without shooting
- [Archery] bSkyrimArchery=1: the switch for all of the archery changes below; 0 keeps Oblivion's archery
- [Archery] bArcheryZoom=1, fArcheryZoom=2.0: hold Block while an arrow is drawn to zoom in, at any Marksman skill
  and in third person too (replaces the game's own Journeyman zoom)
- [Archery] fArrowSpeed=2.0, fArrowDrop=1.0: arrow speed and drop against the game's; NPCs aim for them
- [Archery] bHeadshots=1, fHeadshotDamage=2.0: arrows that hit the head do this much more damage
- [Archery] fSneakShotDamage=3.0: an unseen arrow's sneak bonus is at least this (0 keeps the game's)
- [Archery] fDrawnMoveSpeed=0.6: walking and running speed while the player draws a bow
- [Movement] bDiagonalBody=1: legs turn toward diagonal movement; fDiagonalBodyAngle=45, fDiagonalBodySpeed=540,
  fDiagonalSpineCounter=0.5, bDiagonalBowFacesAhead=1
- [Movement] bFreeCamera=1: in third person the mouse orbits the character; iFreeCameraStyle=1 faces the camera, 2 runs
  toward the pressed direction; bFreeCameraMouseSteers=1, fFreeCameraTurnSpeed=720, bFreeCameraCombatFaces=1,
  bFreeCameraInstant=1
- [Movement] bHeadTracking=1: the head follows the free camera; fHeadTrackingMaxTurn=70, fHeadTrackingMaxTilt=40,
  fHeadTrackingSpeed=360, fHeadTrackingNeckShare=0.4
- [Physics] bPlayerPhysics=0: movement with momentum for the player on foot: friction, air steering, speed kept through
  jumps, landings that cost speed
- [Physics] iPhysicsPreset=1: 1 responsive, 2 grounded, 3 heavy, 0 the custom values: fPhysicsFriction=10,
  fPhysicsStopSpeed=100, fPhysicsAcceleration=14, fPhysicsAirControl=3, fPhysicsGravity=1.4, fPhysicsLandingSpeed=1400
  (a landing this fast halves the speed, 0 for none)
- [Physics] bPhysicsHopSpeed=1, fPhysicsMaxHopSpeed=2: turning in the air gains speed, up to this many times walking or
  running speed; fPhysicsKnockback=1: knockback strength
- [Combat] bDecapitation=1: a killing blow with a weapon can take an NPC's head off
- [Combat] iDecapitationChance=25: chance in percent
- [Combat] fDecapitationMinDamage=5: least damage of the killing blow
- [Combat] iDecapitationWeapons=2: 0 blades only, 1 every melee weapon, 2 bows too
- [Combat] fSeveredHeadLifetime=120: seconds a cut head stays
- [HUD] bHUDFramework=1: the HUD Framework's overlay; bSpellBar=1: its spell bar; fHUDScale=1: its size
  (docs/HUD_FRAMEWORK.md)
- [HUD] iHUDEditKey=68: opens the HUD editor (F10); keys are DirectInput codes in decimal, 256 and up mouse buttons, 0 none
- [HUD] iSpellBarShow=0: 0 always, 1 in a fight or in use, 2 while its key is held; bSpellBarTapCasts=1: 0 only selects;
  iSpellBarSlots=10, bSpellBarVertical=0, fSpellBarOpacity=1, bSpellBarCosts=1, bSpellBarKeys=1, bSpellBarRowNames=1
- [HUD] bSkillLevelUp=1: an animated notice, as in Skyrim, when a skill rises; moved with the HUD editor (F10)
- [HUD] bSkillProgress=1: a skill you use shows its bar toward the next level for a few seconds; moved with F10
- [HUD] iSpellBarRow1Key=42, iSpellBarRow2Key=29, iSpellBarRow3Key=56, 0 for no such row; iSpellBarKey1=2 to
  iSpellBarKey10=11: the slots
- [Menus] bFasterSleepWait=1: hours pass faster while sleeping or waiting; fSleepWaitHourSeconds=0.1: seconds for each,
  0 for one a frame
- [Menus] bForgetSpell=1: a key in the magic menu removes a spell or power; iForgetSpellKey=211 (Delete, a DirectInput code
  in decimal); bForgetSpellConfirm=1: ask first
- [Characters] bBlockhead=1: mods made for the Blockhead plugin work (docs/OBSE_PLUGINS.md)
- [Combat] bVisibleWeapons=1: weapons and a shield on the quick keys, other than the ones in use, show on the body
- [Combat] bVisibleWeaponsNPC=1: NPCs nearby show their best other weapons the same way
- [VisibleWeapons] spots LeftHip, RightHip, Back, Back2 and Shield, each with bShow<Spot>=1 and a shift fX/fY/fZ<Spot>
  (game units) and turn fTurnX/fTurnY/fTurnZ<Spot> (degrees) from its usual place. The weapon in use keeps its own
  sheath spot (left hip or back); hotkeyed weapons fill the other spots in quick-key order. The right hip and the second
  back spot are mirrored from the left hip and the back; the shield starts from the back weapon's spot.
- [Display] bAutoParallax=1 (each texture checked is listed in AutoParallax.log): objects get parallax when their diffuse texture's alpha looks like a height map (mostly
- [Display] bLandParallax=1, fLandParallaxScale=0.04: parallax on the ground, for terrain textures whose diffuse alpha holds a height map (the same check as bAutoParallax); the land layer shaders shift each layer's texture by its height along the view. Ground textures without a height map, and point-lit passes, stay as they were.
- [Display] bScreenAO=1, fScreenAOStrength=0.8, fScreenAORadius=40; bContactShadows=1, fContactShadowStrength=0.5, fContactShadowLength=60; fScreenShadowFadeStart=3000, fScreenShadowFadeEnd=6000: screen-space ambient occlusion and short sun contact shadows from the scene's depth, multiplied into the world before the first person arms and the image space effects (VkScreenShadows.cpp). Contact shadows need the sun (outdoors, by day).
- [Display] bSunShadows=1, fSunShadowStrength=0.55, fSunShadowDistance=4000, iSunShadowResolution=4096: a shadow map from the sun (SunShadows.cpp) of the unskinned, opaque geometry around the camera (buildings, rocks, land), read by the screen-space pass; outdoors by day. Characters keep the game's own shadows. Alpha-tested meshes (fences, bushes, fronds) are cut out by their texture's alpha; purely blended ones (glass, water) cast none; tree leaves are drawn with the game's own leaf vertex shader, the cards turned to the sun. fSunShadowReach=12000 leaves out casters further from the camera (crude distant stand-ins). iSunShadowInterval=2 redraws the map every second frame (at once when the sun moves), fSunShadowMinSize=40 leaves smaller things to the contact shadows.
  mid greys), not only when the mesh asks for it; not with alpha blending or testing, glow maps, skinning, skin or hair
- [Grass] bGrassLOD=1: distant grass (docs/GRASS_LOD.md); its other settings are in Data\OBSE\Plugins\GrassLOD.ini
- [Archive] bModFilesWin=1: like Skyrim and SkyBSA, loose files always beat the archives, a plugin's .bsa beats those of
  the plugins above it and the game's own archives come last; file dates and archive invalidation no longer matter
- [HAVOK] bPhysicsInterpolation=1: fixed-step physics drawn with interpolation, when iUpdateType=0

On Switch, bNativeResolution is 0 and bAdaptiveResolution 1, plus:

- [Switch] bAutoResolution=1: 720p handheld, 1080p docked
- [Switch] iRenderScale=100: percent of that resolution
- [Switch] iHandheldGpuMHz=460: handheld GPU clock

Environment variables the port reads, apart from developer-only ones:

- VIBLIVION_USER_DIR: the folder holding saves, Oblivion.ini and Plugins.txt, in place of the ones named in the README
- VIBLIVION_VOICE_DEBUG=1: log each voice file the lookup tries and the one it chooses; unset or 0 keeps it quiet.
  The log goes to the debugger on Windows (DebugView), to stderr on Linux and macOS, and to viblivion.log on Switch.
- VIBLIVION_MODS (Linux): a text file naming mod folders to lay over Data, written by the launcher; its lines are described
  in src/Port/Posix/ModFolders.h
- [Audio] bReverb=1: reverb on the game's 3D sounds (not music or menus) for the kind of place: fReverbCave=1.0,
  fReverbDungeon=0.8, fReverbSewer=0.9, fReverbHall=0.8, fReverbHouse=0.6, fReverbCity=0.4 and fReverbOutdoors=0.3, from 0
  (dry) to 1. The kind comes from the cell's name and editor ID (cave, mine, fort, ruin, sewer, castle, temple, hall...),
  then dungeon music; other interiors count as houses, the city worldspaces as cities, the rest as open land.
- [Survival] bSurvival=0: survival mode. bHunger, bThirst and bSleep=1 choose the needs. fHungerHours=72, fThirstHours=36 and
  fSleepHours=40 are the game hours from full to empty, fSleepRestHours=8 those of sleep in a bed for a full rest.
  Below half, a quarter and a tenth a need takes 5, 10 and 20 points (times fPenalty=1) from two attributes each: hunger
  Strength and Endurance, thirst Intelligence and Willpower, tiredness Agility and Speed. Food ingredients restore hunger
  by weight, drinks (food potions with a drink's name) thirst, other potions a little thirst; fFood=1 scales them.
  iBars=0 shows the bars always (1 below half, 2 never); iBarStyle=0 draws them in the HUD's own ribbon style above the health bar (1 thin bars that F10 moves), fBarX/fBarY nudge the game-style ones for HUD mods, and iHungerColor/iThirstColor/iSleepColor set their colours (0xRRGGBB, written as a decimal number); bMessages=1 says when a need changes. Kept in the co-save.
- [Survival] bWater=1: drink from water you stand in or look at within reach, with iDrinkKey=18 (E) when nothing is under
  the crosshair; not thirsty with empty bottles, or with Shift, fills them as Bottles of Water instead. bBottles=1:
  bottled drinks leave an Empty Bottle. Both items are made in the save the first time they're needed.
- [Survival] bCamping=1: the camp key iCampKey=37 (K) opens a camp menu outdoors. Firewood is gathered (2 to 4, once an
  hour); a campfire takes 3, a tent kit 6 and 2 pelts or hides, a bedroll 2 pelts. Pitched tents come with a bedroll;
  packing up returns kits. bMerchantGear=1: merchants who trade misc items stock them. Sleeping outdoors gives
  fOutdoorRest=0.6 of a bed's rest, fTentRest=0.9 in a tent, and each hour has fAmbushChance=3 percent of something
  coming (a third in a tent, half by a fire), which wakes you. Uses the game's own tent, bedroll and campfire objects.
  A tent, bedroll or campfire follows your view until set down: arrows turn and raise it, Page Up and Down move it
  nearer or farther, E sets it down, Backspace or the camp key cancels.
- [Survival] bWoodcutting=1: swing an axe (any weapon named or modelled as an axe or hatchet) at a tree in front of you:
  every third blow gives a piece of firewood, up to six from a tree each game day
- The camp menu's "Craft arrows and torches": a torch from a piece of firewood; arrows from a piece of firewood and an old
  weapon melted down (not enchanted, not the one in your hand): 15 iron or steel, 12 silver or elven, 10 dwarven or
  glass, 8 ebony, 6 daedric arrows. Tent kits and bedrolls are made in the camp menu itself, from firewood and pelts.
- [Survival] bAlchemyBench=1: the camp key's menu builds an alchemy bench, outdoors or indoors (at home, say), from 4
  firewood and a mortar and pestle, which goes into it. Activating the bench: Make potions (the alchemy menu with only
  what the bench stores: its ingredients, and its apparatus with yours; your own ingredients are set aside meanwhile,
  potions come to you), Open storage, Store all my ingredients, Pack up the bench (its contents come with you)
- [Survival] bCooking=1: next to a campfire (yours, or any in the world: flames and logs from the game's fire folder or
  named like a campfire) the camp menu has "Cook at the fire"; indoors the camp key cooks at a fireplace or hearth.
  Torches, candles, lamps and braziers don't count. When no fire is found, the game's output lists what is nearby. Twelve recipes turn raw food into meals: roasts from one piece of meat,
  Hunter's Stew (any meat, a potato, a carrot and water), Vegetable Soup, Baked Bread, Apple Pie, Toasted Cheese Bread
  and Honey Cakes. Meals fill 20 to 70 percent of hunger, soups and stews some thirst too, and restore fatigue. Water
  is any bottle of water, filled at a lake (see bBottles). Ingredients are found by name, so English names only.
