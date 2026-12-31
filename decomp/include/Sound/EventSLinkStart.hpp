#pragma once

#include "Sound/SoundEventState.hpp"
#include "Sound/SoundLinkSearch.hpp"
#include "Sound/SoundPlayer.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class SoundSource;
namespace xlink { class EventSLink; }
namespace xlink { class ResTriggerSLink; }
namespace xlink { class SystemSLink; }
namespace xlink { class UserInstanceSLink; }

// One sound that is being played.
// 0x48 bytes, as far as is known
class xlink::EventSLink
{
public:
    EventSLink(); // 004A72B4
    void init(xlink::UserInstanceSLink* user, xlink::LocatorSLink* locator, xlink::SystemSLink* system, s32 id); // 00110EE8
    void fadeTrigger(xlink::ResTriggerSLink* trigger); // 00110AC0
    void stop(xlink::LocatorSLink* locator); // 004A7020
    void free(bool isStopping); // 004A6DE0
    SoundEventState calc(); // 004A6E40
    SoundEventState start(); // 004A7058
    void updatePosition(); // 004A71C4

    sead::ListNode mListNode; // 0
    xlink::LocatorSLink mLocator; // 8
    xlink::UserInstanceSLink* mUser; // 1C
    SoundSource* mSoundSource; // 20
    SoundEventState mState; // 24
    u8 unk25[0x3];
    f32 mVolume; // 28
    f32 mPitch; // 2C
    f32 mLowPassFilter; // 30
    s32 mDelay; // 34
    s32 mIsHeld; // 38
    s32 mId; // 3C
    s32 unk40; // 40
    nw::snd::SoundHandle mSoundHandle; // 44
};
