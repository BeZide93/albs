#include "Actor/Enemy/EnemyFunguinStates.hpp"

#include "Actor/Enemy/EnemyFunguin.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyFunguin::executeSlipEd()
{
    f32 x = mSpeed * 0.9f;
    mSpeed = x;
    setVelocity(mAngle, x);
    if (isAnimEnd()) mStateMachine.change(cState_Wait);
}

void EnemyFunguin::executeSlipMd()
{
    s32 b1c;
    if (mIsReflected) {
        s32 reflectedAngle = mReflectedAngle;
        mSlideAngle = reflectedAngle;
        mIsReflected = false;
        setVelocity(reflectedAngle, mSpeed);
        b1c = mAngle - mSlideAngle;
        s32 turnLeft = absAngle(&b1c);
        if ((u32)turnLeft > (u32)sEnemyFunguinSlideTurnMax) mAngle = mSlideAngle;
    }
    s32 slideAngle = mSlideAngle;
    if (slideAngle != mAngle) chaseRate(&mAngle, slideAngle, sEnemyFunguinSlideTurnStep, 0x7FFFFFFF, 0.25f);
    s32 slideFrames = 0x78;
    u32 timer = mStateMachine.mTimer;
    if (mIsBig) slideFrames = 0xF0;
    if ((s32)timer >= slideFrames) mStateMachine.change(cState_SlipEd);
    playSE2(sead::SafeString("SE_Funguin_SLIDE"), NULL);
}

void EnemyFunguin::executeSlipSt()
{
    if (isAnimEnd()) mStateMachine.change(cState_SlipMd);
    if (getAnimFrame() >= 21.0f) playSE2(sead::SafeString("SE_Funguin_SLIDE"), NULL);
}

void EnemyFunguin::executeSwitch()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Walk);
}

void EnemyFunguin::enterDie()
{
    die(-1);
}

void EnemyFunguin::enterRun()
{
    playAnim(5, -1, 0);
}

void EnemyFunguin::enterHide()
{
    mEnemyFlags &= ~1;
    mParts.showModels(false);
    mEnemyFlags &= ~2;
    mParts.showShadows(false);
}

void EnemyFunguin::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    playAnim(0, -1, 0);
}

void EnemyFunguin::enterWalk()
{
    playAnim(7, -1, 0);
}

void EnemyFunguin::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Hide) return;
    mStateMachine.change(mLife <= 0 ? 9 : 3);
}

void EnemyFunguin::exitSwitch(s32 next)
{
    mEnemyFlags = (mEnemyFlags | 128) & ~0x4000;
}

void EnemyFunguin::enterSlipEd()
{
    playAnim(0xA, -1, 0);
}

void EnemyFunguin::enterSlipMd()
{
    playAnim(9, -1, 0);
}

void EnemyFunguin::enterSlipSt()
{
    mSpeed = 0.08f;
    setVelocity(mAngle, 0.08f);
    playAnim(8, -1, 0);
    mSlideAngle = mAngle;
}

void EnemyFunguin::enterSwitch()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    playAnim(0, -1, 0);
    mEnemyFlags = mEnemyFlags & ~128 | 0x4000;
}

void EnemyFunguin::enterReaction()
{

}
