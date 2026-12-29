#pragma once

#include "Heap/Heap.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

struct S_0049C724_C;
struct S_C_006F7584_80;
struct S_C_006F7584_90;
namespace sead { class ExpHeap; }
namespace sead { class MemBlock; }

// 0x4 bytes, as far as is known
struct S_C_006F7584_80
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006F7584_90
{
    u8 unk0[0x4];
};

// 0x10 bytes, as far as is known
struct S_0049C724_C
{
    u8 unk0[0x10];
};

// In front of each piece of an ExpHeap's memory; mOffset is the gap that the alignment left between it and the memory.
// 0x10 bytes, as far as is known
class sead::MemBlock
{
public:
    sead::ListNode mListNode; // 0
    u32 mSize; // 8
    u32 mOffset; // C
};

// 0x98 bytes, as far as is known
class sead::ExpHeap : public sead::Heap
{
public:
    ExpHeap(const sead::SafeString& name, sead::Heap* parent, void* start, u32 size, s8 direction, bool isLockEnabled); // 0010CD0C
    ~ExpHeap(); // 0049CE64
    virtual void destroy(); // 0049CAF8 v10
    virtual u32 adjust(); // 0049C924 v14
    virtual void* tryAlloc(u32 size, s32 alignment); // 0049CBE4 v18
    virtual void free(void* memory); // 0049C840 v1C
    virtual void* resizeFront(void* memory, u32 size); // 0049C334 v20
    virtual void* resizeBack(void* memory, u32 size); // 0049C208 v24
    virtual void freeAll(); // 0049CB68 v28
    virtual void* getStartAddress(); // 00580354 v2C
    virtual u32 getSize(); // 00580734 v34
    virtual u32 getFreeSize(); // 00580270 v38
    virtual u32 getMaxAllocatableSize(s32 alignment); // 0058035C v3C
    virtual bool isInclude(void* address); // 0058073C v40
    virtual bool isFreeable(); // 005801FC v44
    virtual s32 vf5C() { return 0; } // never called: not in the game, v5C
    virtual s32 vf60() { return 0; } // never called: not in the game, v60
    void createMaxSizeFreeMemBlock(); // 0010CBE8
    void pushToFreeList(sead::MemBlock* block); // 0010F0A8
    void joinFreeMemBlocks(); // 0010F130
    sead::MemBlock* allocFromHead(u32 size, s32 alignment); // 0049C4BC
    sead::MemBlock* allocFromTail(u32 size); // 0049C5BC
    sead::MemBlock* allocFromTail(u32 size, s32 alignment); // 0049C724
    void walkUseList(); // 00580204
    void walkFreeList(); // 005802E8
    sead::MemBlock* findFreeMemBlockFromHead(u32 size, s32 findMode); // 005804EC
    sead::MemBlock* findFreeMemBlockFromHead(u32 size, s32 alignment, s32 findMode); // 00580588
    sead::MemBlock* findFreeMemBlockFromTail(u32 size, s32 alignment, s32 findMode); // 00580654
    static s32 compareMemBlockAddress(sead::MemBlock* a, sead::MemBlock* b); // 0049C82C
    static sead::ExpHeap* tryCreate(void* address, u32 size, const sead::SafeString& name, bool isLockEnabled); // 0010CC7C
    static sead::ExpHeap* tryCreate(u32 size, const sead::SafeString& name, sead::Heap* parent, s8 direction, bool isLockEnabled); // 0010B954
    virtual void* getEndAddress() { return NULL; } // never called: not in the game, v30
    virtual bool isResizable() { return false; } // never called: not in the game, v48
    virtual bool isAdjustable() { return false; } // never called: not in the game, v4C

    u8 mFindMode; // 74
    u8 unk75[0x3];
    sead::ListImpl mFreeList; // 78
    s32 mFreeListOffset; // 84
    sead::ListImpl mUseList; // 88
    s32 mUseListOffset; // 94
};
