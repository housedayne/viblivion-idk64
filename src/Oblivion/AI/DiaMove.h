// Diagonal body turn, free third person camera and head tracking for the player. Port of DiaMoveOBSE 10.
#ifndef OBLIVION_AI_DIAMOVE_H
#define OBLIVION_AI_DIAMOVE_H

#ifdef VIBLIVION
#include "Types.h"

class NiNode;

namespace DiaMove
{
    // Turns the bones of the player's third person skeleton, before its pose goes to world transforms.
    void PoseBody(NiNode* apRoot);
    // The mouse turn of the player on foot. False: only the camera turned.
    bool MouseTurn(float afTurn, bool abVanityMode);
    // The movement flags of the frame's input, before they are set: turns the player toward the camera or the keys.
    void MoveFlags(UInt32& arFlags, bool abVanityMode);
    // The third person camera's heading and chase snap for this frame.
    void Camera(float& arHeading, bool& arSnap, bool abVanityMode);
}
#endif

#endif
