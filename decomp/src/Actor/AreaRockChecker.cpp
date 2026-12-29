#include "Actor/AreaRockChecker.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRockState.hpp"
#include "Actor/Object/MassRockUnit.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void AreaRockChecker::init()
{
    s32 rockActorId = -1;
    s32 actorId = getActorId();
    if (actorId == cActorId_AreaRockChecker) rockActorId = cActorId_MassRock;
    ActorMgr* sActorMgr2 = sActorMgr;
    ActorBase** end = sActorMgr2->mTable.mEnd;
    ActorBase** rockEntry = sActorMgr2->findNextActor(rockActorId, sActorMgr2->mTable.mActors);
    if (rockEntry != end) {
        ActorBase* rock = *rockEntry;
        s16 room = mRoom;
        s16 rockRoom = rock->mRoom;
        do {
            if (rockRoom == room) {
                mMassRockId = rock->mId;
                break;
            }
        } while (rockEntry != end);
    }
}

void AreaRockChecker::enterEnd()
{

}

void AreaRockChecker::enterWait()
{

}

void AreaRockChecker::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 newTimer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = newTimer;
    if (!events) return;
    events->update(true, (f32)(u32)newTimer);
}

void AreaRockChecker::executeEnd()
{

}

void AreaRockChecker::executeWait()
{
    if (mFlagNums[0] != 0 && !isFlagOn(0)) {
        s32 massRockId = mMassRockId;
        if (massRockId == 0) {
            s32 rockActorId = -1;
            s32 actorId = getActorId();
            ActorMgr* sActorMgr2 = sActorMgr;
            if (actorId == cActorId_AreaRockChecker) rockActorId = cActorId_MassRock;
            ActorBase** end = sActorMgr2->mTable.mEnd;
            ActorBase** rockEntry = sActorMgr2->findNextActor(rockActorId, sActorMgr2->mTable.mActors);
            if (rockEntry == end) return;
            ActorBase* rock = *rockEntry;
            s16 room = mRoom;
            s16 rockRoom = rock->mRoom;
            while (rockRoom != room) {
                if (rockEntry == end) return;
            }
            massRockId = rock->mId;
            mMassRockId = massRockId;
            if (massRockId == 0) return;
        }
        Actor* actor = sActorMgr->mTable.findById(massRockId);
        if (!actor) {
            mMassRockId = 0;
        } else {
            actor->getActorId();
            if (cActorId_MassRock != 0) {
                MassRock* massRock = sead::DynamicCast<MassRock>(actor);
                if (!massRock || !massRock->hasRockIn(&mBox)) {
                    setFlag(0, true);
                    mStateMachine.change(cState_End);
                }
            }
        }
    }
}

AreaRockChecker::AreaRockChecker(ActorParam* param)
    : Actor(param)
{
    sead::Vector3f max;
    sead::Vector3f min;
    f32 x;
    mStateMachine.mOwner = NULL;
    mBox.mMin.x = 3.40282347e38f;
    mBox.mMin.y = 3.40282347e38f;
    mBox.mMin.z = 3.40282347e38f;
    mBox.mMax.x = -3.40282347e38f;
    mBox.mMax.y = -3.40282347e38f;
    mBox.mMax.z = -3.40282347e38f;
    unk448 = 0;
    mMassRockId = 0;
    min = mPosition;
    max = mPosition;
    min.setMulAdd(-0.5f, mStartScale, min);
    max.setMulAdd(0.5f, mStartScale, max);
    mBox.mMin = min;
    mBox.mMax = max;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &AreaRockChecker::enterWait, &AreaRockChecker::executeWait, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &AreaRockChecker::enterEnd, &AreaRockChecker::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
}

AreaRockChecker::~AreaRockChecker()
{

}

bool MassRock::hasRockIn(sead::BoundBox3f* box)
{
    s32 i = 0;
    s32 rockNum = mUnits.mSize;
    MassRockUnit* buffer = mUnits.mBuffer;
    s32 v = i;
    if (rockNum != 0) {
        for (;;) {
            if (buffer[i].mState == cMassRockState_Idle) {
                f32 x = box->mMin.x;
                sead::Vector3f* rockPosition = &(mBlocks.at(v))->mPosition;
                f32 rockX = rockPosition->x;
                if (x <= rockX && rockX <= box->mMax.x) {
                    f32 rockY = rockPosition->y;
                    if (rockY >= box->mMin.y && rockY <= box->mMax.y) {
                        f32 rockZ = rockPosition->z;
                        if (rockZ >= box->mMin.z && rockZ <= box->mMax.z) break;
                    }
                }
            }
            i++;
            v++;
            if (i == rockNum) return false;
        }
        return true;
    }
    return false;
}

sead::SafeString* AreaRockChecker::getEventPlayerName()
{
    return &sEmptyString;
}
