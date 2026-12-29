#include "Actor/Boss/EnemyJewelRockStates3.hpp"

#include "Actor/Boss/BossCameraMode.hpp"
#include "Actor/Boss/EnemyJewelRock.hpp"
#include "Actor/Boss/EnemyJewelRockState.hpp"
#include "Actor/Object/ObjBombBaseParts.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Math/Vector.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void EnemyJewelRock::exitSuffer(s32 next)
{

}

void EnemyJewelRock::exitTailSt(s32 next)
{

}

void EnemyJewelRock::exitWeaken(s32 next)
{
    if (mHasShownWeaken) return;
    mHasShownWeaken = true;
    mEvent.mCameraMode = cBossCameraMode_Fixed;
    mEvent.clearActorsActive(cActorId_MojSwitchCandle);
    mEvent.clearActorsActive(cActorId_MojJewelRockCandle);
}

void EnemyJewelRock::enterSuffer()
{
    mBreakTimer.mDuration = 0x3C;
    mBreakTimer.mRate = 0.016666668f;
    mBreakTimer.mTime = 0;
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x = at->x;
    f32 y = at->y;
    mCameraTarget.z = at->z;
    mCameraTarget.x = x;
    mCameraTarget.y = y;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.start(-1, -1, false);
    mEvent.setActorsActive(cActorId_ObjBombS);
    mEvent.setActorsActive(cActorId_ObjJewelRockBullet);
    mEvent.setActorsActive(cActorId_ObjPotSkull);
    mEvent.setActorsActive(cActorId_ObjSwordBeam);
    rotateOffset(&mTargetPosition, &sEnemyJewelRockSufferCameraOffset);
    mTargetPosition.setAdd(mTargetPosition, mPosition);
    mIsMaskBreakStarted = true;
    mEnemyFlags = mEnemyFlags & ~128 | 0x4000;
}

void EnemyJewelRock::enterTailSt()
{
    playAnim(0xC, -1, 0);
}

void EnemyJewelRock::enterWeaken()
{
    f32 x;
    f32 y;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mHasWeakened = true;
    if (mHasShownWeaken) {
        playAnim(16, -1, 0);
        return;
    }
    sead::Vector3f* at = sCameraMgr->getAt();
    x = at->x;
    y = at->y;
    mCameraTarget.z = at->z;
    mCameraTarget.x = x;
    mCameraTarget.y = y;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.start(-1, -1, false);
    mEvent.setActorsActive(cActorId_MojSwitchCandle);
    mEvent.setActorsActive(cActorId_MojJewelRockCandle);
    rotateOffset(&mTargetPosition, &sEnemyJewelRockSufferCameraOffset);
    mTargetPosition.setAdd(mTargetPosition, mPosition);
}

// Turns first if the place isn't ahead.
void EnemyJewelRock::startMove(sead::Vector3f* position, EnemyJewelRockState state)
{
    sead::Vector3f toTarget;
    sead::Vector3f difference;
    s32 turn[2];
    EnemyJewelRockState nextState;
    mTargetPosition = *position;
    mNextState = state;
    s32 sEnemyJewelRockMoveMaxAngle2 = sEnemyJewelRockMoveMaxAngle;
    difference.setSub(*position, mPosition);
    toTarget = difference;
    s32 targetAngle = angleOf(toTarget);
    field<s32>(turn, 0x0) = mAngle - targetAngle;
    if ((u32)absAngle((s32*)turn) < (u32)sEnemyJewelRockMoveMaxAngle2) {
        nextState = state;
    } else {
        nextState = cEnemyJewelRockState_Turn;
    }
    mStateMachine.change(nextState);
}

void EnemyJewelRock::exitShiftEd(s32 next)
{
    mEvent.mCameraMode = cBossCameraMode_Fixed;
    mEvent.clearActorsActive(cActorId_MojSwitchCandle);
    mEvent.clearActorsActive(cActorId_MojJewelRockCandle);
    mEvent.clearActorsActive(cActorId_ObjBombS);
    mEvent.clearActorsActive(cActorId_ObjJewelRockBullet);
    mEvent.clearActorsActive(cActorId_ObjPotSkull);
    mEvent.clearActorsActive(cActorId_ObjSwordBeam);
    mEnemyFlags = (mEnemyFlags | 128) & ~0x4000;
}

void EnemyJewelRock::exitShiftSt(s32 next)
{

}

void EnemyJewelRock::enterPreBark()
{
    playAnim(5, -1, 0);
}

void EnemyJewelRock::enterShiftEd()
{
    playAnim(0x14, -1, 0);
    mShiftEndTimer.mDuration = 0x3C;
    mShiftEndTimer.mRate = 0.016666668f;
    mShiftEndTimer.mTime = 0;
    mShiftTimer.mDuration = 0x5A;
    mShiftTimer.mRate = 0.011111111f;
    mShiftTimer.mTime = 0;
}

void EnemyJewelRock::enterShiftSt()
{
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 x = at->x;
    f32 y = at->y;
    mCameraTarget.z = at->z;
    mCameraTarget.x = x;
    mCameraTarget.y = y;
    mEvent.mCameraMode = cBossCameraMode_Target;
    mEvent.mCameraTarget = &mCameraTarget;
    mEvent.start(-1, -1, false);
    mEvent.setActorsActive(cActorId_MojSwitchCandle);
    mEvent.setActorsActive(cActorId_MojJewelRockCandle);
    mEvent.setActorsActive(cActorId_ObjBombS);
    mEvent.setActorsActive(cActorId_ObjJewelRockBullet);
    mEvent.setActorsActive(cActorId_ObjPotSkull);
    mEvent.setActorsActive(cActorId_ObjSwordBeam);
    rotateOffset(&mTargetPosition, &sEnemyJewelRockShiftCameraOffset);
    mTargetPosition.setAdd(mTargetPosition, mPosition);
    mEnemyFlags = mEnemyFlags & ~128 | 0x4000;
}
