#pragma once

#include "Types.hpp"

struct S_0058FB00;
namespace sead { class BitFlag32; }

// 0xc bytes, as far as is known
struct S_0058FB00
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

void* allocateAligned(s32 size, s32 alignment); // 0058FAAC
void clearFileFlags(sead::BitFlag32* flags); // 0058FB00
