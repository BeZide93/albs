#pragma once

#include "Collision/HitKind.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_001E5374;
struct S_001E5374_320;
struct S_001E5374_480;
struct S_001E5374_480_0;
struct S_001E5374_618;
struct S_001E5374_618_0;
struct S_001E5374_618_0_0;
class SwordCutCheck;

// Decides whether the player's sword cuts a plant: at once with a swing, or after the braced sword has been pushed into it for ten frames.
// 0x4 bytes, as far as is known
class SwordCutCheck
{
public:
    bool isCut(HitKind kind, s32 swordKind, sead::Vector3f* position, bool canPush); // 001E4D1C
    void update(sead::Vector3f* position); // 001E510C

    u16 mPushFrames; // 0
    bool mIsHit; // 2
    u8 unk3[0x1];
};

// 0x4 bytes, as far as is known
struct S_001E5374_618
{
    S_001E5374_618_0* unk0; // 0
};

// 0x58 bytes, as far as is known
struct S_001E5374_618_0_0
{
    u8 unk0[0x48];
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
};

// 0x4 bytes, as far as is known
struct S_001E5374_480
{
    S_001E5374_480_0* unk0; // 0
};

// 0x34 bytes, as far as is known
struct S_001E5374_480_0
{
    u8 unk0[0x32];
    u16 unk32; // 32
};

// 0x4 bytes, as far as is known
struct S_001E5374_618_0
{
    S_001E5374_618_0_0* unk0; // 0
};

// 0x61c bytes, as far as is known
struct S_001E5374
{
    u8 unk0[0x36];
    u16 unk36; // 36
    u8 unk38[0x29f];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x48];
    S_001E5374_320* unk320; // 320
    u8 unk324[0x154];
    s32 unk478; // 478
    u8 unk47C[0x4];
    S_001E5374_480* unk480; // 480
    u8 unk484[0x18c];
    s32 unk610; // 610
    u8 unk614[0x4];
    S_001E5374_618* unk618; // 618
};

// 0x58 bytes, as far as is known
struct S_001E5374_320
{
    u8 unk0[0x48];
    s32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    s32 unk54; // 54
};

extern u8 data_006D3ECC[];
extern u8 data_006DBB6C[];
