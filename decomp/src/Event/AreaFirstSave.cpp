#include "Event/AreaFirstSave.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_00694454;
extern s32 data_00694458;
extern u8 data_00694464[];

void AreaFirstSave::enterIdle()
{

}

void AreaFirstSave::enterEvent()
{

}

void AreaFirstSave::enterEnable()
{

}

// One step from where the player is toward the middle of the area.
void AreaFirstSave::calcWalkTarget()
{
    sead::Vector3f direction;
    f32 x;
    s32 angle;
    direction.setSub(mPosition, *sPlayerMgr->mPlayerPosition);
    direction.y = 0.0f;
    direction.normalize();
    f32 directionZ = direction.z;
    f32 directionX = direction.x;
    if (directionZ == 0.0f && directionX == 0.0f) {
        angle = 0;
    } else if (!(directionZ >= 0.0f)) {
        if (!(directionX >= 0.0f)) {
            if (!(directionZ <= directionX)) {
                angle = (s32)(s32)0xC0000000 - atanTable(directionZ / directionX);
            } else {
                angle = atanTable(directionX / directionZ) + (s32)(s32)0x80000000;
            }
        } else if (!(-directionZ >= directionX)) {
            angle = atanTable(-directionZ / directionX) + 0x40000000;
        } else {
            angle = (s32)(s32)0x80000000 - atanTable(directionX / -directionZ);
        }
    } else if (!(directionX >= 0.0f)) {
        if (!(directionZ >= -directionX)) {
            angle = atanTable(directionZ / -directionX) + (s32)(s32)0xC0000000;
        } else {
            angle = -atanTable(-directionX / directionZ);
        }
    } else if (!(directionZ >= directionX)) {
        angle = 0x40000000 - atanTable(directionZ / directionX);
    } else {
        angle = atanTable(directionX / directionZ);
    }
    mWalkAngle = angle;
    mWalkTarget.setAdd(*sPlayerMgr->mPlayerPosition, direction);
    mWalkTarget.y = mPosition.y;
}

void AreaFirstSave::onEventCalc(Event* event)
{
    s32 talkOption[1];
    if (mIsTalkWanted == 1) {
        initTalkOption((u8*)talkOption);
        field<u8>(talkOption, 0x0) = 1;
        if (mAreaTalkEvent.TalkEvent::requestTalk(NULL, (u8*)talkOption, mModelName)) {
            mAreaTalkEvent.mTalker = &mAreaTalker;
            mIsTalkWanted = false;
            mStateMachine.change(cState_Event);
            calcWalkTarget();
            mIsPlayerWalking = false;
        }
    }
}

void AreaFirstSave::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void AreaFirstSave::executeIdle()
{
    if (isFlagOn(0)) mStateMachine.change(cState_Enable);
}

AreaFirstSave::AreaFirstSave(ActorParam* param)
    : TalkActor(param, 0xB), mShape(createShape(0)), mAreaTalker(this)
{
    mStateMachine.mOwner = NULL;
    mEventDelegate.mOwner = NULL;
    copy<2>((void*)mEventDelegate.mFunction, (void*)data_00694464);
    mWalkAngle = 0;
    mIsPlayerWalking = false;
    mIsTalkWanted = false;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &AreaFirstSave::enterIdle, &AreaFirstSave::executeIdle, NULL);
    mStateMachine.registerState(cState_Enable, "cState_Enable", &AreaFirstSave::enterEnable, &AreaFirstSave::executeEnable, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &AreaFirstSave::enterEvent, &AreaFirstSave::executeEvent, NULL);
    mStateMachine.change(cState_Idle);
    s32 v4 = data_00694454;
    s32 v5 = data_00694458;
    mEventDelegate.mOwner = this;
    mEventDelegate.mFunction[0] = v4;
    mEventDelegate.mFunction[1] = v5;
    mAreaTalkEvent.mFlowPlayer.mEventHandler = &mEventDelegate;
    mShape->update();
}

AreaFirstSave::~AreaFirstSave()
{

}
