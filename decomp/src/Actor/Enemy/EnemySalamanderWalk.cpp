#include "Actor/Enemy/EnemySalamanderWalk.hpp"

#include "Actor/ActorProfile.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/EnemySalamander.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void EnemySalamander::executeWalk00()
{
    s32 param[177];
    f32 x;
    if (!chase(&mAngle, mMoveAngle, 0x2D82D80)) {
        if (!mIsTurning) {
            setVelocity(mAngle, 0.06f);
            return;
        }
        mVelocity.x = 0.0f;
        mVelocity.y = 0.0f;
        mVelocity.z = 0.0f;
        return;
    }
    mIsTurning = false;
    setVelocity(mAngle, 0.06f);
    u32 time = mStateTimer.mTime;
    if (mStateTimer.mDuration > time) {
        mStateTimer.mTime = (s32)time + 1;
    } else {
        mMoveAngle = getRandom()->getU32();
        s32 walkFrames = (s32)getRandom()->getU32(0x78) + 0xB4;
        mStateTimer.mDuration = walkFrames;
        if (walkFrames == 0) {
            mStateTimer.mRate = 0.0f;
        } else {
            mStateTimer.mRate = 1.0f / (f32)(u32)walkFrames;
        }
        mStateTimer.mTime = 0;
    }
    u32 time2 = mFireTimer.mTime;
    if (time2 < mFireTimer.mDuration) {
        mFireTimer.mTime = (s32)time2 + 1;
    } else {
        ((ActorParam*)param)->mAngleY = 0;
        ((ActorParam*)param)->mAngleZ = 0;
        ((ActorParam*)param)->mAngleX = 0;
        ((ActorParam*)param)->mPlacementType = 0;
        ((ActorParam*)param)->mParentId = 0;
        field<s32>(((ActorParam*)param), 0x2C0) = 0;
        memcpy(((ActorParam*)param), &mParamProfile, 0x2C4);
        ((ActorParam*)param)->mProfile = ActorProfile::get(cActorId_ObjSalamanderFire);
        ((ActorParam*)param)->mPlacementId = -1;
        ((ActorParam*)param)->mPosition = mPosition;
        ((ActorParam*)param)->mArgs[0] = 0x1E0;
        ((ActorParam*)param)->mParentId = mId;
        sActorMgr->requestSpawn(((ActorParam*)param));
        mFireTimer.mDuration = 0x19;
        mFireTimer.mRate = 0.04f;
        mFireTimer.mTime = 0;
    }
}

void EnemySalamander::executeWalk01()
{
    f32 x;
    if (chase(&mAngle, mMoveAngle, 0x5B05B00)) {
        mIsTurning = false;
        setVelocity(mAngle, 0.12f);
        u32 time2 = mStateTimer.mTime;
        if (time2 < mStateTimer.mDuration) {
            mStateTimer.mTime = (s32)time2 + 1;
        } else {
            mStateMachine.change(cState_PreBurn);
        }
        return;
    }
    u32 time = mStateTimer.mTime;
    if (time < mStateTimer.mDuration) mStateTimer.mTime = (s32)time + 1;
    if (!mIsTurning) {
        setVelocity(mAngle, 0.12f);
        return;
    }
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
}
