#ifndef OBLIVION_MISC_REVERB_H
#define OBLIVION_MISC_REVERB_H

// Reverb on the game's 3D sounds for the kind of place the player is in: caves, dungeons, sewers, great halls,
// houses, cities and the open air, each with a strength of its own.
namespace reverb
{
// Once a frame on the main thread.
void Update();
}

#endif // OBLIVION_MISC_REVERB_H
