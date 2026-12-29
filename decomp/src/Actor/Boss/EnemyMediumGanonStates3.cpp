#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyMediumGanon.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Types.hpp"

void EnemyMediumGanon::exitThrowTrident(s32 next)
{
    if (next == 0x21) return;
    setAlpha(1.0f);
    mEnemyFlags |= 0x84;
}

void EnemyMediumGanon::exitWallWaitLast(s32 next)
{
    mIsInWall = false;
    enableContact();
    mEnemyFlags |= 7;
}

void EnemyMediumGanon::exitWarpAwayDark(s32 next)
{
    setAlpha(1.0f);
    mEnemyFlags |= 0x84;
}

void EnemyMediumGanon::exitWarpToPlayer(s32 next)
{
    setAlpha(1.0f);
    mEnemyFlags |= 0x84;
}

void EnemyMediumGanon::enterThrowTrident()
{
    sead::Vector3f toPlayer;
    f32 x;
    if ((u8)mStateMachine.mPrevState != cState_Reaction) {
        mEnemyFlags |= 0x85;
        playAnim(0x13, -1, 0);
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        sead::Vector3f* playerPosition = Actor::getPlayerPosition();
        if (getWarpAwayPosition(&mMoveTarget)) {
            mMoveStart = mPosition;
            toPlayer.setSub(*playerPosition, mMoveTarget);
            mTargetAngle = angleOf(toPlayer);
        }
        mStateTimer.mDuration = 0x28;
        mStateTimer.mRate = 0.025f;
        mStateTimer.mTime = 0;
        mMoveTimer.mDuration = 0x55;
        mMoveTimer.mRate = 0.011764706f;
        mMoveTimer.mTime = 0;
        mWalkSpeed = 0.0f;
        mIsDodging = false;
        mEvent.shakeCamera(2);
        mStep = 0;
    }
}

void EnemyMediumGanon::enterWallWaitLast()
{
    mIsInWall = true;
    disableContact();
    mEnemyFlags &= ~7;
    s32 waitFrames = (s32)sPadMgr->mRandom.getU32(0x1FE) + 0x5A;
    mStateTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mStateTimer.mTime = 0;
    mIsFlatMirrored = true;
    mHasGuardedArrow = false;
    mWallSpeed = 0.0f;
    mStep = 0;
    unkC24 = 0;
    AnimRequest request(0, 0, false);
    mFlatAnimator->play(&request);
}

void EnemyMediumGanon::enterWarpAwayDark()
{
    sead::Vector3f toPlayer;
    f32 x;
    mWarpsInDark = false;
    mEnemyFlags = mEnemyFlags & ~0x84 | 1;
    playAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    mMoveTarget = mPosition;
    mMoveStart = mPosition;
    toPlayer.setSub(*playerPosition, mMoveTarget);
    mTargetAngle = angleOf(toPlayer);
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
    mEventPlayer.playNamed("WarpInDark");
    mMoveTimer.mDuration = 0x55;
    mMoveTimer.mRate = 0.011764706f;
    mMoveTimer.mTime = 0;
    mStep = 0;
    mWalkSpeed = 0.0f;
    mIsDodging = false;
}

void EnemyMediumGanon::enterWarpToPlayer()
{
    sead::Vector3f toPlayer;
    f32 x;
    mEnemyFlags = mEnemyFlags & ~0x84 | 1;
    playAnim(0, -1, 0);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    if (getWarpToPlayerPosition(&mMoveTarget)) {
        mMoveStart = mPosition;
        toPlayer.setSub(*playerPosition, mMoveTarget);
        mTargetAngle = angleOf(toPlayer);
    }
    mStateTimer.mDuration = 0xA;
    mStateTimer.mRate = 0.1f;
    mStateTimer.mTime = 0;
    mEventPlayer.playNamed("WarpIn");
    mMoveTimer.mDuration = 0x55;
    mMoveTimer.mRate = 0.011764706f;
    mMoveTimer.mTime = 0;
    mStep = 0;
    mWalkSpeed = 0.0f;
    mIsDodging = false;
}
