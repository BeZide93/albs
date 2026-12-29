#pragma once

#include "Types.hpp"

struct S_001020C4;
struct S_00110740;
namespace nn { namespace fnd { class UnitHeap; } }

// 0x4 bytes, as far as is known
struct S_00110740
{
    S_001020C4* unk0; // 0
};

s32 __aeabi_idivmod(s32 dividend, s32 divisor); // 001104E4
u64 __aeabi_uidivmod(u32 dividend, u32 divisor); // 00110710
namespace nn { namespace fs { s32 getPriority(s32* session, s32* priority); } } // 00110740
nn::fnd::UnitHeap* destroyHeapBase(nn::fnd::UnitHeap* heap); // 00110778
void _memset_w(void* to, u32 size, s32 value); // 00110494
