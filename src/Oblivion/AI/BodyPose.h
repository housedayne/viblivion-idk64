// Draw-time body changes: the player's own body in first person, and corpses without a head.
#ifndef OBLIVION_AI_BODYPOSE_H
#define OBLIVION_AI_BODYPOSE_H

#ifdef VIBLIVION
class Actor;
class NiCamera;

namespace BodyPose
{
    // Around each frame's Swap, on main. Only world transforms change, and EndDraw puts them back, so animation, Havok
    // and the engine's checks of the hidden body see none of it.
    void BeginDraw(NiCamera* apCamera);
    void EndDraw();
    // The player is in first person with the body shown.
    bool GetFirstPersonBody();
    // The actor's corpse is drawn without its head from now on, until it is alive again.
    void SetHeadless(Actor* apActor);
    bool GetHeadless(Actor* apActor);
}
#endif

#endif
