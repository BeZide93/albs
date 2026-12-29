#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_006916F0;
struct S_0069190C;
struct S_0069190C_0;
struct S_006919D8;

// 0x8 bytes, as far as is known
struct S_006916F0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_0069190C
{
    S_0069190C_0* unk0; // 0
    s32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_0069190C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_006919D8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

bool containsText(const sead::SafeString& text, const sead::SafeString& part); // 006916F0
bool isEqual(const sead::SafeString& a, const sead::SafeString& b); // 00691884
s32 compareText(const sead::SafeString& a, const sead::SafeString& b, s32 length); // 0069190C
s32 findText(const sead::SafeString& text, const sead::SafeString& part); // 006919D8
