#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_00689C48;
struct S_00689C48_;

// 0x4 bytes, as far as is known
struct S_00689C48
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00689C48_
{
    s32 unk0; // 0
};

s32 comparePointers(u32* a, u32* b); // 00689C48
void constructListImpl(sead::ListImpl* list); // 00689C64
void constructListImpl_00689C78(sead::ListImpl* list); // 00689C78
