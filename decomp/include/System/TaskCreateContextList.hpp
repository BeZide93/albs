#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

struct S_C_006F7610_24;
struct S_C_006F7610_24_0;
struct S_C_006F7610_28;
struct S_C_006F7610_5C;
namespace sead { class TaskCreateContext; }
namespace sead { class TaskCreateContextList; }

// 0x10 bytes, as far as is known
struct S_C_006F7610_5C
{
    u8 unk0[0x4];
    S_C_006F7610_5C* unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_C_006F7610_24
{
    S_C_006F7610_24_0* unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_C_006F7610_24_0
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x61 bytes, as far as is known
struct S_C_006F7610_28
{
    u8 unk0[0x60];
    u8 unk60; // 60
};

// 0x18 bytes, as far as is known
class sead::TaskCreateContextList
{
public:
    sead::ListImpl mList; // 0
    sead::TaskCreateContext* mFreeHead; // C
    void* mWork; // 10
    s32 mMaxNum; // 14
};
