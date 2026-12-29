#pragma once

#include "Gfx/MosaicCapture.hpp"
#include "Scene/MosaicFader.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class MosaicOutWhiteFader;
struct S_003C4950;
struct S_003C49EC;
struct S_003C49EC_1EC;
namespace sead { class TaskConstructArg; }

// 0x4 bytes, as far as is known
struct S_003C4950
{
    s32 unk0; // 0
};

// 0x1f0 bytes, as far as is known
struct S_003C49EC
{
    s32 unk0; // 0
    u8 unk4[0x1e8];
    S_003C49EC_1EC* unk1EC; // 1EC
};

// 0x98 bytes, as far as is known
struct S_003C49EC_1EC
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

// Fades out to white as a mosaic of the world, and in from plain white.
// 0x1f0 bytes, as far as is known
class MosaicOutWhiteFader : public MosaicFader
{
public:
    SEAD_RTTI_OVERRIDE(MosaicOutWhiteFader, MosaicFader);
    MosaicOutWhiteFader(sead::TaskConstructArg* arg); // 003C49EC
    ~MosaicOutWhiteFader(); // 003C4AA0
    virtual void onFadeChange(s32* change); // 003C4950 v5C

};
