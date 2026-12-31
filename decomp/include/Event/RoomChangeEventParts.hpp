#pragma once

#include "Types.hpp"

class ActorParam;
class MapRoom;
struct S_0012F914_54;
struct S_0012F914_54_8;
struct S_0012F914_54_8_54;
struct S_0016E8A8_2F8;
struct S_0016E8A8_300;
struct S_0016E8A8_30C;
struct S_0016E8A8_30C_0_2F8;
struct S_0016E8A8_30C_0_300;
struct S_00276664_10;
struct S_00276664_18;
struct S_004CE008_54;
struct S_004CE008_64;
struct S_004CE008_70;
struct S_005478B0_0;

// 0x168 bytes, as far as is known
struct S_0012F914_54_8
{
    u8 unk0[0x54];
    S_0012F914_54_8_54* unk54; // 54
    u8 unk58[0x10c];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_0016E8A8_30C
{
    MapRoom* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00276664_18
{
    ActorParam* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00276664_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_004CE008_64
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004CE008_70
{
    s32 unk0; // 0
};

// 0x22 bytes, as far as is known
struct S_005478B0_0
{
    u8 unk0[0x21];
    u8 unk21; // 21
};

// 0x8 bytes, as far as is known
struct S_004CE008_54
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0012F914_54
{
    u8 unk0[0x4];
    S_0012F914_54* unk4; // 4
    S_0012F914_54_8* unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_0012F914_54_8_54
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0016E8A8_300
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0016E8A8_2F8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0016E8A8_30C_0_300
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0016E8A8_30C_0_2F8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

extern u16* sRoomChangeReleaseFrames;
