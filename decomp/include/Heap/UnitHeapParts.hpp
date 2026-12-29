#pragma once

#include "Types.hpp"

struct S_004A0188;
struct S_004A034C_78;
namespace sead { class CriticalSection; }

// 0x4 bytes, as far as is known
struct S_004A0188
{
    S_004A0188* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004A034C_78
{
    s32 unk0; // 0
};

extern sead::CriticalSection sHeapTreeLock;
