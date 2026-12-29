#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Math/Vector.hpp"
#include "System/Random.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00110DB8_84;
struct S_00110DB8_FC;
struct S_00110EE8_1C;
struct S_00110EE8_24;
struct S_00111008_0;
struct S_001110BC_0;
struct S_001110BC_24;
struct S_001110BC_24_0;
struct S_00111188_1C;
struct S_0011130C;
struct S_0011130C_48;
struct S_0011130C_48_0;
struct S_001114C0_4;
struct S_001114C0_8;
struct S_00111610_4;
struct S_00111610_8;
struct S_001118B8_4;
struct S_001118B8_8;
struct S_001118F8_4;
struct S_001118F8_8;
struct S_001119F4__170;
struct S_001119F4__170_0;
struct S_001119F4__170_0_14;
struct S_001119F4__174;
struct S_001119F4__174_0;
struct S_001119F4__180;
struct S_001119F4__A8;
struct S_001119F4__B8C8;
struct S_001119F4__BC;
struct S_001119F4__C4;
struct S_001119F4__C8;
struct S_001119F4__CC;
struct S_001119F4__D0;
struct S_00111C58_3C4;
struct S_007A912C;
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadPlayerCallback; } } } }
namespace xlink { class ActionSlotELink; }
namespace xlink { class EventELink; }
namespace xlink { class LocatorELink; }
namespace xlink { class ResAssetELink; }
namespace xlink { class ResAssetSLink; }
namespace xlink { class ResAssetSetELink; }
namespace xlink { class ResAssetSetSLink; }
namespace xlink { class ResTriggerELink; }
namespace xlink { class SystemELink; }
namespace xlink { class UserResourceNodeELink; }

// What an effect was started from: a name, one of its effects or a trigger.
// 0x10 bytes, as far as is known
class xlink::LocatorELink
{
public:
    xlink::ResAssetSetELink* mSet; // 0
    xlink::ResAssetELink* mAsset; // 4
    xlink::ResTriggerELink* mTrigger; // 8
    xlink::ActionSlotELink* mActionSlot; // C
};

// One sound of a name, played when the object's conditions fit; FFFF fits everything.
// 0x44 bytes, as far as is known
class xlink::ResAssetSLink
{
public:
    s32 mIndex; // 0
    xlink::ResAssetSetSLink* mSet; // 4
    s32 mConditionName0; // 8
    s32 mCondition0; // C
    s32 mConditionName1; // 10
    s32 mCondition1; // 14
    s32 mSoundName; // 18
    s32 mSoundId; // 1C
    f32 mMinVolume; // 20
    f32 mMaxVolume; // 24
    f32 mMinPitch; // 28
    f32 mMaxPitch; // 2C
    f32 mMinLowPassFilter; // 30
    f32 mMaxLowPassFilter; // 34
    s16 mMinDelay; // 38
    s16 mMaxDelay; // 3A
    s32 mBoneName; // 3C
    u8 mIsHold; // 40
    u8 mIsFollow; // 41
    u8 mIsRandom; // 42
    u8 unk43[0x1];
};

// 0x14 bytes, as far as is known
class xlink::ResAssetSetELink
{
public:
    s32 mNameOffset; // 0
    const char* mName; // 4
    u8 unk8[0x4];
    u8 mHasLoop; // C
    u8 unkD[0x3];
    s16 mFirstAsset; // 10
    s16 mLastAsset; // 12
};

// 0x28 bytes, as far as is known
struct S_001110BC_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    u8 unk14[0x10];
    s32 unk24; // 24
};

// 0x124 bytes, as far as is known
struct S_0011130C
{
    u8 unk0; // 0
    u8 unk1[0x3f];
    S_0011130C* unk40; // 40
    S_0011130C* unk44; // 44
    S_0011130C_48* unk48; // 48
    u8 unk4C[0x34];
    const char* unk80; // 80
    u8 unk84[0x7b];
    u8 unkFF; // FF
    u8 unk100[0x4];
    S_0011130C* unk104; // 104
    s32 unk108; // 108
    s32 unk10C; // 10C
    s32 unk110; // 110
    xlink::SystemELink* unk114; // 114
    s32 unk118; // 118
    xlink::UserResourceNodeELink* unk11C; // 11C
    const char* unk120; // 120
};

// 0x41 bytes, as far as is known
struct S_001118B8_4
{
    u8 unk0[0x40];
    u8 unk40; // 40
};

// 0x1a bytes, as far as is known
struct S_001118B8_8
{
    u8 unk0[0x18];
    u16 unk18; // 18
};

// 0x830 bytes, as far as is known
struct S_001119F4__BC
{
    u8 unk0[0x80c];
    s32 unk80C; // 80C
    u8 unk810[0x1c];
    s32 unk82C; // 82C
};

// 0x50 bytes, as far as is known
struct S_001119F4__C8
{
    f32 unk0; // 0
    u8 unk4[0x4a];
    u8 unk4E; // 4E
    u8 unk4F; // 4F
};

// 0x4 bytes, as far as is known
struct S_001119F4__D0
{
    s32 unk0; // 0
};

// 0x14 bytes, as far as is known
struct S_00110DB8_84
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00110DB8_FC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001119F4__B8C8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0011130C_48
{
    S_0011130C_48_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_001110BC_24_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x1c bytes, as far as is known
struct S_00111008_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x8 bytes, as far as is known
struct S_001119F4__A8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x65 bytes, as far as is known
struct S_001119F4__180
{
    u8 unk0[0x64];
    u8 unk64; // 64
};

// 0x4 bytes, as far as is known
struct S_001119F4__174
{
    S_001119F4__174_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001119F4__170
{
    S_001119F4__170_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_001119F4__170_0
{
    u8 unk0[0x14];
    S_001119F4__170_0_14* unk14; // 14
};

// 0x4 bytes, as far as is known
struct S_00110EE8_24
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00110EE8_1C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00111188_1C
{
    u8 unk0[0x4];
};

// 0x38 bytes, as far as is known
struct S_001114C0_4
{
    u8 unk0[0x30];
    f32 unk30; // 30
    f32 unk34; // 34
};

// 0x34 bytes, as far as is known
struct S_001114C0_8
{
    u8 unk0[0x2c];
    f32 unk2C; // 2C
    f32 unk30; // 30
};

// 0x28 bytes, as far as is known
struct S_00111610_4
{
    u8 unk0[0x20];
    f32 unk20; // 20
    f32 unk24; // 24
};

// 0x24 bytes, as far as is known
struct S_00111610_8
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
    f32 unk20; // 20
};

// 0x3c bytes, as far as is known
struct S_001118F8_4
{
    u8 unk0[0x38];
    s16 unk38; // 38
    s16 unk3A; // 3A
};

// 0x38 bytes, as far as is known
struct S_001118F8_8
{
    u8 unk0[0x34];
    s16 unk34; // 34
    s16 unk36; // 36
};

// 0x4 bytes, as far as is known
struct S_00111C58_3C4
{
    s32* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_001119F4__C4
{
    xlink::EventELink* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_001119F4__CC
{
    xlink::EventELink* unk0; // 0
    s32 unk4; // 4
};

// 0x30 bytes, as far as is known
struct S_0011130C_48_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x1c];
    s32 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_001110BC_24
{
    S_001110BC_24_0* unk0; // 0
};

// 0xb0 bytes, as far as is known
struct S_001119F4__174_0
{
    u8 unk0[0x74];
    s32 unk74; // 74
    sead::Vector3f* unk78; // 78
    sead::Vector3f* unk7C; // 7C
    sead::Matrix34f unk80; // 80
};

// 0x48 bytes, as far as is known
struct S_001119F4__170_0_14
{
    u8 unk0[0x18];
    sead::Matrix34f unk18; // 18
};

// 0xc bytes, as far as is known
class nw::snd::internal::driver::SoundThreadPlayerCallback
{
public:
    virtual void onBeginFrame(); // 00415228

    nw::ut::internal::LinkListNode mPlayerCallbackLink; // 4
};

s32 _get_lc_numeric(s32 unused, const char* locale); // 00110CFC
void* memcpy(void* dst, void* src, u32 size); // 00110D44
s32 _get_lc_ctype(s32 unused, const char* locale); // 00111074
namespace nn { namespace math { void MTX34Copy(sead::Matrix34f* out, sead::Matrix34f* in); } } // 001119F4
S_007A912C* __rt_locale(); // 00111A14

extern sead::Random sLocatorRandom;
