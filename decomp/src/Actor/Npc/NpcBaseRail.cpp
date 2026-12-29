#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void NpcBase::initRailWalker(bool isOneWay, bool isReversed, bool skipsRandomly, f32 speed, bool skipsUnseen, s32 angle, sead::Vector3f* position)
{
    mRailWalker.mIsOneWay = isOneWay;
    mRailWalker.mIsReversed = isReversed;
    mRailWalker.mSkipsRandomly = skipsRandomly;
    mRailWalker.mSkipsUnseen = skipsUnseen;
    mRailWalker.mSpeed = speed;
    mRailWalker.mAngle = angle;
    mRailWalker.initialize(position);
    mRailWalker.mSlowsInTurns = 1 & ~((u32)mNpcFlags >> 0xD);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}

f32 NpcBase::startRail(s32 rail, u8 isReversed)
{
    f32 x;
    mSpeed = 0.0f;
    if (mAnim != mRunAnim) playAnim(mWalkAnim, -1);
    f32 speed = mAnim == mRunAnim ? mRunSpeed : mWalkSpeed;
    mRailWalker.start(this, rail, isReversed, speed, true);
    mRailWalker.mSlowsInTurns = 1 & ~((u32)mNpcFlags >> 0xD);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    return speed;
}
