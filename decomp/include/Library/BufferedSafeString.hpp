#pragma once

#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_00689800;

// 0x20 bytes, as far as is known
struct S_00689800
{
    s32 unk0; // 0
    const char* unk4; // 4
    u8 unk8[0x18];
};

s32 copyText(sead::BufferedSafeString* out, const sead::SafeString& text, s32 length); // 00689800
s32 copyText_00689894(sead::BufferedSafeString* out, const sead::SafeString& text, s32 length); // 00689894
