#pragma once

#include "Raw.hpp"
#include "System/Random.hpp"
#include "Types.hpp"

class CollisionBody;
class EffectNameTable;
struct S_00581850_8;
struct S_00581850_8_0;
struct S_005819C8_4;
struct S_005819C8_8;
struct S_00581AD8;
struct S_00581AD8_76A0;
namespace sead { class Heap; }
namespace xlink { class LocatorSLink; }
namespace xlink { class ResAssetSLink; }
namespace xlink { class ResTriggerSLink; }
namespace xlink { class ResUserHeaderSLink; }

// What a sound was started from: a name's sound, a trigger or both.
// 0x14 bytes, as far as is known
class xlink::LocatorSLink
{
public:
    LocatorSLink(); // 004A7600
    void updateKind(); // 00110AEC
    f32 calcPitch(sead::Random* random); // 00111610
    f32 calcVolume(sead::Random* random); // 00111764
    s32 calcDelay(sead::Random* random); // 001118F8
    bool isHold(); // 001118B8
    f32 calcLowPassFilter(sead::Random* random); // 001114C0
    bool isFollow(); // 005819C8

    s32 unk0; // 0
    xlink::ResAssetSLink* mAsset; // 4
    xlink::ResTriggerSLink* mTrigger; // 8
    s32 mSoundId; // C
    u8 mKind; // 10
    u8 unk11[0x3];
};

// 0x20 bytes, as far as is known
class xlink::ResUserHeaderSLink
{
public:
    u8 unk0[0x8];
    s32 mNameOffset; // 8
    s32 mSetNum; // C
    s32 mActionNum; // 10
    s32 mAssetNum; // 14
    s32 mTriggerNum; // 18
    const char* mNames; // 1C
};

// 0x4 bytes, as far as is known
struct S_00581850_8
{
    S_00581850_8_0* unk0; // 0
};

// 0x42 bytes, as far as is known
struct S_005819C8_4
{
    u8 unk0[0x41];
    u8 unk41; // 41
};

// 0x1a bytes, as far as is known
struct S_005819C8_8
{
    u8 unk0[0x18];
    u16 unk18; // 18
};

// 0x76a4 bytes, as far as is known
struct S_00581AD8
{
    u8 unk0[0x5b50];
    s32 unk5B50; // 5B50
    u8 unk5B54[0x1b48];
    s32 unk769C; // 769C
    S_00581AD8_76A0* unk76A0; // 76A0
};

// Numbers for names: groups, materials and so on, as the effect list writes them.
// 0xc bytes, as far as is known
class EffectNameTable
{
public:
    EffectNameTable(s32 max, sead::Heap* heap); // 004A261C
    void add(const char* name, s32 value); // 004A25E4
    void addForSound(const char* name, s32 value); // 004A6C60
    EffectNameTable* initialize(s32 max, sead::Heap* heap); // 004A6C98
    s32 find(const char* name); // 00581048
    s32 findForSound(const char* name); // 005817F0

    s32 mMax; // 0
    s32 mNum; // 4
    void* mEntries; // 8
};

// 0x14 bytes, as far as is known
struct S_00581850_8_0
{
    u8 unk0; // 0
    u8 unk1; // 1
    u8 unk2; // 2
    u8 unk3; // 3
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_00581AD8_76A0
{
    s32 unk0; // 0
};

CollisionBody* getCheckedBody(); // 00581A08
