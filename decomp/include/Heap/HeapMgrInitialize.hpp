#pragma once

#include "Types.hpp"

namespace sead { class Arena; }
namespace sead { class Heap; }
namespace sead { class HeapMgr; }
namespace sead { class TickTime; }

// 0xc bytes, as far as is known
class sead::Arena
{
public:
    Arena(); // 0049BA90
    ~Arena(); // 0049BAA4
    void initialize(u32 size); // 0010E0B8

    void* mStart; // 0
    u32 mSize; // 4
    bool mIsInitialized; // 8
    u8 unk9[0x3];
};

// 0x8 bytes, as far as is known
class sead::TickTime
{
public:
    TickTime(); // 0010DA24

    s64 mTick; // 0
};

extern sead::HeapMgr sHeapMgrInstance;
extern sead::Arena sDefaultArena;
extern s32 sRootHeapMax;
extern sead::Heap** sHeapMgrRootHeaps;
