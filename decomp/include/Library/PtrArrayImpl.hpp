#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_0048C320_8;

// 0x8 bytes, as far as is known
struct S_0048C320_8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

void freePtrArray(sead::PtrArrayImpl* array); // 0048C22C
void sortPtrArray(sead::PtrArrayImpl* array, void* compare); // 0048C258
