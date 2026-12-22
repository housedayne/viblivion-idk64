#ifndef OBLIVION_AI_VISIBLEWEAPONS_H
#define OBLIVION_AI_VISIBLEWEAPONS_H

// Weapons carried but not in use, shown on the body: the player's hotkeyed weapons, and an NPC's best other
// weapons. One on the hip (one-handed) and one on the back (two-handed, staff or bow), where the slot isn't taken
// by the weapon in use while sheathed.
namespace visibleweapons
{
// Once a frame on the main thread, while the render thread is idle.
void Update();
}

#endif // OBLIVION_AI_VISIBLEWEAPONS_H
