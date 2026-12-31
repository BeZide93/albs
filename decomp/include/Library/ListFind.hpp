#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_005807BC;
struct S_005807BC_;

// 0x38 bytes, as far as is known
struct S_005807BC
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x4];
    u8 unk28; // 28
    u8 unk29[0xf];
};

// 0x8 bytes, as far as is known
struct S_005807BC_
{
    u8 unk0[0x4];
    sead::ListNode* unk4; // 4
};

sead::ListNode* findInList(sead::ListNode* list, void* item, s32 offset, void* compare); // 005807BC
