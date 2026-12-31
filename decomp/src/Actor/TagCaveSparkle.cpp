#include "Actor/TagCaveSparkle.hpp"

#include "Actor/Actor.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void TagCaveSparkle::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (!events) return;
    events->update(true, (f32)(u32)newTimer);
}

void TagCaveSparkle::executeWait()
{
    if (mFlagNums[0] != 0 && isFlagOn(0) && !mHasSparkled) {
        mHasSparkled = true;
        setFlag(0, false);
        playSE(sead::SafeString("SE_CaveSparkle_FLASH"), NULL);
        mStateMachine.change(cState_Sparkle);
    }
}

TagCaveSparkle::TagCaveSparkle(ActorParam* param)
    : Actor(param)
{
    s32 arg[10];
    f32 x;
    unk430 = *&sead::Vector3f::zero;
    mHasSparkled = false;
    field<s32>(arg, 0x24) = (s32)&mStateMachine;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &TagCaveSparkle::executeWait, NULL);
    mStateMachine.registerState(cState_Sparkle, "cState_Sparkle", NULL, &TagCaveSparkle::executeSparkle, NULL);
    ((StateMachine<TagCaveSparkle>*)field<s32>(arg, 0x24))->change(cState_Wait);
    new (arg) EventPlayerArg(Actor::getEventPlayerName()->cstr(), &((EventPlayerHost&)*this));
    makeRotation(&mEffectMatrix, param->mAngleX, param->mAngleY, param->mAngleZ);
    mEffectMatrix.m[0][3] = mStartPosition.x;
    mEffectMatrix.m[1][3] = mStartPosition.y;
    mEffectMatrix.m[2][3] = mStartPosition.z;
    field<s32>(arg, 0x8) = (s32)&mEffectMatrix;
    ((EventPlayerHost&)*this).createEventPlayerFromArg((EventPlayerArg*)arg, NULL);
}

TagCaveSparkle::~TagCaveSparkle()
{

}
