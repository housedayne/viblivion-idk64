#pragma once
// Sun shadows for the world: a shadow map drawn from the sun over the ground around the camera, of the buildings,
// rocks, land and other unskinned, opaque geometry there, read by the screen-space shadow pass (VkScreenShadows.cpp).

#include "RHI/RHI.h"

class NiCamera;
class NiNode;
class Sun;

namespace sunshadows
{
// Before the scene is culled (main still waits): the geometry inside the sun's box around the camera, held until the
// next frame, and its transforms snapped.
void Collect(NiCamera* apCamera, NiNode* apScene, Sun* apSun);

// After the world pass: draws the shadow map. Fills the shadow part of akParams and returns the map (0: none).
rhi::Surface* Draw(NiCamera* apCamera, rhi::Device::ScreenShadowParams& akParams);
}
