#pragma once

#include "Types.hpp"

struct S_0012F08C_0;
class TextSpan;

// 0xc bytes, as far as is known
struct S_0012F08C_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
class TextSpan
{
public:
    const char* mText; // 0
    s32 unk4; // 4
    s32 mSize; // 8
    s32 unkC; // C
};
