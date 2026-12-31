#pragma once

#include "Library/OffsetListConstruct.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class ActorProfile;
class EffectCallback;
class EffectNameTable;
struct S_0010F958_4C;
struct S_0010F958_C;
struct S_0010F9AC_44;
struct S_0010F9AC_C;
struct S_0010FB48;
struct S_0010FB48__10;
struct S_0010FB48__2C;
struct S_0010FD9C_0;
struct S_0010FD9C_10;
struct S_00110080_0;
struct S_00110318_0;
struct S_004A1860;
struct S_004A1860_0;
struct S_004A1FCC;
struct S_004A1FCC_C;
struct S_004A323C;
struct S_004A323C__14;
struct S_004A323C__20;
struct S_004A323C__58;
struct S_004A323C__8;
struct S_004A323C__8_38_0;
struct S_004A323C__C;
struct S_004A3AC4;
class SoundSourceFactory;
namespace nw { namespace eft { class EmitterSet; } }
namespace sead { class Heap; }
namespace xlink { class ActionSlotSLink; }
namespace xlink { class BoneSLink; }
namespace xlink { class CreateArgSLink; }
namespace xlink { class EventELink; }
namespace xlink { class EventSLink; }
namespace xlink { class HandleSLink; }
namespace xlink { class LocatorSLink; }
namespace xlink { class ResActionSLink; }
namespace xlink { class ResAssetELink; }
namespace xlink { class ResAssetSetSLink; }
namespace xlink { class ResTriggerSLink; }
namespace xlink { class SystemSLink; }
namespace xlink { class UserInstanceELink; }
namespace xlink { class UserInstanceSLink; }
namespace xlink { class UserResourceELink; }
namespace xlink { class UserResourceNodeSLink; }
namespace xlink { class UserResourceSLink; }

// 0x3c bytes, as far as is known
struct S_0010FD9C_10
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x34];
};

// When a sound of an action plays, in frames. Flags: 1 once only, 8 held, 16 a sound id instead of a name.
// 0x3c bytes, as far as is known
class xlink::ResTriggerSLink
{
public:
    u8 unk0[0x4];
    xlink::ResActionSLink* mAction; // 4
    s32 mSoundId; // 8
    xlink::ResAssetSetSLink* mAssetSet; // C
    s32 mStartFrame; // 10
    s32 mEndFrame; // 14
    u16 mFlags; // 18
    s16 mFadeFrames; // 1A
    f32 mMinVolume; // 1C
    f32 mMaxVolume; // 20
    f32 mMinPitch; // 24
    f32 mMaxPitch; // 28
    f32 mMinLowPassFilter; // 2C
    f32 mMaxLowPassFilter; // 30
    s16 mMinDelay; // 34
    s16 mMaxDelay; // 36
    u8 unk38[0x4];
};

// 0x10 bytes, as far as is known
struct S_0010F9AC_C
{
    u8 unk0[0xc];
    xlink::UserResourceSLink* unkC; // C
};

// 0x14 bytes, as far as is known
struct S_0010FD9C_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_00110318_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_0010FB48__10
{
    s32 unk0; // 0
    S_0010FB48__10* unk4; // 4
};

// 0x3c bytes, as far as is known
struct S_00110080_0
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
    u8 unk14[0x24];
    s32 unk38; // 38
};

// 0x8 bytes, as far as is known
class xlink::HandleSLink
{
public:
    xlink::EventSLink* mEvent; // 0
    s32 mHostHandle; // 4
};

// 0x4 bytes, as far as is known
struct S_0010F9AC_44
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_0010F958_C
{
    u8 unk0[0xc];
    xlink::UserResourceELink* unkC; // C
};

// 0x4 bytes, as far as is known
struct S_0010F958_4C
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_004A1860
{
    S_004A1860_0* unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004A1860_0
{
    u8 unk0[0x8];
    s16 unk8; // 8
    s16 unkA; // A
};

// 0x54 bytes, as far as is known
struct S_004A1FCC
{
    u8 unk0[0x8];
    S_004A3AC4* unk8; // 8
    S_004A1FCC_C* unkC; // C
    u8 unk10[0x28];
    s32 unk38; // 38
    s32 unk3C; // 3C
    u8 unk40[0x4];
    sead::ListImpl unk44; // 44
    s32 unk50; // 50
};

// 0x3c bytes, as far as is known
struct S_004A323C__8
{
    u8 unk0[0x38];
    EffectCallback* unk38; // 38
};

// 0x14 bytes, as far as is known
struct S_004A323C__8_38_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x30 bytes, as far as is known
struct S_004A323C__14
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x10 bytes, as far as is known
struct S_004A323C__58
{
    S_004A323C__14* unk0; // 0
    u8 unk4[0xc];
};

// 0xc bytes, as far as is known
class xlink::ResAssetSetSLink
{
public:
    s32 mNameOffset; // 0
    const char* mName; // 4
    s16 mFirstAsset; // 8
    s16 mLastAsset; // A
};

// 0x4 bytes, as far as is known
struct S_0010FB48
{
    ActorProfile* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0010FB48__2C
{
    S_0010FB48__2C* unk0; // 0
};

// One object that plays sounds by name.
// 0x4c bytes, as far as is known
class xlink::UserInstanceSLink
{
public:
    UserInstanceSLink(xlink::CreateArgSLink* arg, xlink::SystemSLink* system, xlink::UserResourceNodeSLink* resource, sead::Heap* heap); // 004A6868
    static void hold(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::LocatorSLink* locator); // 001108B0
    static void emit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::LocatorSLink* locator); // 00110988
    void changeAction(const char* name, s32 frame, s32 slot); // 0010F9AC
    static void hold(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::ResTriggerSLink* trigger); // 00110080
    static void emit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, xlink::ResTriggerSLink* trigger); // 001100CC
    static void hold(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, const char* name, xlink::ResTriggerSLink* trigger); // 001101DC
    static void emit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, const char* name, xlink::ResTriggerSLink* trigger); // 00110244
    void fadeTrigger(xlink::ResTriggerSLink* trigger); // 00110118
    void searchAsset(xlink::LocatorSLink* locator, const char* name); // 005817C0
    void setUp(sead::Heap* heap); // 004A6528
    static void searchAndEmit(xlink::HandleSLink* out, xlink::UserInstanceSLink* user, const char* name); // 004A6694
    void setActionFrame(s32 frame, s32 slot); // 004A66FC
    void setUpBones(sead::Heap* heap); // 004A6568
    void stop(xlink::LocatorSLink* locator); // 004A6710
    void calc(); // 004A6784
    void calcEvents(); // 004A67CC

    sead::ListNode mListNode; // 0
    xlink::SystemSLink* mSystem; // 8
    xlink::UserResourceNodeSLink* mResource; // C
    SoundSourceFactory* mHost; // 10
    sead::Matrix34f* mRootMatrix; // 14
    sead::Vector3f* mRootPosition; // 18
    s32 mCondition0; // 1C
    s32 mCondition1; // 20
    xlink::ActionSlotSLink* mActionSlots; // 24
    s32 mActionSlotNum; // 28
    xlink::BoneSLink* mBones; // 2C
    s32 mBoneNum; // 30
    u8* mTriggerFlags; // 34
    bool mIsPlayedByHost; // 38
    u8 unk39[0x3];
    sead::OffsetListHead mEvents; // 3C
};

// 0x10 bytes, as far as is known
struct S_004A323C__C
{
    u8 unk0[0xc];
    xlink::UserResourceELink* unkC; // C
};

// 0xc bytes, as far as is known
struct S_004A323C__20
{
    sead::Vector3f* unk0; // 0
    sead::Vector3f* unk4; // 4
    sead::Vector3f* unk8; // 8
};

// 0x20 bytes, as far as is known
struct S_004A1FCC_C
{
    u8 unk0[0x18];
    s32 unk18; // 18
    s32 unk1C; // 1C
};

// Keeps the sound data of one kind of object for all objects that use it.
// 0x2c bytes, as far as is known
class xlink::UserResourceNodeSLink
{
public:
    UserResourceNodeSLink(const char* name, sead::Heap* heap, xlink::SystemSLink* system); // 004A6D68

    sead::ListNode mListNode; // 0
    const char* mUserName; // 8
    xlink::UserResourceSLink* mResource; // C
    sead::ListImpl mUsers; // 10
    s32 mUsersOffset; // 1C
    EffectNameTable* mConditionNames[2]; // 20
    sead::Heap* mHeap; // 28
};

// 0x14 bytes, as far as is known
struct S_004A3AC4
{
    u8 unk0[0xc];
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x3c bytes, as far as is known
struct S_004A323C
{
    s32 unk0; // 0
    u8 unk4[0x14];
    u16 unk18; // 18
    u8 unk1A[0x6];
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
};

s32 func_0010FBAC(const char* a0, const char* a1); // 0010FBAC
s32 func_0010FC68(sead::Vector3f* a0); // 0010FC68
void func_003E6F60(nw::eft::EmitterSet* a0, s32 a1); // 003E6F60
void func_004A1860(S_004A1860* a0, xlink::UserInstanceELink* a1); // 004A1860
void func_004A1AD4(s32* a0); // 004A1AD4
void func_004A1F20(xlink::UserInstanceELink* a0); // 004A1F20
void func_004A1FCC(S_004A1FCC* a0); // 004A1FCC
void func_004A2828(xlink::EventELink* a0); // 004A2828
s32 func_004A2934(xlink::EventELink* a0); // 004A2934
sead::Matrix34f* func_004A323C(sead::Matrix34f* a0, xlink::ResAssetELink* a1, S_004A323C* a2, xlink::UserInstanceELink* a3); // 004A323C
void func_004A3AC4(S_004A3AC4* a0, S_004A1FCC* a1); // 004A3AC4
void func_004A7480(xlink::UserInstanceSLink* a0); // 004A7480
