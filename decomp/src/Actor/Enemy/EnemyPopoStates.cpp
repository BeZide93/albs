#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemyPopo.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/EaseAndAngle.hpp"
#include "Math/SinCos.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemyPopo::enterDie()
{
    s32 param[178];
    if ((u16)mArgs[2] == 1) {
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        ((ActorParam*)param)->reset();
        ((ActorParam*)&mParamProfile)->copyTo(((ActorParam*)param), getActorId());
        sActorMgr->spawn(((ActorParam*)param), 0);
    }
    die(-1);
}

void EnemyPopo::enterHide()
{
    mEnemyFlags &= ~0xB7;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

void EnemyPopo::enterWait()
{
    if (getAnim() == 1) {
        f32 frame = getAnimFrame();
        changeAnim(0, -1, 0);
        setAnimFrame(frame);
    } else {
        changeAnim(0, -1, 0);
    }
    mVelocity.x = 0.0f;
    mVelocity.z = 0.0f;
    s32 waitFrames = (s32)getRandom()->getU32(0x96) + 0x1E;
    mWaitTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mWaitTimer.mTime = 0;
}

void EnemyPopo::enterWalk()
{
    f32 cosine;
    f32 sine;
    s32 angleToPlayer;
    if (getAnim() == 0) {
        f32 frame = getAnimFrame();
        changeAnim(1, -1, 0);
        setAnimFrame(frame);
    } else {
        changeAnim(1, -1, 0);
    }
    u32 random = getRandom()->getU32(0x32);
    mWalkTimer.mDuration = random << 3;
    if ((s32)(random << 3) == 0) {
        mWalkTimer.mRate = 0.0f;
    } else {
        mWalkTimer.mRate = 1.0f / (f32)(u32)(random << 3);
    }
    mWalkTimer.mTime = 0;
    if (!mHitsWall) {
        angleToPlayer = getAngleToPlayer();
    } else {
        mHitsWall = false;
        u32 random2 = getRandom()->getU32();
        angleToPlayer = mWallAngle + (-(random2 >> 1) << 0x1E);
    }
    mMoveAngle = angleToPlayer;
    snapAngle(&mMoveAngle, 0x168);
    cosine = 0.0f;
    sine = 0.0f;
    sinCos(&sine, &cosine, mMoveAngle);
    mVelocity.x = sine * 0.0125f;
    mVelocity.z = cosine * 0.0125f;
}

void EnemyPopo::executeReaction()
{
    if ((u8)mReaction->mStateMachine.mState != cState_Hide) return;
    mStateMachine.change(mLife <= 0 ? 6 : 4);
}

void EnemyPopo::enterReady()
{
    s16 args = mArgs[3];
    if (args <= 0) {
        mWaitTimer.mDuration = 2;
        mWaitTimer.mRate = 0.5f;
        mWaitTimer.mTime = 0;
        return;
    }
    mWaitTimer.mDuration = args;
    if (args == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)args;
    }
    mWaitTimer.mTime = 0;
}

void EnemyPopo::exitAppear(s32 next)
{
    mVelocity.y = 0.0f;
    mEnemyFlags |= 0x86;
}

void EnemyPopo::enterAppear()
{
    f32 x;
    mEnemyFlags |= 0x31;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    playAnim(2, 0, 0);
    playSE(sead::SafeString("SE_Popo_APPEAR"), NULL);
}

void EnemyPopo::enterReaction()
{

}
