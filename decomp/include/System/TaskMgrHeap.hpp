#pragma once

#include "Library/TreeNodeDetachAll.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

struct S_0049CEC8__5C;
struct S_0049CEC8__6C;
struct S_0049CEC8__70;
struct S_0049CEC8__70_1C;
struct S_0049CEC8__70_1C_8;
struct S_0049CEC8__70_1C_8_1C;
struct S_0049CEC8__70_1C_8_20;
class TaskCourse;

// 0x3c bytes, as far as is known
struct S_0049CEC8__70_1C_8
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_0049CEC8__70_1C_8_1C* unk1C; // 1C
    S_0049CEC8__70_1C_8_20* unk20; // 20
    u8 unk24[0x14];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0x24 bytes, as far as is known
struct S_0049CEC8__5C
{
    u8 unk0[0x10];
    sead::TreeNode unk10; // 10
};

// 0x3c bytes, as far as is known
struct S_0049CEC8__70
{
    u8 unk0[0x10];
    sead::ListNode unk10; // 10
    u8 unk18[0x4];
    S_0049CEC8__70_1C* unk1C; // 1C
    u8 unk20[0x18];
    u8 unk38; // 38
    u8 unk39[0x3];
};

// 0xc bytes, as far as is known
struct S_0049CEC8__70_1C
{
    u8 unk0[0x4];
    S_0049CEC8__70_1C* unk4; // 4
    S_0049CEC8__70_1C_8* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0049CEC8__70_1C_8_20
{
    s32* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0049CEC8__70_1C_8_1C
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_0049CEC8__6C
{
    TaskCourse* unk0; // 0
};
