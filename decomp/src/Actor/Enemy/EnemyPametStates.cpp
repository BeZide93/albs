#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyPamet.hpp"
#include "Actor/Enemy/EnemyPametWalk.hpp"
#include "Math/VectorMath.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyPamet::executeReturn()
{
    shrinkCollision();
    mVelocity.y -= 0.013f;
    if (isAnimEnd() && isOnGround()) {
        mTarget = EnemyBase::getPlayerPosition();
        mStateMachine.change(cState_Walk);
        playSE(sead::SafeString("SE_Pamet_LAND_FOOTS"), NULL);
    }
}

void EnemyPamet::exitLie(s32 next)
{
    if (next != 5) mScale = 1.0f;
    mVelocity.z = 0.0f;
    mVelocity.x = 0.0f;
    mEnemyFlags |= 128;
}

void EnemyPamet::enterDie()
{
    die(-1);
}

void EnemyPamet::enterLie()
{
    makeVector(&mVelocity, mAngle + (s32)(s32)0x80000000, 0.033333335f);
    mVelocity.y = 0.0f;
    mVelocity.y = getJumpSpeed(0x1E, 0.01f, 0.0f, 0.0f);
    playAnim(1, -1, 0);
    mEnemyFlags &= ~128;
    changeHitAttr(mLyingHitAttr);
    mJumpHeight = mPosition.y;
    playSE(sead::SafeString("SE_Pamet_DRIVE_UP"), NULL);
    setShapeAttribute(mBodyShape, 0, 0, 1);
    setShapeAttribute(mBody2Shape, 0, 0, 1);
}

void EnemyPamet::executeReaction()
{
    shrinkCollision();
    if ((u8)mReaction->mStateMachine.mState != cState_Walk) {
        f32 speedY = mVelocity.y - 0.02f;
        if (-0.2f > speedY) speedY = -0.2f;
        mVelocity.y = speedY;
        stopFall(&mVelocity.y);
        return;
    }
    mScale = 1.0f;
    if (mLife <= 0) {
        mStateMachine.change(cState_Die);
        return;
    }
    if (mHitAttr == mLyingHitAttr) {
        mStateMachine.change(cState_Struggle);
        return;
    }
    mTarget = EnemyBase::getPlayerPosition();
    mStateMachine.change(cState_Walk);
}

void EnemyPamet::executeStruggle()
{
    shrinkCollision();
    mVelocity.y -= 0.01f;
    stopFall(&mVelocity.y);
    if ((s32)mStateMachine.mTimer >= 0x96) mStateMachine.change(cState_PreReturn);
}

void EnemyPamet::executePreReturn()
{
    shrinkCollision();
    mVelocity.y -= 0.01f;
    stopFall(&mVelocity.y);
    if ((s32)mStateMachine.mTimer >= 0x2D && isOnGround()) mStateMachine.change(cState_Return);
}

void EnemyPamet::exitReturn(s32 next)
{
    changeHitAttr(mDefaultHitAttr);
    mEnemyFlags |= 128;
}

void EnemyPamet::enterReturn()
{
    makeVector(&mVelocity, mAngle, 0.033333335f);
    mVelocity.y = 0.0f;
    mVelocity.y = getJumpSpeed(0x1E, 0.013f, 0.0f, 0.0f);
    playAnim(4, -1, 0);
    mEnemyFlags &= ~128;
    changeHitAttr(mDefaultHitAttr);
    mJumpHeight = mPosition.y;
    playSE(sead::SafeString("SE_Pamet_RETURN"), NULL);
}

void EnemyPamet::enterReaction()
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyPamet::exitPreReturn(s32 next)
{

}

void EnemyPamet::enterPreReturn()
{
    playAnim(3, -1, 0);
}
