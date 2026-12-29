#include "Actor/Actor.hpp"
#include "Actor/Boss/EnemyHagureBoss.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

void EnemyHagureBoss::enterAttack2()
{
    startState(false);
    mStateTimer.mTime = 0;
    updateAlpha(false);
    playAnim(4, -1, 0);
}

void EnemyHagureBoss::enterAttack3()
{
    startState(false);
    mAttack3Count++;
    playAnim(6, -1, 0);
}

void EnemyHagureBoss::enterAttack4()
{
    startState(false);
    mStep = 0;
    mSpinsNext = false;
    mAttack3Count = 0;
    mStateTimer.mDuration = 0x12C;
    mStateTimer.mRate = 0.0033333334f;
    mStateTimer.mTime = 0;
    playAnim(7, -1, 0);
}

void EnemyHagureBoss::enterAttack5()
{
    mStep = 0;
    startState(false);
    mMoveAngle = mAngle;
    s32 frames = (s32)getRandom()->getU32(0xC8) + 0xC8;
    mStateTimer.mDuration = frames;
    if (frames == 0) {
        mStateTimer.mRate = 0.0f;
    } else {
        mStateTimer.mRate = 1.0f / (f32)(u32)frames;
    }
    mStateTimer.mTime = 0;
    changeAnim(0x15, -1, 0);
}

void EnemyHagureBoss::enterAttack6()
{
    f32 x;
    mStep = 1;
    u32 extraSwings = getRandom()->getU32(3);
    mStep = extraSwings + mStep;
    startState(false);
    mSpeed = 0.0f;
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    mMoveAngle = mAngle;
    changeAnim(0x16, -1, 0);
}

void EnemyHagureBoss::enterBackStep()
{
    sead::Vector3f fromPlayer2;
    sead::Vector3f fromPlayer;
    s32 blendFrames;
    s32 anim;
    fromPlayer = *&sead::Vector3f::zero;
    fromPlayer2.setSub(mPosition, *Actor::getPlayerPosition());
    startState(false);
    disableContacts();
    endAttack();
    mAlpha = 1.0f;
    mMoveAngle = angleOf(fromPlayer2);
    mSpeed = 0.8f;
    if (mHasBlocked) {
        mSpeed = 0.4f;
        changeAnim(0x1E, 0, 0);
    } else {
        if (mPhase == 3) {
            blendFrames = 0xC;
            anim = 1;
        } else {
            blendFrames = -1;
            anim = 0;
        }
        changeAnim(anim, blendFrames, 0);
    }
    mShieldBody->mIsEnabled = false;
}

void EnemyHagureBoss::enterReaction()
{
    endAttack();
    mHasBlocked = false;
    mAlpha = 1.0f;
    if (!mHasLostShield) mShieldHitShape->mAttribute = 0x247;
}

void EnemyHagureBoss::executeReactionWait()
{
    if (isAnimFrame(getAnimFrameMax())) {
        if (mPhase >= 3) {
            mStateMachine.change(cState_Move);
            return;
        }
        mStateMachine.change(cState_Warp);
    }
}
