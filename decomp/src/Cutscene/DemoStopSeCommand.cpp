#include "Cutscene/DemoStopSeCommand.hpp"

#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Cutscene/DemoActor.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Raw.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void xlink::UserInstanceSLink::stop(xlink::LocatorSLink* locator)
{
    if (mIsPlayedByHost) {
        SoundSourceFactory* host = mHost;
        SoundSource* soundSource = host->create();
        soundSource->stopByLocator(locator);
        return;
    }
    sead::ListNode* next = mEvents.mStartEnd.mNext;
    s32 offset = mEvents.mOffset;
    for (;;) {
        xlink::EventSLink* eventSLink = (xlink::EventSLink*)((u8*)next + -offset);
        if ((u32)(s32)eventSLink == (u32)(s32)((u8*)this + -mEvents.mOffset + 0x3C)) break;
        eventSLink->stop(locator);
        next = (sead::ListNode*)field<s32>(eventSLink, offset + 0x4);
    }
}

void xlink::EventSLink::stop(xlink::LocatorSLink* locator)
{
    xlink::ResAssetSLink* asset = mLocator.mAsset;
    if (!asset) return;
    if (asset == locator->mAsset) {
        mSoundHandle.stop(0);
        mState = cSoundEventState_Ended;
    }
}

void DemoStopSeCommand::execute(DemoMgr* demoMgr)
{
    s32 locator[5];
    s32 actorIndex = mActorIndex;
    DemoActor* actor = demoMgr->mActors[safeIndex(actorIndex, 16)];
    if (actor) {
        EventPlayer* eventPlayer_ = actor->getEventPlayer();
        const char* name = mName.cstr();
        if (eventPlayer_->mSounds) {
            ((xlink::LocatorSLink*)locator)->mTrigger = NULL;
            ((xlink::LocatorSLink*)locator)->mSoundId = -1;
            ((xlink::LocatorSLink*)locator)->unk0 = 0;
            ((xlink::LocatorSLink*)locator)->mAsset = NULL;
            ((xlink::LocatorSLink*)locator)->mKind = 0;
            eventPlayer_->mSounds->searchAsset(((xlink::LocatorSLink*)locator), name);
            eventPlayer_->mSounds->stop(((xlink::LocatorSLink*)locator));
        }
    }
}
