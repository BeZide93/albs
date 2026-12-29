#include "Heap/ExpHeap.hpp"

#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/HeapParts.hpp"
#include "Heap/UnitHeapParts.hpp"
#include "Library/ListSort.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u8 data_006F75F0[];

void sead::ExpHeap::createMaxSizeFreeMemBlock()
{
    void* start;
    sead::CriticalSection* criticalSection = NULL;
    s32 v = mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    if ((u8)mDirection == 1) {
        start = (u8*)this + 0x98;
        if ((s32)((u8*)this + 0x98) == 0) goto L16;
    } else {
        start = mStart;
        if (!start) goto L16;
    }
    field<s32>(start, 0x0) = 0;
    field<s32>(start, 0x4) = 0;
    field<s32>(start, 0x8) = 0;
    field<s32>(start, 0xC) = 0;
L16:;
    field<s32>(start, 0x8) = (s32)mSize - 0xA8;
    pushToFreeList((sead::MemBlock*)start);
    if (!criticalSection) return;
    criticalSection->unlock();
}

sead::ExpHeap* sead::ExpHeap::tryCreate(void* address, u32 size, const sead::SafeString& name, bool isLockEnabled)
{
    void* p = address;
    sHeapTreeLock.lock();
    s32 v3 = (s32)size + 3 & ~3;
    if ((u32)v3 <= 0xA8) {
        sHeapTreeLock.unlock();
        return NULL;
    }
    void* p2 = p;
    if (p2) {
        new (p2) sead::ExpHeap(name, NULL, p2, v3, 1, isLockEnabled);
        p = p2;
    }
    ((sead::ExpHeap*)p)->createMaxSizeFreeMemBlock();
    sHeapTreeLock.unlock();
    return (sead::ExpHeap*)p;
}

sead::ExpHeap::ExpHeap(const sead::SafeString& name, sead::Heap* parent, void* start, u32 size, s8 direction, bool isLockEnabled)
    : sead::Heap(name, parent, start, size, direction, isLockEnabled)
{
    sead::CriticalSection* criticalSection = NULL;
    unk18 = (s32)data_006F75F0;
    mFindMode = (s32)criticalSection;
    mFreeList.mStartEnd.mNext = &mFreeList.mStartEnd;
    mFreeList.mCount = (s32)criticalSection;
    mFreeListOffset = -1;
    mFreeList.mStartEnd.mPrev = &mFreeList.mStartEnd;
    mUseList.mStartEnd.mNext = &mUseList.mStartEnd;
    mUseList.mCount = (s32)criticalSection;
    mUseList.mStartEnd.mPrev = &mUseList.mStartEnd;
    mUseListOffset = -1;
    s32 isLockNeeded = mFlags & 1;
    if (isLockNeeded != 0) isLockNeeded = 1;
    if (isLockNeeded != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    mFreeListOffset = 0;
    mUseListOffset = 0;
    if (criticalSection) criticalSection->unlock();
}

void sead::ExpHeap::pushToFreeList(sead::MemBlock* block)
{
    s32 freeListOffset2;
    s32 v;
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    s32 freeListOffset = mFreeListOffset;
    for (;;) {
        v = (s32)((u8*)next + -freeListOffset);
        if (v == (s32)((u8*)this + -mFreeListOffset + 0x78)) break;
        if ((u32)v <= (u32)(s32)block) {
            next = (sead::ListNode*)field<s32>(v, freeListOffset + 0x4);
            continue;
        }
        freeListOffset2 = mFreeListOffset;
        ((sead::ListNode*)(v + freeListOffset2))->insertFront((sead::ListNode*)((u8*)block + freeListOffset2));
        mFreeList.mCount++;
    L1F:;
        joinFreeMemBlocks();
        return;
    }
    mFreeList.mStartEnd.insertFront((sead::ListNode*)((u8*)block + mFreeListOffset));
    mFreeList.mCount++;
    goto L1F;
}

void sead::ExpHeap::joinFreeMemBlocks()
{
    s32 freeListOffset = mFreeListOffset;
    s32 v = (s32)((u8*)mFreeList.mStartEnd.mNext + -freeListOffset);
    while (v != (s32)((u8*)this + -mFreeListOffset + 0x78)) {
        s32 v2 = field<s32>(v, freeListOffset + 0x4) - freeListOffset;
        s32 v3 = field<s32>(v, 0x8) + (field<s32>(v, 0xC) + v) + 16;
        if (v2 == (s32)((u8*)this + -mFreeListOffset + 0x78)) break;
        if (v3 != v2) {
            v = v2;
        } else {
            field<s32>(v, 0x8) = field<s32>(v, 0x8) + field<s32>(v2, 0xC) + field<s32>(v2, 0x8) + 16;
            ((sead::ListNode*)(mFreeListOffset + v2))->erase();
            mFreeList.mCount--;
        }
    }
}

void sead::ListNode::insertFront(sead::ListNode* node)
{
    sead::ListNode* prev = mPrev;
    mPrev = node;
    node->mNext = this;
    node->mPrev = prev;
    if (prev) prev->mNext = node;
}

void sead::ListNode::erase()
{
    sead::ListNode* prev = mPrev;
    if (prev) prev->mNext = mNext;
    sead::ListNode* next = mNext;
    if (next) next->mPrev = mPrev;
    mNext = NULL;
    mPrev = NULL;
}

// Shortens a used block at its end; what is cut off becomes a free block.
void* sead::ExpHeap::resizeBack(void* memory, u32 size)
{
    s32 block;
    s32 result;
    bool isDone = isInclude(memory);
    s32 isIncluded = isDone;
    if (isIncluded != 0) {
        s32 isLockNeeded = mFlags & 1;
        if (isLockNeeded != 0) isLockNeeded = 1;
        sead::CriticalSection* criticalSection = NULL;
        if (isLockNeeded != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        sead::ListNode* next = mUseList.mStartEnd.mNext;
        s32 useListOffset = mUseListOffset;
        for (;;) {
            block = (s32)((u8*)next + -useListOffset);
            if (block == (s32)((u8*)this + -mUseListOffset + 0x88)) {
                if (criticalSection) criticalSection->unlock();
                isDone = false;
                return (void*)isDone;
            }
            if ((u32)(field<s32>(block, 0xC) + block + 16) == (u32)(s32)memory) break;
            next = (sead::ListNode*)field<s32>(block, useListOffset + 0x4);
        }
        s32 restSize = field<s32>(block, 0x8) - size;
        if ((u32)restSize >= 16) {
            field<s32>(block, 0x8) = size;
            s32 blockMemory = field<s32>(block, 0xC) + block + 16;
            if ((s32)(blockMemory + size) != 0) {
                field<s32>(blockMemory, size) = 0;
                field<s32>(blockMemory, size + 0x4) = 0;
                field<s32>(blockMemory, size + 0x8) = 0;
                field<s32>(blockMemory, size + 0xC) = 0;
            }
            field<s32>(blockMemory, size + 0x8) = restSize - 16;
            pushToFreeList((sead::MemBlock*)(blockMemory + size));
            result = block + field<s32>(block, 0xC) + 16;
            if (!criticalSection) return (void*)result;
        } else {
            result = block + field<s32>(block, 0xC) + 16;
            if (!criticalSection) return (void*)result;
        }
        criticalSection->unlock();
        return (void*)result;
    }
    return (void*)isDone;
}

// Shortens a used block at its beginning; what is cut off becomes a free block.
void* sead::ExpHeap::resizeFront(void* memory, u32 size)
{
    sead::MemBlock* memBlock;
    s32 result;
    bool isDone = isInclude(memory);
    s32 isIncluded = isDone;
    if (isIncluded != 0) {
        s32 isLockNeeded = mFlags & 1;
        if (isLockNeeded != 0) isLockNeeded = 1;
        sead::CriticalSection* criticalSection = NULL;
        if (isLockNeeded != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 useListOffset = mUseListOffset;
        sead::ListNode* next = mUseList.mStartEnd.mNext;
        for (;;) {
            memBlock = (sead::MemBlock*)((u8*)next + -useListOffset);
            if ((u32)(s32)memBlock == (u32)(s32)((u8*)this + -mUseListOffset + 0x88)) {
                if (criticalSection) criticalSection->unlock();
                isDone = false;
                return (void*)isDone;
            }
            if ((u32)(s32)((u8*)memBlock + memBlock->mOffset + 0x10) == (u32)(s32)memory) break;
            next = (sead::ListNode*)field<s32>(memBlock, useListOffset + 0x4);
        }
        s32 restSize = memBlock->mOffset + memBlock->mSize - size;
        if ((u32)restSize >= 16) {
            if ((s32)((u8*)memBlock + restSize) != 0) {
                field<s32>(memBlock, restSize) = 0;
                field<s32>(memBlock, restSize + 0x4) = 0;
                field<s32>(memBlock, restSize + 0x8) = 0;
                field<s32>(memBlock, restSize + 0xC) = 0;
            }
            field<s32>(memBlock, restSize + 0x8) = size;
            mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock + mUseListOffset + restSize));
            mUseList.mCount++;
            ((sead::ListNode*)((u8*)memBlock + mUseListOffset))->erase();
            mUseList.mCount--;
            memBlock->mSize = restSize - 16;
            memBlock->mOffset = 0;
            pushToFreeList(memBlock);
            result = (s32)((u8*)memBlock + restSize + field<s32>(memBlock, restSize + 0xC) + 0x10);
            if (!criticalSection) return (void*)result;
        } else {
            memBlock->mOffset = restSize;
            if (restSize != 0) field<s32>(memBlock, restSize + 0xC) = (s32)((u8*)memBlock + 0x1);
            result = (s32)((u8*)memBlock + memBlock->mOffset + 0x10);
            if (!criticalSection) return (void*)result;
        }
        criticalSection->unlock();
        return (void*)result;
    }
    return (void*)isDone;
}

sead::MemBlock* sead::ExpHeap::allocFromHead(u32 size, s32 alignment)
{
    sead::MemBlock* memBlock = findFreeMemBlockFromHead(size, alignment, mFindMode);
    sead::MemBlock* memBlock2 = memBlock;
    if (memBlock2) {
        s32 memory = (s32)((u8*)memBlock2 + memBlock2->mOffset + 0x10);
        s32 alignedMemory = memory + alignment - 1 & ~(alignment - 1);
        s32 restSize = memBlock2->mSize - (size + (alignedMemory - memory));
        memBlock2->mOffset = alignedMemory - memory;
        if (alignedMemory != memory) field<s32>(memBlock2, alignedMemory - memory + 0xC) = (s32)((u8*)memBlock2 + 0x1);
        memBlock2->mSize = size;
        ((sead::ListNode*)((u8*)memBlock2 + mFreeListOffset))->erase();
        mFreeList.mCount--;
        mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock2 + mUseListOffset));
        mUseList.mCount++;
        if ((u32)restSize <= 16) {
            if (restSize != 0) memBlock2->mSize = size + restSize;
        } else {
            s32 blockMemory = (s32)((u8*)memBlock2 + memBlock2->mOffset + 0x10);
            if ((s32)(blockMemory + size) != 0) {
                field<s32>(blockMemory, size) = 0;
                field<s32>(blockMemory, size + 0x4) = 0;
                field<s32>(blockMemory, size + 0x8) = 0;
                field<s32>(blockMemory, size + 0xC) = 0;
            }
            field<s32>(blockMemory, size + 0x8) = restSize - 16;
            pushToFreeList((sead::MemBlock*)(blockMemory + size));
        }
        memBlock = memBlock2;
    }
    return memBlock;
}

sead::MemBlock* sead::ExpHeap::allocFromTail(u32 size)
{
    s32 block;
    u8 findMode = mFindMode;
    s32 found = 0;
    s32 zero_ = found;
    if (mFreeList.mCount <= 0) {
        block = 0;
    } else {
        sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
        if (!prev) goto L2C;
        block = (s32)((u8*)prev + -mFreeListOffset);
    }
    if (block == 0) return NULL;
    for (;;) {
        s32 blockSize = field<s32>(block, 0x8);
        if (size <= (u32)blockSize) {
            if (findMode == 0) break;
            if (found != 0) {
                if (findMode == 1) {
                    if ((u32)field<s32>(found, 0x8) <= (u32)blockSize) goto L26;
                } else if (findMode != 2 || (u32)field<s32>(found, 0x8) >= (u32)blockSize) {
                    goto L26;
                }
            }
            found = block;
        }
    L26:;
        s32 freeListOffset = mFreeListOffset;
        s32 prevNode = field<s32>(freeListOffset, block);
        if ((u32)prevNode == (u32)(s32)&mFreeList) goto L2C;
        block = prevNode - freeListOffset;
        if (prevNode == freeListOffset) goto L2C;
    }
    found = block;
L2C:;
    if (found != 0) {
        s32 restSize = field<s32>(found, 0x8) - size;
        if ((u32)restSize <= 16) {
            ((sead::ListNode*)(mFreeListOffset + found))->erase();
            mFreeList.mCount--;
            mUseList.mStartEnd.insertFront((sead::ListNode*)(mUseListOffset + found));
            mUseList.mCount++;
            return (sead::MemBlock*)found;
        }
        field<s32>(found, 0x8) = restSize - 16;
        s32 blockMemory = field<s32>(found, 0xC) + found + 16;
        s32 usedBlock = blockMemory + restSize - 16;
        if (blockMemory + restSize - 16 != 0) {
            field<s32>(usedBlock, 0x0) = zero_;
            field<s32>(usedBlock, 0x4) = zero_;
            field<s32>(usedBlock, 0x8) = zero_;
            field<s32>(usedBlock, 0xC) = zero_;
        }
        field<s32>(usedBlock, 0x8) = size;
        mUseList.mStartEnd.insertFront((sead::ListNode*)(mUseListOffset + usedBlock));
        mUseList.mCount++;
        return (sead::MemBlock*)usedBlock;
    }
    return NULL;
}

sead::MemBlock* sead::ExpHeap::allocFromTail(u32 size, s32 alignment)
{
    sead::MemBlock* memBlock = findFreeMemBlockFromTail(size, alignment, mFindMode);
    sead::MemBlock* memBlock2 = memBlock;
    if (memBlock2) {
        u32 size2 = memBlock2->mSize;
        s32 headerSize = (s32)memBlock2->mOffset + 16;
        s32 memory = (s32)((u8*)memBlock2 + size2 - size + headerSize);
        s32 paddedSize = memory - (memory & ~(alignment - 1)) + size;
        if (size2 - paddedSize <= 16) {
            memBlock2->mOffset = size2 - paddedSize;
            if ((s32)(size2 - paddedSize) != 0) field<s32>(memBlock2, size2 - paddedSize + 0xC) = (s32)((u8*)memBlock2 + 0x1);
            memBlock2->mSize = paddedSize;
            ((sead::ListNode*)((u8*)memBlock2 + mFreeListOffset))->erase();
            mFreeList.mCount--;
            mUseList.mStartEnd.insertFront((sead::ListNode*)((u8*)memBlock2 + mUseListOffset));
            mUseList.mCount++;
            return memBlock2;
        }
        s32 restSize = (s32)(size2 - paddedSize) - 16;
        memBlock2->mSize = restSize;
        s32 usedBlock = (s32)((u8*)memBlock2 + headerSize + restSize);
        if ((s32)((u8*)memBlock2 + headerSize + restSize) != 0) {
            field<s32>(usedBlock, 0x0) = 0;
            field<s32>(usedBlock, 0x4) = 0;
            field<s32>(usedBlock, 0x8) = 0;
            field<s32>(usedBlock, 0xC) = 0;
        }
        field<s32>(usedBlock, 0x8) = paddedSize;
        mUseList.mStartEnd.insertFront((sead::ListNode*)(mUseListOffset + usedBlock));
        mUseList.mCount++;
        memBlock = (sead::MemBlock*)usedBlock;
    }
    return memBlock;
}

s32 sead::ExpHeap::compareMemBlockAddress(sead::MemBlock* a, sead::MemBlock* b)
{
    return (s32)((u8*)a + -(s32)b) >= 0 ? 1 : -1;
}

// If the memory begins later than the block's header does, the word before it has the block's address plus one.
void sead::ExpHeap::free(void* memory)
{
    if (!memory) return;
    s32 isIncluded = isInclude(memory);
    if (isIncluded != 0) {
        u32 flags = mFlags;
        if ((s32)(flags & 2) == 0) {
            s32 isLockNeeded = flags & 1;
            if (isLockNeeded != 0) isLockNeeded = 1;
            sead::CriticalSection* criticalSection = NULL;
            if (isLockNeeded != 0) {
                criticalSection = &mCriticalSection;
                mCriticalSection.lock();
            }
            s32 wordBefore = field<s32>(memory, -0x4);
            sead::MemBlock* memBlock = (wordBefore & 1) != 0 ? (sead::MemBlock*)(wordBefore - 1) : (sead::MemBlock*)((u8*)memory + -0x10);
            if (!memBlock) {
                walkUseList();
                walkFreeList();
                if (!criticalSection) return;
            } else {
                ((sead::ListNode*)((u8*)memBlock + mUseListOffset))->erase();
                mUseList.mCount--;
                memBlock->mSize += memBlock->mOffset;
                memBlock->mOffset = 0;
                pushToFreeList(memBlock);
                if (!criticalSection) return;
            }
            criticalSection->unlock();
        }
    }
}

// Gives the free block at the open end back to the parent heap. Which end that is depends on the direction.
u32 sead::ExpHeap::adjust()
{
    u32 size;
    u32 newSize;
    s32 firstFree;
    s32 lastFree;
    s32 lastUsed;
    s32 firstUsed;
    sead::Heap* heap = mParent;
    if (!heap) {
        size = mSize;
    } else {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockNeeded = mFlags & 1;
        if (isLockNeeded != 0) isLockNeeded = 1;
        if (isLockNeeded != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 useListOffset = mUseListOffset;
        if ((u8)mDirection == 1) {
            func_0049F434(&mUseList, useListOffset, (s32)&sead::ExpHeap::compareMemBlockAddress);
            if (mFreeList.mCount > 0) {
                sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
                if (prev) {
                    lastFree = (s32)((u8*)prev + -mFreeListOffset);
                    goto L2A;
                }
            }
            lastFree = 0;
        L2A:;
            if (mUseList.mCount > 0) {
                sead::ListNode* prev2 = mUseList.mStartEnd.mPrev;
                if (prev2) {
                    lastUsed = (s32)((u8*)prev2 + -mUseListOffset);
                    goto L33;
                }
            }
            lastUsed = 0;
        L33:;
            if ((u32)lastFree > (u32)lastUsed && lastFree != 0) {
                newSize = lastFree - (s32)mStart;
                ((sead::ListNode*)(lastFree + mFreeListOffset))->erase();
                mFreeList.mCount--;
                sead::Heap* parent = mParent;
                if (parent->resizeBack(mStart, newSize)) {
                    mSize = newSize;
                    goto L6D;
                }
            }
        } else {
            func_0049F434(&mUseList, useListOffset, (s32)&sead::ExpHeap::compareMemBlockAddress);
            if (mFreeList.mCount > 0) {
                sead::ListNode* next = mFreeList.mStartEnd.mNext;
                if (next) {
                    firstFree = (s32)((u8*)next + -mFreeListOffset);
                    goto L4A;
                }
            }
            firstFree = 0;
        L4A:;
            if (mUseList.mCount > 0) {
                sead::ListNode* next2 = mUseList.mStartEnd.mNext;
                if (next2) {
                    firstUsed = (s32)((u8*)next2 + -mUseListOffset);
                    goto L53;
                }
            }
            firstUsed = 0;
        L53:;
            if ((u32)firstFree < (u32)firstUsed && firstFree != 0) {
                newSize = (s32)(mSize - (field<s32>(firstFree, 0xC) + field<s32>(firstFree, 0x8))) - 16;
                ((sead::ListNode*)(firstFree + mFreeListOffset))->erase();
                mFreeList.mCount--;
                sead::Heap* parent2 = mParent;
                void* newStart = parent2->resizeFront(mStart, newSize);
                if (newStart) {
                    mStart = newStart;
                    mSize = newSize;
                    goto L6D;
                }
            }
        }
        newSize = mSize;
    L6D:;
        if (criticalSection) criticalSection->unlock();
        size = newSize;
    }
    return size;
}

void sead::ExpHeap::destroy()
{
    sHeapTreeLock.lock();
    sead::Heap* parent = mParent;
    void* start = mStart;
    this->~ExpHeap();
    if (parent != NULL && parent->isFreeable()) parent->free(start);
    sHeapTreeLock.unlock();
}

void sead::ExpHeap::freeAll()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 isLockNeeded = mFlags & 1;
    if (isLockNeeded != 0) isLockNeeded = 1;
    if (isLockNeeded != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    dispose(NULL, NULL);
    mUseList.clear();
    mFreeList.clear();
    createMaxSizeFreeMemBlock();
    if (!criticalSection) return;
    criticalSection->unlock();
}

// A negative alignment, or the heap's direction, makes it look from the other end. If nothing is found, a callback of the heap manager is told.
void* sead::ExpHeap::tryAlloc(u32 size, s32 alignment)
{
    s32 alignedSize;
    s32 failedArg[5];
    sead::MemBlock* memBlock;
    S_0010983C_4* allocFailedCallback2;
    s32 memory;
    u32 neededSize = size;
    sead::HeapMgr* sHeapMgr2 = sHeapMgr;
    u32 size2 = mSize;
    if (neededSize < 4) neededSize = 4;
    u32 v2 = neededSize;
    if (size2 > v2) {
        s32 absAlignment = (alignment ^ alignment >> 0x1F) - (alignment >> 0x1F);
        s32 wrongBits = absAlignment & absAlignment - 1;
        if (wrongBits == 0) {
            alignedSize = (s32)neededSize + 3 & ~3;
            sead::CriticalSection* criticalSection = NULL;
            s32 isLockNeeded = mFlags & 1;
            if (isLockNeeded != 0) isLockNeeded = 1;
            if (isLockNeeded != 0) {
                criticalSection = &mCriticalSection;
                mCriticalSection.lock();
            }
            s32 directedAlignment = mDirection * alignment;
            if (directedAlignment < 0) {
                directedAlignment = -directedAlignment;
                if (directedAlignment > 4) {
                    memBlock = allocFromTail(alignedSize, directedAlignment);
                } else {
                    memBlock = allocFromTail(alignedSize);
                }
            } else if (directedAlignment > 4) {
                memBlock = allocFromHead(alignedSize, directedAlignment);
            } else {
                s32 blockSize = alignedSize;
                sead::MemBlock* memBlock2 = findFreeMemBlockFromHead(blockSize, mFindMode);
                if (!memBlock2) {
                    memory = 0;
                    goto L8A;
                }
                field<s32>(failedArg, 0x4) = (s32)((u8*)memBlock2 + memBlock2->mOffset + 0x10);
                u32 size3 = memBlock2->mSize;
                memBlock2->mSize = blockSize;
                ((sead::ListNode*)((u8*)memBlock2 + mFreeListOffset))->erase();
                mFreeList.mCount--;
                s32 useListOffset = mUseListOffset;
                field<s32>(failedArg, 0x0) = (s32)&mUseList;
                ((sead::ListNode*)field<s32>(failedArg, 0x0))->insertFront((sead::ListNode*)((u8*)memBlock2 + useListOffset));
                s32 v14 = field<s32>(failedArg, 0x0);
                field<s32>(v14, 0x8)++;
                if (size3 - blockSize <= 16) {
                    if ((s32)(size3 - blockSize) != 0) memBlock2->mSize = blockSize + (size3 - blockSize);
                } else {
                    s32 blockMemory = field<s32>(failedArg, 0x4);
                    if (blockMemory + blockSize != 0) {
                        field<s32>(blockMemory, blockSize) = 0;
                        field<s32>(blockMemory, blockSize + 0x4) = 0;
                        field<s32>(blockMemory, blockSize + 0x8) = 0;
                        field<s32>(blockMemory, blockSize + 0xC) = 0;
                    }
                    field<s32>(blockMemory, blockSize + 0x8) = (s32)(size3 - blockSize) - 16;
                    pushToFreeList((sead::MemBlock*)(blockMemory + blockSize));
                }
                memBlock = memBlock2;
            }
            memory = 0;
            if (memBlock) {
                memory = (s32)((u8*)memBlock + memBlock->mOffset + 0x10);
                goto L99;
            }
        L8A:;
            if (sHeapMgr2) {
                S_0010983C_4* allocFailedCallback = sHeapMgr2->mAllocFailedCallback;
                if (allocFailedCallback) {
                    field<s32>(failedArg, 0x0) = (s32)this;
                    field<s32>(failedArg, 0x4) = size;
                    field<s32>(failedArg, 0x8) = alignment;
                    field<s32>(failedArg, 0xC) = alignedSize;
                    field<s32>(failedArg, 0x10) = directedAlignment;
                    vcall<void>(allocFailedCallback, 0x0, (s32)failedArg);
                }
            }
        L99:;
            if (criticalSection) criticalSection->unlock();
            return (void*)memory;
        }
        if (!sHeapMgr2) return NULL;
        allocFailedCallback2 = sHeapMgr2->mAllocFailedCallback;
        if (!allocFailedCallback2) return NULL;
    } else {
        if (!sHeapMgr2) return NULL;
        allocFailedCallback2 = sHeapMgr2->mAllocFailedCallback;
        if (!allocFailedCallback2) return NULL;
    }
    alignedSize = (s32)this;
    field<s32>(failedArg, 0x0) = size;
    field<s32>(failedArg, 0x4) = alignment;
    field<s32>(failedArg, 0x8) = neededSize;
    field<s32>(failedArg, 0xC) = alignment;
    vcall<void>(allocFailedCallback2, 0x0, (s32)&alignedSize, (s32)allocFailedCallback2);
    return NULL;
}

sead::ExpHeap::~ExpHeap()
{
    unk18 = (s32)data_006F75F0;
    destruct();
}

bool sead::ExpHeap::isFreeable()
{
    return true;
}

// What a search of the list left behind in the released game: it finds nothing and has no effect.
void sead::ExpHeap::walkUseList()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    s32 useListOffset = mUseListOffset;
    sead::ListNode* next = mUseList.mStartEnd.mNext;
    for (;;) {
        s32 v4 = (s32)((u8*)next + -useListOffset);
        if (v4 == (s32)((u8*)this + -mUseListOffset + 0x88)) break;
        next = (sead::ListNode*)field<s32>(v4, useListOffset + 0x4);
    }
    if (!criticalSection) return;
    criticalSection->unlock();
}

u32 sead::ExpHeap::getFreeSize()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    s32 freeListOffset = mFreeListOffset;
    s32 v4 = 0;
    for (;;) {
        s32 v5 = (s32)((u8*)next + -freeListOffset);
        if (v5 == (s32)((u8*)this + -mFreeListOffset + 0x78)) break;
        next = (sead::ListNode*)field<s32>(v5, freeListOffset + 0x4);
        v4 += field<s32>(v5, 0x8);
    }
    if (criticalSection) criticalSection->unlock();
    return v4;
}

// What a search of the list left behind in the released game: it finds nothing and has no effect.
void sead::ExpHeap::walkFreeList()
{
    sead::CriticalSection* criticalSection = NULL;
    s32 v = mFlags & 1;
    if (v != 0) v = 1;
    if (v != 0) {
        criticalSection = &mCriticalSection;
        mCriticalSection.lock();
    }
    s32 freeListOffset = mFreeListOffset;
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    for (;;) {
        s32 v4 = (s32)((u8*)next + -freeListOffset);
        if (v4 == (s32)((u8*)this + -mFreeListOffset + 0x78)) break;
        next = (sead::ListNode*)field<s32>(v4, freeListOffset + 0x4);
    }
    if (!criticalSection) return;
    criticalSection->unlock();
}

void* sead::ExpHeap::getStartAddress()
{
    return mStart;
}

u32 sead::ExpHeap::getMaxAllocatableSize(s32 alignment)
{
    sead::MemBlock* memBlock;
    s32 block;
    s32 absAlignment = (alignment ^ alignment >> 0x1F) - (alignment >> 0x1F);
    s32 wrongBits = absAlignment & absAlignment - 1;
    if (wrongBits == 0) {
        sead::CriticalSection* criticalSection = NULL;
        s32 isLockNeeded = mFlags & 1;
        if (isLockNeeded != 0) isLockNeeded = 1;
        if (isLockNeeded != 0) {
            criticalSection = &mCriticalSection;
            mCriticalSection.lock();
        }
        s32 directedAlignment = mDirection * alignment;
        if (directedAlignment < 0) {
            if (-directedAlignment > 4) {
                memBlock = findFreeMemBlockFromTail(4, -directedAlignment, 2);
            } else {
                memBlock = NULL;
                if (mFreeList.mCount <= 0) {
                    block = 0;
                } else {
                    sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
                    if (!prev) goto L57;
                    block = (s32)((u8*)prev + -mFreeListOffset);
                }
                if (block == 0) goto L5F;
                for (;;) {
                    s32 blockSize = field<s32>(block, 0x8);
                    if (4 <= (u32)blockSize) {
                        if (2 == 0) break;
                        if (memBlock) {
                            if (2 == 1) {
                                if (memBlock->mSize <= (u32)blockSize) goto L4C;
                            } else if (memBlock->mSize >= (u32)blockSize) {
                                goto L4C;
                            }
                        }
                        memBlock = (sead::MemBlock*)block;
                    }
                L4C:;
                    s32 freeListOffset = mFreeListOffset;
                    s32 prevNode = field<s32>(freeListOffset, block);
                    if ((u32)prevNode == (u32)(s32)&mFreeList) goto L57;
                    block = prevNode - freeListOffset;
                    if (prevNode == freeListOffset) goto L57;
                }
                memBlock = (sead::MemBlock*)block;
            }
        } else if (directedAlignment > 4) {
            memBlock = findFreeMemBlockFromHead(4, directedAlignment, 2);
        } else {
            memBlock = findFreeMemBlockFromHead(4, 2);
        }
    L57:;
        if (memBlock) {
            u32 size = memBlock->mSize;
            if (criticalSection) criticalSection->unlock();
            return size;
        }
    L5F:;
        if (criticalSection) criticalSection->unlock();
    }
    return 0;
}

sead::MemBlock* sead::ExpHeap::findFreeMemBlockFromHead(u32 size, s32 findMode)
{
    s32 v2;
    s32 v = 0;
    sead::ListNode* next = mFreeList.mStartEnd.mNext;
    s32 freeListOffset = mFreeListOffset;
    for (;;) {
        v2 = (s32)((u8*)next + -freeListOffset);
        if (v2 == (s32)((u8*)this + -mFreeListOffset + 0x78)) return (sead::MemBlock*)v;
        s32 v3 = field<s32>(v2, 0x8);
        if (size <= (u32)v3) {
            if (findMode == 0) break;
            if (v != 0) {
                if (findMode == 1) {
                    if ((u32)field<s32>(v, 0x8) <= (u32)v3) goto L1D;
                } else if (findMode != 2 || (u32)field<s32>(v, 0x8) >= (u32)v3) {
                    goto L1D;
                }
            }
            v = v2;
        }
    L1D:;
        next = (sead::ListNode*)field<s32>(v2, freeListOffset + 0x4);
    }
    return (sead::MemBlock*)v2;
}

sead::MemBlock* sead::ExpHeap::findFreeMemBlockFromHead(u32 size, s32 alignment, s32 findMode)
{
    s32 found = 0;
    s32 freeListOffset = mFreeListOffset;
    s32 block = (s32)((u8*)mFreeList.mStartEnd.mNext + -freeListOffset);
    for (;;) {
        if (block == (s32)((u8*)this + -mFreeListOffset + 0x78)) return (sead::MemBlock*)found;
        s32 blockSize = field<s32>(block, 0x8);
        if ((u32)blockSize >= size) {
            s32 memory = field<s32>(block, 0xC) + block + 16;
            if ((memory + alignment - 1 & ~(alignment - 1)) - memory + size <= (u32)blockSize) {
                if (findMode == 0) break;
                if (found != 0) {
                    if (findMode == 1) {
                        if ((u32)field<s32>(found, 0x8) <= (u32)blockSize) goto L29;
                    } else if (findMode != 2 || (u32)field<s32>(found, 0x8) >= (u32)blockSize) {
                        goto L29;
                    }
                }
                found = block;
            }
        }
    L29:;
        block = field<s32>(block, freeListOffset + 0x4) - freeListOffset;
    }
    return (sead::MemBlock*)block;
}

sead::MemBlock* sead::ExpHeap::findFreeMemBlockFromTail(u32 size, s32 alignment, s32 findMode)
{
    s32 freeListOffset;
    s32 prevNode;
    s32 block;
    s32 found = 0;
    if (mFreeList.mCount <= 0) {
        block = 0;
    } else {
        sead::ListNode* prev = mFreeList.mStartEnd.mPrev;
        if (!prev) return (sead::MemBlock*)found;
        block = (s32)((u8*)prev + -mFreeListOffset);
    }
    if (block != 0) {
        do {
            s32 blockSize = field<s32>(block, 0x8);
            if ((u32)blockSize >= size) {
                s32 memory = (s32)(field<s32>(block, 0xC) + block + (blockSize - size)) + 16;
                if (memory - (memory & ~(alignment - 1)) + size <= (u32)blockSize) {
                    if (findMode == 0) {
                        found = block;
                        return (sead::MemBlock*)found;
                    }
                    if (found != 0) {
                        if (findMode == 1) {
                            if ((u32)field<s32>(found, 0x8) <= (u32)blockSize) goto L30;
                        } else if (findMode != 2 || (u32)field<s32>(found, 0x8) >= (u32)blockSize) {
                            goto L30;
                        }
                    }
                    found = block;
                }
            }
        L30:;
            freeListOffset = mFreeListOffset;
            prevNode = field<s32>(freeListOffset, block);
            if ((u32)prevNode == (u32)(s32)&mFreeList) break;
            block = prevNode - freeListOffset;
        } while (prevNode != freeListOffset);
        return (sead::MemBlock*)found;
    }
    return (sead::MemBlock*)found;
}

u32 sead::ExpHeap::getSize()
{
    return mSize;
}

bool sead::ExpHeap::isInclude(void* address)
{
    s32 v;
    void* start = mStart;
    u32 size = mSize;
    if ((u8)mDirection == 1) {
        void* p = start;
        start = (u8*)start + 0x98;
        v = (s32)((u8*)p + size);
    } else {
        v = (s32)((u8*)start + size - 0x98);
    }
    return address < start || (u32)v <= (u32)(s32)address ? 0 : 1;
}
