#pragma once
// Distant grass, built in from GrassLOD 1.0.1: grass on the land beyond the game's own grass, from the maps that
// glodbake makes (Data\GrassLOD\<worldspace>.glod). Settings in Data\OBSE\Plugins\GrassLOD.ini, switched on and off
// with [Grass] bGrassLOD in Oblivion.ini.

class NiCamera;

namespace grasslod
{

// Main thread, the render thread idle: reads the player, sky, fog and settings for the next frame.
void Prepare();
// Render thread, after the world scene and before the first person arms.
void Draw(NiCamera* apCamera);

}  // namespace grasslod
