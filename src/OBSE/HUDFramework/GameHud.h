#pragma once
// HUD Framework - the pieces of the game's own HUD (hud_main_menu.xml, also a mod's), so the player can move them.

namespace hfw { namespace gamehud {

// Main thread, render thread idle. Puts the pieces where the player wants them, or back while a menu is open: the journal's
// menus have the HUD as their frame. Tells the editor about the pieces while it is open.
void Tick(bool inMenuMode);

}} // namespace hfw::gamehud
