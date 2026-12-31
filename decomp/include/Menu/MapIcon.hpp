#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MapIcon;
struct S_00451C5C_1C_0;
struct S_00451C5C_1C_0_10;

// A mark on the map of a course, from the course's file (byaml): ICN with POS, SCR, ARG and MSG.
// 0x38 bytes, as far as is known
class MapIcon
{
public:
    MapIcon(); // 001BAA38
    bool isFlagOn(s32 index); // 00529E54
    s32 getMessageFile(sead::BufferedSafeString* out); // 00529C1C
    s32 getMessageLabel(sead::BufferedSafeString* out); // 00529D00

    sead::Vector3f mPosition; // 0
    sead::Vector2f mScreenPosition; // C
    u32 mKindFlags; // 14
    u16 unk18; // 18
    s16 mFloor; // 1A
    s32 mIndex; // 1C
    sead::BufferedSafeString* mMessage; // 20
    bool mIsDarkWorld; // 24
    u8 unk25[0x3];
    s32 unk28; // 28
    u16 unk2C; // 2C
    u8 unk2E; // 2E
    u8 unk2F[0x1];
    u8 mFlagKinds[2]; // 30
    u16 mFlagNums[2]; // 32
    u8 unk36[0x2];
};

// 0x14 bytes, as far as is known
struct S_00451C5C_1C_0
{
    u8 unk0[0x10];
    S_00451C5C_1C_0_10* unk10; // 10
};

// 0x48 bytes, as far as is known
struct S_00451C5C_1C_0_10
{
    u8 unk0[0x1c];
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u8 unk28[0x1c];
    u8 unk44; // 44
    u8 unk45[0x3];
};
