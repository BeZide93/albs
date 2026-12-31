#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00691568;

// 0x8 bytes, as far as is known
struct S_00691568
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

s32 rfindText(const sead::SafeString& text, const sead::SafeString& part); // 00691568
