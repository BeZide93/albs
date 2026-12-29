#include "Actor/Object/TagItemEvent.hpp"

#include "Actor/ActorBase.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/TagItemEventKind.hpp"
#include "Actor/Object/TagItemEventState.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/TalkOption.hpp"
#include "Event/Event.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void TagItemEvent::onEventCalc(Event* event)
{
    s32 option[1];
    if (mState == cTagItemEventState_Talk) {
        initTalkOption((u8*)option);
        field<u8>(option, 0x0) = 1;
        if (mTalkEvent.TalkEvent::requestTalk(NULL, (u8*)option, mModelName)) mTalkEvent.mTalker = &mTalker;
    }
}

void TagItemEvent::calc()
{
    s32 newWaitFrames;
    u16 waitFrames;
    TagItemEventState state = mState;
    if (state == cTagItemEventState_Wait) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2) return;
        TagItemEventKind kind = mKind;
        if (kind == cTagItemEventKind_Hammer) {
            if (!sPlayerMgr2->isPlayerState(0x38)) return;
        } else {
            if (kind != cTagItemEventKind_Fire) {
                if (kind != cTagItemEventKind_Tornade) return;
                if (!sPlayerMgr2->isPlayerState(0x3B)) return;
                newWaitFrames = 0x64;
                mState = cTagItemEventState_Delay;
                goto LE;
            }
            if (sPlayerMgr2->isPlayerState(0x9C)) {
                mState = cTagItemEventState_Delay;
                mWaitFrames = 0x12;
                return;
            }
            if (!sPlayerMgr2->isPlayerState(0x34)) {
                if (!sPlayerMgr2->isPlayerState(0xA4)) return;
                mState = cTagItemEventState_Delay;
                mWaitFrames = 8;
                return;
            }
        }
        mState = cTagItemEventState_Delay;
        mWaitFrames = 0x23;
        return;
    }
    if (state != cTagItemEventState_Delay) return;
    waitFrames = mWaitFrames;
    if (waitFrames == 0) {
        mState = cTagItemEventState_Talk;
        return;
    }
    newWaitFrames = waitFrames - 1;
LE:;
    mWaitFrames = newWaitFrames;
}

TagItemEvent::~TagItemEvent()
{

}

void TagItemEvent::init()
{
    registerEventReceiver();
    ActorBase::init();
}
