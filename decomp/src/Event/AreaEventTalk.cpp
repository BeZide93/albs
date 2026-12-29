#include "Event/AreaEventTalk.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Actor/TalkOption.hpp"
#include "Collision/CollisionShape.hpp"
#include "Event/AreaEventTalkActorDelegate.hpp"
#include "Event/AreaEventTalkSoundDelegate.hpp"
#include "Event/Event.hpp"
#include "Event/EventCallback.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Field/MapFieldParts.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void AreaEventTalk::onEventCalc(Event* event)
{
    s32 talkOption[1];
    if (mIsTalkWanted) {
        initTalkOption((u8*)talkOption);
        field<u8>(talkOption, 0x0) = 1;
        if (mAreaTalkEvent.TalkEvent::requestTalk(NULL, (u8*)talkOption, mModelName)) {
            mIsTalkWanted = false;
            mAreaTalkEvent.mTalker = &mAreaTalker;
            mStateMachine.change(cState_Event);
        }
    }
}

// The actors that the area is linked to go on moving during its talk.
bool AreaEventTalk::isLinkedActor(ActorBase* actor)
{
    u8 linkCount = mLinkCount;
    s32 i = 0;
    if (linkCount > 0) {
        for (;;) {
            s16 links = mLinks[i * 3];
            if (links > 0) {
                ActorBase* actorBase = sActorMgr->mTable.findByPlacementId(links, 0);
                if (actorBase && actorBase == actor) break;
            }
            i++;
            if (i >= linkCount) return false;
        }
        return true;
    }
    return false;
}

// With 0 as its first argument the talk comes only once: flag 1 is set and the area goes.
void AreaEventTalk::onAreaTalkEnd()
{
    if ((u16)mArgs[0] == 0) {
        sMapMgr->setFlag(mFlagNums[1], mFlagKinds[1], true);
        mIsDead = true;
    }
}

void AreaEventTalk::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void AreaEventTalk::executeEnd()
{

}

s32 AreaEventTalk::applySoundArg()
{
    if (mArgs[3] > 0 && sPlayerMgr->isPlayerScaled()) func_004EB514(sSoundMgr, mArgs[3]);
    return 0;
}

void AreaEventTalk::executeWait()
{
    if (!sMapMgr->isFlagOn(mFlagNums[1], mFlagKinds[1])) {
        if (sMapMgr->isFlagOn(mFlagNums[0], mFlagKinds[0]) && !mIsTalkWanted) {
            if (checkHitInRoom(mShape, NULL, 0x100, NULL, NULL)) mIsTalkWanted = true;
        }
    } else {
        mStateMachine.change(cState_End);
    }
}

AreaEventTalk::AreaEventTalk(ActorParam* param)
    : TalkActor(param, 0xB),
      mShape(createShape(0)),
      mEndDelegate(this, &AreaEventTalk::onAreaTalkEnd),
      mAreaTalker(this),
      mIsTalkWanted(false)
{
    mShape->update();
    mSoundDelegate = AreaEventTalkSoundDelegate(this, &AreaEventTalk::applySoundArg);
    mActorDelegate = AreaEventTalkActorDelegate(this, &AreaEventTalk::isLinkedActor);
    mAreaTalkEvent.mActorCallback = (S_C_006EE328_1C*)&mActorDelegate;
    mAreaTalkEvent.mEndCallback = (EventCallback*)&mEndDelegate;

    mStateMachine.initialize(this, 4);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.registerState(cState_Wait, "cState_Wait", NULL, &AreaEventTalk::executeWait, NULL);
    mStateMachine.registerState(cState_Start, "cState_Start", NULL, &AreaEventTalk::executeStart, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", NULL, &AreaEventTalk::executeEvent, NULL);
    mStateMachine.registerState(cState_End, "cState_End", NULL, &AreaEventTalk::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    registerEventReceiver();
}

void func_004EB514(SoundMgr* a0, s32 a1)
{
    if ((u32)a1 >= 8) a1 = 0;
    a0->unk64 = a1;
}

s32 AreaEventTalk::getAction(ActionInfo* info)
{
    return 0;
}

sead::SafeString* AreaEventTalk::getEventPlayerName()
{
    return &sEmptyString;
}
