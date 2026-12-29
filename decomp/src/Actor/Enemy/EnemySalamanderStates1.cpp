#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/EnemySalamander.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void EnemySalamander::enterDie()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    die(-1);
    mEnemyFlags |= 0x1000;
}

void EnemySalamander::executePreBurn()
{
    if (isAnimEnd()) mStateMachine.change(cState_Burn);
}

void EnemySalamander::executeIgnition()
{
    f32 x;
    if (!chase(&mAngle, mMoveAngle, 0x2D82D80)) {
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
    } else {
        setVelocity(mAngle, 0.06f);
    }
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) {
        f32 x5 = getMaterialAnimFrame();
        flameAnim->mTracks->mSpeed = x5 / getMaterialAnimFrameMax();
    }
    if (isMaterialAnimEnd()) mStateMachine.change(cState_Walk00);
}

void EnemySalamander::enterBurn()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(6, -1, 0);
    playMaterialAnim(1, 0);
    setMaterialAnimSpeed(1.0f);
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) flameAnim->mTracks->mSpeed = 0.0f;
    changeHitAttr(getHitAttr(0));
    mIsBurning = true;
}

void EnemySalamander::enterWait()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(3, -1, 0);
    setAnimSpeed(1.0f);
    changeMaterialAnim(0, false);
    setMaterialAnimFrame(getMaterialAnimFrameMax());
    setMaterialAnimSpeed(0.0f);
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) flameAnim->mTracks->mSpeed = 0.0f;
    changeHitAttr(getHitAttr(1));
    mIsBurning = false;
    mIsTurning = false;
    mStateTimer.mDuration = 2;
    mStateTimer.mRate = 0.5f;
    mStateTimer.mTime = 0;
}

void EnemySalamander::enterWind()
{
    playAnim(2, -1, 0);
    changeMaterialAnim(0, false);
    setMaterialAnimSpeed(1.0f);
    Animator* flameAnim = mFlameAnim;
    if (flameAnim) flameAnim->mTracks->mSpeed = 1.0f;
    mIsBurning = false;
    changeHitAttr(getHitAttr(1));
}

void EnemySalamander::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState == cState_Walk00) {
        if (mLife > 0) {
            if (mHitCounter.mTime >= mHitCounter.mDuration) {
                mStateMachine.change(cState_PreBurn);
                return;
            }
            if (!mIsBurning) {
                mStateMachine.change(cState_Walk01);
                return;
            }
            mStateMachine.change(cState_Walk00);
            return;
        }
        mStateMachine.change(cState_Die);
    }
}

void EnemySalamander::executePreAppeal()
{
    if (!mIsFocused) return;
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
        return;
    }
    mStateMachine.change(cState_PreBurn);
}
