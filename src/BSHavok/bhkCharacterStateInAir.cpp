// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterStateInAir.cpp).
#include "BSHavok/bhkCharacterController.h"
#include "BSHavok/bhkCharacterStateInAir.h"
#ifdef VIBLIVION
#include <math.h>
#endif
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/statemachine/util/hkCharacterMovementUtil.h>
#include "Types.h"
#include "Oblivion/AI/PlayerPhysics.h"

// FUNCTION PC1.2.1 F0x008CFA50 XB1.2.1 ? PC1.2 F0x007279A0 PC1.1 F0x007A35A0 PC1.0 F0x0071AB30 XB1.0 ?.
// FUNCTION PC1.2.1 0x008CF6C0 XB1.2.1 ? PC1.2 0x00727980 PC1.1 0x007A3580 PC1.0 0x007A36E0 XB1.0 ?.
bhkCharacterStateInAir::bhkCharacterStateInAir()
{
    fMaxVelocityDelta = 2000.0f;
}

// In the air: tracks falling/landing flags on the controller, steers the velocity by the requested one and applies the world vector. The world is fetched around its read as by the
// retail locking macros.

// Name src: OR PDB.
// FUNCTION PC1.2.1 F0x008CF6B0 XB1.2.1 ? PC1.2 F0x008D4DD0 PC1.1 F0x00759B60 PC1.0 F0x00800FA0 XB1.0 ?.
hkCharacterStateType bhkCharacterStateInAir::getType() const
{
    return HK_CHARACTER_IN_AIR;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
float bhkCharacterController::GetJumpMoveGain()
{
    return fAcrobatics * fJumpMoveMult + fJumpMoveBase;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
const hkVector4& bhkCharacterController::QRotCenter()
{
    return RotCenter;
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void bhkCharacterController::SetHitDamage(bool abSet)
{
    if (abSet) SetFlag(HITDAMAGE, true);
    else ClearFlag(HITDAMAGE);
}

// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x008CF6E0 XB1.2.1 0x828024C8 PC1.2 0x007279D0 PC1.1 0x007A35D0 PC1.0 0x007A3700 XB1.0 ?.
void bhkCharacterStateInAir::Update(bhkCharacterController& arInput)
{
    if (arInput.QSupported())
    {
        arInput.eWantState = HK_CHARACTER_ON_GROUND;
        arInput.SetHitDamage(arInput.fDamageTime != 0.0f);
    }
    bool bwaterJump = false;
    if (arInput.fFallTime < 0.05 && arInput.OutVelocity(2) < 0.0f)
    {
        arInput.SetCanJump(true);
    }
    else if (arInput.fAcrobatics >= 1.0f)
    {
        hkSimdReal kHeight = arInput.QRotCenter().getSimdAt(2);
        hkCharacterProxy* pProxy = (hkCharacterProxy*)arInput.GethkObject();
        const hkVector4& rPosition = pProxy ? pProxy->getPosition() : hkVector4::getZero();
        float fRelative = hkSimdReal(_mm_sub_ss(rPosition.getSimdAt(2).getQuad(), kHeight.getQuad()));
        if (fRelative < arInput.fWaterHeight)
        {
            bwaterJump = true;
            arInput.SetCanJump(true);
        }
    }
    if (arInput.eWantState != HK_CHARACTER_MAX_STATE_ID)
    {
        if (arInput.eWantState == HK_CHARACTER_JUMPING)
        {
            if (arInput.QCanJump())
            {
                arInput.UpdateState();
                if (bwaterJump && (float)arInput.OutVelocity.getSimdAt(2) < 0.0f)
                    arInput.OutVelocity(2) = 0.0f;
            }
            arInput.eWantState = HK_CHARACTER_MAX_STATE_ID;
        }
        else
        {
            arInput.fFallTime = 0.0f;
            arInput.UpdateState();
            return;
        }
    }
#ifdef VIBLIVION
    if (!PlayerPhysics::Air(arInput) && arInput.fAcrobatics > 0.0f)
#else
    if (arInput.fAcrobatics > 0.0f)
#endif
    {
        float fGain;
        if (arInput.GetFlag(bhkCharacterController::CHASEBIP | bhkCharacterController::FOLLOWRAGDOLL))
            fGain = 1.0f;
        else
            fGain = arInput.GetJumpMoveGain();
#ifdef VIBLIVION
        // Scale per-step air steering/drag gain exponentially so midair deceleration matches the 1/60s reference step at any FPS.
        const float fRefStep = 1.0f / 60.0f;
        if (arInput.StepInfo.m_deltaTime > 0.0f && fabsf(arInput.StepInfo.m_deltaTime - fRefStep) > 1e-6f
            && fGain > 0.0f && fGain < 1.0f)
        {
            fGain = 1.0f - powf(1.0f - fGain, arInput.StepInfo.m_deltaTime / fRefStep);
        }
#endif
        hkCharacterMovementUtil::hkMovementUtilInput muInput;
        muInput.m_gain = fGain;
        muInput.m_forward = arInput.ForwardVec;
        muInput.m_maxVelocityDelta = fMaxVelocityDelta;
        muInput.m_up = arInput.UpVec;
        muInput.m_surfaceNormal = arInput.UpVec;
        muInput.m_surfaceVelocity = arInput.m_surfaceVelocity;
        muInput.m_currentVelocity = arInput.OutVelocity;
        float fY = arInput.Direction.getSimdAt(1);
        float fX = arInput.Direction.getSimdAt(0);
        muInput.m_desiredVelocity(0) = fY;
        muInput.m_desiredVelocity(1) = fX;
        muInput.m_desiredVelocity(2) = 0.0f;
        muInput.m_desiredVelocity(3) = 0.0f;
        hkCharacterMovementUtil::calculateMovement(muInput, arInput.OutVelocity);
        const hkVector4& rUp = arInput.UpVec;
        hkVector4 kRemove;
        hkReal fDot;
        _mm_store_ss(&fDot, rUp.dot3(arInput.OutVelocity).getQuad());
        kRemove.setMul4(hkSimdReal(_mm_sub_ss(_mm_set_ss(-0.0f), _mm_set_ss(fDot))), rUp);
        arInput.OutVelocity.add4(kRemove);
        const hkVector4& rUp2 = arInput.UpVec;
        kRemove.setMul4(rUp2.dot3(muInput.m_currentVelocity), rUp2);
        arInput.OutVelocity.add4(kRemove);
    }
    arInput.GethkWorld()->markForRead();
    hkVector4 gravity = arInput.GethkWorld()->getGravity();
    arInput.GethkWorld()->unmarkForRead();
    gravity.mul4(arInput.fGravity);
    gravity.mul4(arInput.StepInfo.m_deltaTime);
    arInput.OutVelocity.add4(gravity);
    arInput.UpdateDamage();
}
