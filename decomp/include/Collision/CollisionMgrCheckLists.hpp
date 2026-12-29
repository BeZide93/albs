#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

class CollisionLists;
struct S_004A99FC_4;
struct S_004A99FC_4_8;
struct S_004A99FC_4_8_0;

// 0x14 bytes, as far as is known
struct S_004A99FC_4_8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
struct S_004A99FC_4
{
    u8 unk0[0x4];
    S_004A99FC_4* unk4; // 4
    S_004A99FC_4_8* unk8; // 8
};

// 0x64 bytes, as far as is known
struct S_004A99FC_4_8
{
    S_004A99FC_4_8_0* unk0; // 0
    u8 unk4[0x10];
    s32 unk14; // 14
    u8 unk18[0x49];
    u8 unk61; // 61
    u8 unk62[0x2];
};

// The colliders and bodies of one room, or those that belong to none, each layer in a list of its own.
// 0x10c bytes, as far as is known
class CollisionLists
{
public:
    sead::ListImpl mColliders[15]; // 0
    sead::ListImpl mBodies[6]; // B4
    s32 mRoom; // FC
    u8 unk100[0x4];
    sead::ListNode mListNode; // 104
};
