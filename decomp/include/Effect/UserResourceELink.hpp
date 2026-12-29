#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class EffectNameTable;
class EventPlayerArg;
class EventPlayerHost;
struct S_004A210C_C;
struct S_004A210C___18;
struct S_004A21EC_18;
namespace sead { class Heap; }
namespace xlink { class CreateArgELink; }
namespace xlink { class ResActionELink; }
namespace xlink { class ResAssetELink; }
namespace xlink { class ResAssetSetELink; }
namespace xlink { class ResTriggerELink; }
namespace xlink { class ResUserHeaderELink; }
namespace xlink { class ResourceBuffer; }
namespace xlink { class SystemELink; }
namespace xlink { class UserResourceELink; }
namespace xlink { class UserResourceNodeELink; }

// 0x28 bytes, as far as is known
class xlink::UserResourceELink
{
public:
    UserResourceELink(xlink::UserResourceNodeELink* node, xlink::SystemELink* system); // 004A25C8
    xlink::ResAssetSetELink* searchSet(const char* name); // 00111008
    xlink::ResAssetELink* searchAsset(xlink::ResAssetSetELink* set, s32 condition0, s32 condition1, s32 condition2); // 001113A0
    xlink::ResActionELink* searchAction(const char* name); // 001102AC
    void setHeader(xlink::ResUserHeaderELink* header); // 004A21EC
    void setUp(); // 004A21F8

    xlink::ResUserHeaderELink* mHeader; // 0
    s32 unk4; // 4
    xlink::ResAssetELink* mAssets; // 8
    s32 mParams; // C
    xlink::ResTriggerELink* mTriggers; // 10
    xlink::ResAssetSetELink* mSets; // 14
    xlink::ResActionELink* mActions; // 18
    const char* mNames; // 1C
    xlink::UserResourceNodeELink* mNode; // 20
    xlink::SystemELink* mSystem; // 24
};

// 0x1c bytes, as far as is known
class xlink::ResUserHeaderELink
{
public:
    s32 mVersion; // 0
    s32 mAssetNum; // 4
    s32 mTriggerNum; // 8
    s32 mSetNum; // C
    s32 mActionNum; // 10
    s32 mNameOffset; // 14
    s32 mParamNum; // 18
};

// 0x4 bytes, as far as is known
struct S_004A21EC_18
{
    s32 unk0; // 0
};

// When an effect of an action plays, in frames. Two actions share an effect if the triggers have the same id.
// 0x3c bytes, as far as is known
class xlink::ResTriggerELink
{
public:
    S_004A21EC_18 unk0; // 0
    s32 mId; // 4
    s32 unk8; // 8
    const char* mSetName; // C
    s32 mStartFrame; // 10
    s32 mEndFrame; // 14
    u8 unk18[0x4];
    s32 mBoneName; // 1C
    u8 unk20[0x1c];
};

// 0x18 bytes, as far as is known
class xlink::CreateArgELink
{
public:
    const char* mName; // 0
    void* mHost; // 4
    sead::Matrix34f* mMatrix; // 8
    sead::Vector3f* mPosition; // C
    sead::Vector3f* mScale; // 10
    s32 mActionSlotNum; // 14
};

// 0x4 bytes, as far as is known
struct S_004A210C_C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004A210C___18
{
    u8 unk0[0x4];
};

// Keeps the effect data of one kind of object for all objects that use it.
// 0x34 bytes, as far as is known
class xlink::UserResourceNodeELink
{
public:
    UserResourceNodeELink(const char* name, sead::Heap* heap, xlink::SystemELink* system); // 004A27A4
    void setUp(xlink::ResourceBuffer* resources); // 004A2754

    sead::ListNode mListNode; // 0
    const char* mUserName; // 8
    xlink::UserResourceELink* mResource; // C
    sead::ListImpl mUsers; // 10
    s32 mUsersOffset; // 1C
    EffectNameTable* mConditionNames[3]; // 20
    sead::Heap* mHeap; // 2C
    s32 mIgnoredErrors; // 30
};

void setUpEventPlayerArg(EventPlayerArg* arg, const char* name, EventPlayerHost* host); // 004A20EC

extern u8 data_007161D8[];
