#pragma once

#include "Types.hpp"

struct S_0010EF18_0;
namespace sead { class Heap; }

// 0x44 bytes, as far as is known
struct S_0010EF18_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

sead::Heap* findContainHeap(sead::Heap* heap, void* address); // 0010EF18
