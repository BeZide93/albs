#pragma once

#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

struct S_0010DEF0;
struct S_0010DEF0_48;
struct S_0049AFE4;
namespace sead { class Heap; }
namespace sead { class ThreadMgr; }

// 0x4 bytes, as far as is known
struct S_0010DEF0_48
{
    u8 unk0[0x4];
};

// 0x74 bytes, as far as is known
struct S_0049AFE4
{
    u8 unk0[0x48];
    s32 unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x4];
    sead::CriticalSection unk54; // 54
    u8 unk68[0x8];
    s32 unk70; // 70
};

// 0x74 bytes, as far as is known
struct S_0010DEF0
{
    u8 unk0[0x40];
    sead::ListNode unk40; // 40
    S_0010DEF0_48* unk48; // 48
    s32 unk4C; // 4C
    u8 unk50[0x4];
    sead::CriticalSection unk54; // 54
    u8 unk68[0x8];
    s32 unk70; // 70
};

void createThreadMgr(sead::Heap* heap); // 0010DB24
void appendDisposer(sead::Heap* heap, sead::IDisposer* disposer); // 0010DEF0
void removeDisposer(sead::Heap* heap, sead::IDisposer* disposer); // 0049AFE4

extern sead::ThreadMgr* sThreadMgr;
extern sead::IDisposer* sThreadMgrDisposer;
