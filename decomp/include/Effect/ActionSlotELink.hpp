#pragma once

#include "Actor/EventPlayer.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class EventPlayerHost;
struct S_004A19EC__10;
namespace sead { class Heap; }
namespace xlink { class ActionSlotELink; }
namespace xlink { class BoneELink; }
namespace xlink { class CreateArgELink; }
namespace xlink { class HandleELink; }
namespace xlink { class LocatorELink; }
namespace xlink { class ResActionELink; }
namespace xlink { class ResTriggerELink; }
namespace xlink { class RootParam; }
namespace xlink { class SystemELink; }
namespace xlink { class TriggerStateELink; }
namespace xlink { class UserInstanceELink; }
namespace xlink { class UserResourceELink; }
namespace xlink { class UserResourceNodeELink; }

// A named course of effects, which its triggers start at their frames.
// 0xc bytes, as far as is known
class xlink::ResActionELink
{
public:
    s32 mNameOffset; // 0
    const char* mName; // 4
    s16 mFirstTrigger; // 8
    s16 mLastTrigger; // A
};

// One object that plays effects by name.
// 0x5c bytes, as far as is known
class xlink::UserInstanceELink
{
public:
    UserInstanceELink(xlink::CreateArgELink* arg, xlink::SystemELink* system, xlink::UserResourceNodeELink* resource, sead::Heap* heap); // 004A210C
    static void emit(xlink::HandleELink* out, xlink::UserInstanceELink* user, xlink::LocatorELink* locator, s32 condition0, s32 condition1, s32 condition2); // 00110DF0
    void changeAction(const char* name, s32 frame, s32 slot); // 0010F958
    static void emit(xlink::HandleELink* out, xlink::UserInstanceELink* user, const char* name, xlink::ResTriggerELink* trigger, xlink::ActionSlotELink* actionSlot); // 001107D8
    void setActionFrame(s32 frame, s32 slot); // 004A1CC8
    void searchAsset(xlink::LocatorELink* locator, const char* name); // 00581010
    static void searchAndEmit(xlink::HandleELink* out, xlink::UserInstanceELink* user, const char* name); // 004A1B9C
    void changeRoot(xlink::RootParam* root); // 004A20B4
    void setUp(sead::Heap* heap); // 004A1BFC
    void killAll(); // 004A1B00
    void fadeAll(); // 004A1CDC
    void setUpBones(); // 004A1D58

    sead::ListNode mListNode; // 0
    xlink::SystemELink* mSystem; // 8
    xlink::UserResourceNodeELink* mResource; // C
    EventPlayerHost* mHost; // 10
    sead::Matrix34f* mRootMatrix; // 14
    sead::Matrix34f* mGivenRootMatrix; // 18
    sead::Vector3f* mRootTranslation; // 1C
    sead::Vector3f* mRootScale; // 20
    s32 mConditions[3]; // 24
    EventPlayer* mPlayer; // 30
    u8 mGroupId; // 34
    u8 unk35[0x3];
    xlink::ActionSlotELink* mActionSlots; // 38
    s32 mActionSlotNum; // 3C
    u8 unk40[0x2];
    u8 mIsClipped; // 42
    u8 unk43[0x1];
    sead::OffsetListHead mEvents; // 44
    xlink::BoneELink* mBones; // 54
    xlink::TriggerStateELink* mTriggerStates; // 58
};

// 0x4 bytes, as far as is known
struct S_004A19EC__10
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
class xlink::ActionSlotELink
{
public:
    ActionSlotELink(); // 004A1AE0
    void changeAction(const char* name, s32 frame, xlink::UserInstanceELink* user); // 0010F970
    void changeAction(xlink::ResActionELink* action, s32 frame, xlink::UserInstanceELink* user, xlink::UserResourceELink* resource); // 0010FD9C
    void reset(xlink::UserInstanceELink* user); // 004A19EC

    xlink::ResActionELink* mAction; // 0
    s32 mFrame; // 4
    s32 mLastFrame; // 8
};
