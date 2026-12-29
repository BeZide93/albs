#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0025F9FC_0;
struct S_0025F9FC_54;
struct S_0025F9FC_60;
struct S_0025F9FC_68;
struct S_0025F9FC_74;
struct S_0025F9FC_74_14;

// 0x18 bytes, as far as is known
struct S_0025F9FC_74
{
    u8 unk0[0x14];
    S_0025F9FC_74_14* unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_0025F9FC_74_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    f32 unk14; // 14
    u8 unk18[0xe];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// 0x50 bytes, as far as is known
struct S_0025F9FC_54
{
    u8 unk0[0x48];
    sead::SafeString unk48; // 48
};

// 0x64 bytes, as far as is known
struct S_0025F9FC_0
{
    u8 unk0[0x60];
    s32 unk60; // 60
};

// 0x8 bytes, as far as is known
struct S_0025F9FC_68
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0025F9FC_60
{
    s32 unk0; // 0
    s32 unk4; // 4
};

extern f32 sTitleCameraFovy;
extern sead::Vector3f sTitleLightPosition;
extern sead::Vector3f sTitleCameraAt;
extern sead::Vector3f sTitleCameraPosition;
