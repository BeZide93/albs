#pragma once

#include "Types.hpp"

struct S_0010983C_4;
namespace sead { class Arena; }
namespace sead { class Heap; }
namespace sead { class HeapMgr; }

// Nintendo's sead::HeapMgr: all root heaps, and the current heap of each thread.
// 0x8 bytes, as far as is known
class sead::HeapMgr
{
public:
    sead::Heap* findContainHeap(void* address); // 0010E2A4
    sead::Heap* setCurrentHeap(sead::Heap* heap); // 0010983C
    static void initialize(sead::Arena* arena); // 0010D8FC
    static void initialize(u32 size); // 0010D978

    u8 unk0[0x4];
    S_0010983C_4* mAllocFailedCallback; // 4
};

// 0x4 bytes, as far as is known
struct S_0010983C_4
{
    s32* unk0; // 0
};
