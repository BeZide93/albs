#include "Actor/Enemy/EnemySoldierStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemySoldier.hpp"
#include "Actor/Enemy/EnemySoldierSpeeds.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Types.hpp"

void EnemySoldier::onFound()
{
    mStateMachine.change(cState_Charge);
    mLostFrames = 0x1E;
}

void EnemySoldier::exitAvoidWall(s32 next)
{
    mWatchesForPlayer = true;
    mSpeed = mSpeeds->mWalkSpeed;
    mEnemyFlags &= ~8;
}

void EnemySoldier::enterAvoidWall()
{
    sead::Vector3f offset;
    s32 angle;
    s32 side;
    s32 wallAngle = angleOf(mHitWallNormal);
    s32 avoidSide = mAvoidSide;
    f32 distance = 1.5f;
    mWallAngle = wallAngle;
    if (avoidSide == 1) {
        distance = 2.25f;
        angle = wallAngle + (s32)(s32)0xC0000000;
        mAvoidSide = 3;
    } else if (avoidSide == 2) {
        distance = 2.25f;
        angle = wallAngle + 0x40000000;
        mAvoidSide = 3;
    } else {
        if (sPadMgr->mRandom.getU32(0x64) < 0x32) {
            angle = wallAngle + 0x40000000;
            side = 1;
        } else {
            side = 2;
            angle = wallAngle + (s32)(s32)0xC0000000;
        }
        mAvoidSide = side;
    }
    makeVector(&offset, angle, distance);
    offset.setAdd(offset, mPosition);
    mTarget = offset;
    f32 speed = mSpeeds->mChargeSpeed;
    mSpeed = speed;
    setVelocity(angle, speed);
    mWatchesForPlayer = false;
    mLostFrames = 0;
    mEnemyFlags |= 8;
    mWaitFrames = 0;
}
