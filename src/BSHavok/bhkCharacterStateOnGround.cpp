// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateOnGround.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterStateOnGround.h"
#include "BSHavok/bhkWorld.h"
#include <hkutilities/charactercontrol/statemachine/hkCharacterStateManager.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>
#include <intrin.h>
#include "Types.h"
#include "Oblivion/AI/PlayerPhysics.h"

// FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
// FUNCTION PC1.2.1 0x008D0030 XB1.2.1 ? PC1.2 0x007282F0 PC1.1 0x007A3EC0 PC1.0 0x007A4000 XB1.0 ?.
bhkCharacterStateOnGround::bhkCharacterStateOnGround()
{
    bKillVelocityOnLaunch = 1;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x006F7070 XB1.2.1 ? PC1.2 F0x009567E0 PC1.1 F0x008868F0 PC1.0 F0x00818730 XB1.0 ?.
hkCharacterStateType bhkCharacterStateOnGround::getType() const
{
    return HK_CHARACTER_ON_GROUND;
}

// On the ground: unsupported characters fall into the in-air state; otherwise steers the velocity towards the requested one, applies the world vector and commits the state.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008D0050 XB1.2.1 0x827E5FE8 PC1.2 0x00728310 PC1.1 0x007A3EE0 PC1.0 0x007A4030 XB1.0 ?.
void bhkCharacterStateOnGround::Update(bhkCharacterController& arInput)
{
    UInt32 uiFlags = arInput.iFlags;
    bool bOnGround = (uiFlags >> 8) & 1;
    if (!bOnGround)
    {
        if (bKillVelocityOnLaunch)
            arInput.OutVelocity(2) = 0.0f;
        arInput.eWantState = HK_CHARACTER_IN_AIR;
        arInput.UpdateState();
        bhkCharacterState* pState = arInput.GetCurrentState();
        pState->Update(arInput);
        return;
    }
    hkCharacterMovementUtil::hkMovementUtilInput muInput;
    muInput.m_gain = 1.0f;
    muInput.m_forward = arInput.ForwardVec;
    muInput.m_up = arInput.UpVec;
    muInput.m_surfaceNormal = arInput.hkSupportNorm;
    hkVector4& rVelocity = arInput.OutVelocity;
    muInput.m_currentVelocity = rVelocity;
    bool bFlying = (uiFlags >> 11) & 1;
    if (bFlying)
    {
        float fZ = arInput.Direction.getSimdAt(2);
        float fX = arInput.Direction.getSimdAt(0);
        float fY = arInput.Direction.getSimdAt(1);
        muInput.m_desiredVelocity(0) = fY;
        muInput.m_desiredVelocity(1) = fX;
        muInput.m_desiredVelocity(2) = fZ;
        muInput.m_desiredVelocity(3) = 0.0f;
    }
    else
    {
        float fX = arInput.Direction.getSimdAt(0);
        float fY = arInput.Direction.getSimdAt(1);
        muInput.m_desiredVelocity(0) = fY;
        muInput.m_desiredVelocity(1) = fX;
        muInput.m_desiredVelocity(2) = 0.0f;
        muInput.m_desiredVelocity(3) = 0.0f;
    }
    muInput.m_maxVelocityDelta = 500.0f;
    muInput.m_surfaceVelocity = arInput.m_surfaceVelocity;
    hkCharacterMovementUtil::calculateMovement(muInput, rVelocity);
    bool bFlyingNow = (arInput.iFlags >> 11) & 1;
    if (!bFlyingNow)
    {
        arInput.OutVelocity(2) = muInput.m_currentVelocity(2);
#ifdef VIBLIVION
        PlayerPhysics::Ground(arInput, muInput.m_currentVelocity);
#endif
        arInput.GethkWorld()->markForRead();
        hkVector4 gravity = arInput.GethkWorld()->getGravity();
        arInput.GethkWorld()->unmarkForRead();
        gravity.mul4(arInput.fGravity);
#ifdef VIBLIVION
        // When stationary in SUPPORT2 hover (not truly supported), Move() zeroes OutVelocity(2) each frame;
        // scale gravity by max(dt, 1/60s) so settle/slide speed matches 60 Hz instead of slowing by FPS/60.
        float fGravStep = arInput.StepInfo.m_deltaTime;
        const float fRefStep = 1.0f / 60.0f;
        const bool bMovingInput = (arInput.iFlags & 8) != 0;
        const bool bTrulySupported = arInput.m_supportedState == hkSurfaceInfo::SUPPORTED && !arInput.bAllSurfacesStopped;
        if (!bMovingInput && !bTrulySupported && fGravStep > 0.0f && fRefStep > fGravStep)
            fGravStep = fRefStep;
        gravity.mul4(fGravStep);
#else
        gravity.mul4(arInput.StepInfo.m_deltaTime);
#endif
        rVelocity.add4(gravity);
    }
    arInput.ApplyVelocityMod();
    UInt32 uiState = arInput.eWantState;
    if (uiState != 0xB && (uiState != 1 || (bool)((arInput.iFlags >> 10) & 1)))
        arInput.UpdateState();
}
