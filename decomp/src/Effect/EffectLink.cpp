#include "Actor/Boss/ObjMediumThunder.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Npc/NpcHinox.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Raw.hpp"
#include "Sound/EventSLinkStart.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundSource.hpp"
#include "Sound/SoundSourceFactory.hpp"
#include "Sound/SystemSLink.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

extern s32 sNextSoundEventId;

// Lets the effect end; one that never ends by itself makes no new particles from now on.
void xlink::EventELink::fade()
{
    s32 flags;
    xlink::ResAssetELink* asset = mAsset;
    if (!asset || asset->mIsLoop == 0) {
        flags = mFlags;
    } else {
        nw::eft::EmitterSet* emitterSet = mEffect.mEmitterSet;
        if (emitterSet && mEffect.mCreateId == emitterSet->mCreateId && emitterSet->mEmitterNum > 0) emitterSet->mIsFading = 1;
        flags = mFlags & ~4 | 8;
        mFlags = flags;
    }
    mFlags = flags & ~4 | 8;
}

// Keeps a sound going: starts it only if it is not being played already.
void xlink::UserInstanceSLink::hold(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::LocatorSLink* locator)
{
    s32 event;
    if (user->mIsPlayedByHost) {
        SoundSourceFactory* host = user->mHost;
        SoundSource* soundSource = host->create();
        out->mHostHandle = vcall<s32>(soundSource, 0x10, (s32)locator);
        out->mEvent = NULL;
        return;
    }
    if (!locator->mAsset && !locator->mTrigger) {
        out->mEvent = NULL;
        out->mHostHandle = 0;
        return;
    }
    sead::ListNode* node = user->mEvents.mStartEnd.mNext;
    s32 offset = user->mEvents.mOffset;
    for (;;) {
        event = (s32)((u8*)node + -offset);
        if (event == (s32)((u8*)user + -user->mEvents.mOffset + 0x3C)) {
            xlink::UserInstanceSLink::emit(out, user, locator);
            return;
        }
        if ((u32)(s32)locator->mAsset == (u32)field<s32>(event, 0xC) && (u32)(s32)locator->mTrigger == (u32)field<s32>(event, 0x10)) break;
        node = (sead::ListNode*)field<s32>(event, offset + 0x4);
    }
    field<s32>(event, 0x38) = 1;
    out->mEvent = (xlink::EventSLink*)event;
    out->mHostHandle = 0;
}

void xlink::UserInstanceSLink::emit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::LocatorSLink* locator)
{
    s32 b30[4];
    xlink::EventSLink* event = NULL;
    field<s32>(b30, 0x0) = (s32)event;
    field<s32>(b30, 0x4) = (s32)event;
    field<s32>(b30, 0x8) = (s32)event;
    field<s32>(b30, 0xC) = (s32)event;
    S_00110EE8_24* callback = user->mSystem->mCallback;
    if (callback) {
        field<s32>(b30, 0x4) = (s32)user;
        field<s32>(b30, 0x0) = (s32)locator;
        if (vcall<s32>(callback, 0x0, (s32)b30) != 0) {
            out->mEvent = event;
            out->mHostHandle = (s32)event;
            return;
        }
    }
    if (!user->mIsPlayedByHost) {
        xlink::EventSLink* eventSLink2 = event;
        if (locator->mAsset || locator->mTrigger) {
            xlink::EventSLink* newEvent = user->mSystem->allocEvent();
            if (newEvent) {
                newEvent->init(user, locator, user->mSystem, sNextSoundEventId);
                user->mEvents.mStartEnd.insertFront((sead::ListNode*)((u8*)newEvent + user->mEvents.mOffset));
                event = newEvent;
                user->mEvents.mCount++;
                s32 v5 = sNextSoundEventId + 1;
                sNextSoundEventId = v5;
                if (v5 == 0) sNextSoundEventId = 1;
            }
            out->mEvent = event;
            out->mHostHandle = (s32)eventSLink2;
            return;
        }
        out->mEvent = eventSLink2;
        out->mHostHandle = (s32)eventSLink2;
    } else {
        SoundSourceFactory* host = user->mHost;
        SoundSource* soundSource = host->create();
        out->mHostHandle = vcall<s32>(soundSource, 0xC, (s32)locator);
        out->mEvent = event;
    }
}
