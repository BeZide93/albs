#pragma once

#include "Gfx/MosaicCapture.hpp"
#include "Scene/StageMosaicFader.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

struct S_00429D40;
struct S_00429DF4;
struct S_00429DF4_1EC;
class StageMosaicOutWhiteFader;
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_00429D40
{
    s32 unk0; // 0
};

// 0x1f0 bytes, as far as is known
struct S_00429DF4
{
    s32 unk0; // 0
    u8 unk4[0x1e8];
    S_00429DF4_1EC* unk1EC; // 1EC
};

// 0x98 bytes, as far as is known
struct S_00429DF4_1EC
{
    s32 unk0; // 0
    u8 unk4[0x88];
    s32 unk8C; // 8C
    u8 unk90[0x2];
    u8 unk92; // 92
    u8 unk93; // 93
    u8 unk94; // 94
    u8 unk95[0x3];
};

// Fades out to white as a mosaic of the world, whose pictures are in the stage manager's heap.
// 0x1f0 bytes, as far as is known
class StageMosaicOutWhiteFader : public StageMosaicFader
{
public:
    SEAD_RTTI_OVERRIDE(StageMosaicOutWhiteFader, StageMosaicFader);
    StageMosaicOutWhiteFader(sead::TaskConstructArg* arg); // 00429DF4
    ~StageMosaicOutWhiteFader(); // 00429EA8
    virtual void onFadeChange(s32* change); // 00429D40 v5C

};
