#pragma once

#include "Resource/ResourceMgr.hpp"
#include "Resource/SZSDecompressor.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0011130C;
struct S_0048BB48;
struct S_0048BB48_;
struct S_0048BB48_60;
struct S_0048BB48__;
namespace sead { class Heap; }

// 0x20 bytes, as far as is known
struct S_0048BB48_60
{
    u8 unk0; // 0
    u8 unk1[0x1e];
    u8 unk1F; // 1F
};

// 0xe8 bytes, as far as is known
struct S_0048BB48
{
    s32 unk0; // 0
    s32 unk4; // 4
    sead::Heap* unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    sead::IDisposer* unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    u8 unk34; // 34
    u8 unk35; // 35
    u8 unk36; // 36
    u8 unk37; // 37
    u8 unk38; // 38
    u8 unk39[0x3];
    sead::IDisposer unk3C; // 3C
    s32 unk4C; // 4C
    s32 unk50; // 50
    sead::IDisposer* unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    S_0048BB48_60* unk60; // 60
    s32 unk64; // 64
    S_0048BB48_60 unk68; // 68
    sead::SZSDecompressor unk88; // 88
    u8 unkDC[0x4];
    sead::SafeString unkE0; // E0
};

// 0x8 bytes, as far as is known
struct S_0048BB48_
{
    u8 unk0[0x4];
    S_0011130C* unk4; // 4
};

// 0x28 bytes, as far as is known
struct S_0048BB48__
{
    u8 unk0[0x20];
    sead::SafeString unk20; // 20
};
