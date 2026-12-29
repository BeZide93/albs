#include "Actor/Actor.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyLeever.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyLeever::enterDie()
{
    die(-1);
}

void EnemyLeever::enterHide()
{
    mEnemyFlags &= ~0x84;
    mSpeed = 0.0f;
    playAnim(1, -1, 0);
    mEnemyFlags &= ~3;
    mSandDiver.useHiddenContacts();
    mSandDiver.hide();
    s32 duration = (s32)getRandom()->getU32(0x3C) + 0x3C;
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
}

void EnemyLeever::enterIdle()
{
    mEnemyFlags &= ~0x87;
    mSpeed = 0.0f;
    playAnim(1, -1, 0);
    mSandDiver.useHiddenContacts();
    mSandDiver.hide();
}

void EnemyLeever::enterMove()
{
    mEnemyFlags |= 0x87;
    s32 duration = (s32)getRandom()->getU32(0x78) + 0x78;
    mTimer.mDuration = duration;
    if (duration == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)duration;
    }
    mTimer.mTime = 0;
    s32 targetDuration = (s32)getRandom()->getU32(0x28) + 0x14;
    mTargetTimer.mDuration = targetDuration;
    if (targetDuration == 0) {
        mTargetTimer.mRate = 0.0f;
    } else {
        mTargetTimer.mRate = 1.0f / (f32)(u32)targetDuration;
    }
    mTargetTimer.mTime = 0;
    playAnim(1, -1, 0);
}

void EnemyLeever::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Idle) return;
    mStateMachine.change(mLife <= 0 ? 7 : 4);
}

void EnemyLeever::executeDisappear()
{
    u32 time = mTimer.mTime;
    if (time < mTimer.mDuration) {
        mTimer.mTime = (s32)time + 1;
    } else {
        mStateMachine.change(cState_Hide);
    }
    moveTo(Actor::getPlayerPosition());
}

void EnemyLeever::enterAppear()
{
    f32 x;
    mEnemyFlags &= ~0x84;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
    mEnemyFlags |= 3;
    playAnim(0, -1, 0);
    mSandDiver.rise(0x32);
}

void EnemyLeever::executeSandUpStop()
{
    applyGravity(&mVelocity.y, true, getGravity());
    if (!sActorMgr->mTable.findById(mSandPillarId)) {
        mSandPillarId = 0;
        mStateMachine.change(cState_Move);
    }
}

void EnemyLeever::enterReaction()
{

}

void EnemyLeever::enterDisappear()
{
    f32 x;
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags &= ~0x84;
    mTimer.mDuration = 0x1E;
    mTimer.mRate = 0.033333335f;
    mTimer.mTime = 0;
    playAnim(4, -1, 0);
    mSandDiver.dive(0x32);
}

void EnemyLeever::exitSandUpStop(s32 next)
{
    mEnemyFlags |= 0x100;
}

void EnemyLeever::enterSandUpStop()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEnemyFlags = (mEnemyFlags | 0x84) & ~0x100;
    changeAnim(1, -1, 0);
}
