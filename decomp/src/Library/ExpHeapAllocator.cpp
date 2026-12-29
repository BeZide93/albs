#include "Library/ExpHeapAllocator.hpp"

#include "Library/OsLightEvent.hpp"
#include "Library/RomArchive.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nn::fnd::ExpHeap::free(void* memory)
{
    nn::fnd::freeToExpHeap(&mHead, memory);
    mAllocationNum--;
}

void nn::fnd::ExpHeap::finalize()
{
    if (mHead.mSignature != 0) {
        nn::fnd::destroyExpHeap(&mHead);
        mHead.mSignature = 0;
    }
}

void nn::fnd::ExpHeapAllocator::vf08()
{

}

// Joins the block with the free blocks right before and behind it.
void nn::fnd::freeToExpHeap(nn::fnd::ExpHeapHead* heap, void* memory)
{
    nn::fnd::ExpHeapBlock* nextFree;
    s32 blockEnd = (s32)((u8*)memory + field<s32>(memory, -0xC));
    nn::fnd::ExpHeapBlock* block = (nn::fnd::ExpHeapBlock*)((u8*)memory + -((u32)(field<u16>(memory, -0xE) << 0x11) >> 0x19) - 0x10);
    s32 prevUsed = field<s32>(memory, -0x8);
    s32 nextUsed = field<s32>(memory, -0x4);
    if (prevUsed != 0) {
        field<s32>(prevUsed, 0xC) = nextUsed;
    } else {
        heap->mBlocks.mFirstUsed = (nn::fnd::ExpHeapBlock*)nextUsed;
    }
    if (nextUsed != 0) {
        field<s32>(nextUsed, 0x8) = prevUsed;
    } else {
        heap->mBlocks.mLastUsed = (nn::fnd::ExpHeapBlock*)prevUsed;
    }
    nn::fnd::ExpHeapBlock* freeBlock = heap->mBlocks.mFirstFree;
    nn::fnd::ExpHeapBlock* prevFree = NULL;
    if (freeBlock) {
        do {
            if (block <= freeBlock) {
                if ((u32)blockEnd != (u32)(s32)freeBlock) break;
                blockEnd = (s32)((u8*)freeBlock + freeBlock->mSize + 0x10);
                nn::fnd::ExpHeapBlock* prev = freeBlock->mPrev;
                nn::fnd::ExpHeapBlock* next = freeBlock->mNext;
                if (prev) {
                    prev->mNext = next;
                } else {
                    heap->mBlocks.mFirstFree = next;
                }
                if (next) {
                    next->mPrev = prev;
                    break;
                }
                heap->mBlocks.mLastFree = prev;
                break;
            }
            prevFree = freeBlock;
            freeBlock = freeBlock->mNext;
        } while (freeBlock);
        if (prevFree && (u32)(s32)((u8*)prevFree + prevFree->mSize + 0x10) == (u32)(s32)block) {
            nn::fnd::ExpHeapBlock* prev2 = prevFree->mPrev;
            block = prevFree;
            nn::fnd::ExpHeapBlock* next2 = prevFree->mNext;
            if (prev2) {
                prev2->mNext = next2;
            } else {
                heap->mBlocks.mFirstFree = next2;
            }
            if (next2) next2->mPrev = prev2;
            prevFree = prev2;
            if (!next2) heap->mBlocks.mLastFree = prev2;
        }
    }
    s32 blockSize = blockEnd - (s32)block;
    if ((u32)blockSize >= 16) {
        block->mSignature = 0x4652;
        block->mAttribute = 0;
        block->mSize = blockSize - 16;
        block->mPrev = prevFree;
        block->mNext = NULL;
        if (prevFree) {
            nextFree = prevFree->mNext;
            prevFree->mNext = block;
        } else {
            nextFree = heap->mBlocks.mFirstFree;
            heap->mBlocks.mFirstFree = block;
        }
        block->mNext = nextFree;
        if (nextFree) {
            nextFree->mPrev = block;
        } else {
            heap->mBlocks.mLastFree = block;
        }
    }
}

void nn::fnd::List::remove(void* item)
{
    u16 offset = mOffset;
    s32 prevItem = field<s32>(item, offset);
    s32 nextItem = field<s32>(item, offset + 0x4);
    if (prevItem != 0) {
        field<s32>(offset, prevItem + 0x4) = nextItem;
    } else {
        mHead = nextItem;
    }
    s32 v3 = field<s32>(item, offset + 0x4);
    if (v3 == 0) {
        mTail = field<s32>(item, offset);
    } else {
        field<s32>(v3, mOffset) = field<s32>(item, offset);
    }
    field<s32>(item, offset) = 0;
    field<s32>(item, offset + 0x4) = 0;
    mCount--;
}

void nn::fnd::destroyExpHeap(nn::fnd::ExpHeapHead* heap)
{
    heap->finalize();
}

void nn::fnd::ExpHeapAllocator::free(void* memory)
{
    nn::fnd::ExpHeap* heap = mHeap;
    heap->mLock.enter();
    heap->free(memory);
    heap->mLock.leave();
}

void* nn::fnd::ExpHeapAllocator::allocate(u32 size, s32 alignment)
{
    nn::fnd::ExpHeap* heap = mHeap;
    u8 groupId = mGroupId;
    u8 allocMode = mAllocMode;
    bool usesMarginOfAlignment = mUsesMarginOfAlignment;
    heap->mLock.enter();
    void* p = heap->allocate(size, alignment, groupId, allocMode, usesMarginOfAlignment);
    heap->mLock.leave();
    return p;
}
