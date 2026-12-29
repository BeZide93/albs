#include "Library/ThreadSync.hpp"

#include "Actor/EventPlayer.hpp"
#include "Gfx/RenderStateCommands.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/RomArchive.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 sBreakHandler;

s64 nn::svc::arbitrateAddress(s32 arbiter, s32 address, s32 type, s32 value, s32 timeoutLow, s32 timeoutHigh)
{
    s32 v2;
    s32 v = ::svc<0x22, 0x3f>(v2, arbiter, address, type, value, timeoutLow, timeoutHigh);
    return join(v, v2);
}

void EventPlayer::start(const sead::SafeString& name)
{
    playEvents(name, 1, 0.0f);
}

void sead::RenderBuffer::construct()
{
    mColorAddress = 0;
    mColorFormat = 0;
    mIsBlock32 = false;
    mColorWidth = 0xF0;
    mColorHeight = 0x190;
    unk20 = this;
    mClearColor[0] = 0.0f;
    mClearColor[1] = 0.0f;
    mClearColor[2] = 0.0f;
    mClearColor[3] = 0.0f;
    mDepthAddress = 0;
    mDepthFormat = 3;
    mDepthWidth = 0xF0;
    mDepthHeight = 0x190;
    mClearDepth = 1.0f;
    mClearStencil = 0;
    unk3C = this;
    mWidth = 0xF0;
    mHeight = 0x190;
}

// The lock is free while its counter is positive; negative, it says how many threads wait.
void nn::os::lockSimpleLock(s32* lock)
{
    s32 v4;
    do {
        s32 v = ldrex((s32)lock);
        if (v <= 0) {
            clrex();
            nn::os::waitForSimpleLock(lock);
            break;
        }
        v4 = strex(-v, (s32)lock);
    } while (v4 != 0);
}

void nn::os::waitForSimpleLock(s32* lock)
{
    s32 v4;
L3:;
    for (;;) {
        do {
            s32 v = ldrex((s32)lock);
            if (v >= 0) {
                clrex();
                for (;;) {
                    s32 v2 = ldrex((s32)lock);
                    if (v2 <= 0) break;
                    s32 v3 = strex(-v2, (s32)lock);
                    if (v3 == 0) return;
                }
                clrex();
                goto L3;
            }
            v4 = strex(v - 1, (s32)lock);
        } while (v4 != 0);
    L1A:;
        for (;;) {
            nn::svc::arbitrateAddress(sAddressArbiter, (s32)lock, 1, 0, 0, 0);
            for (;;) {
                s32 v7 = ldrex((s32)lock);
                if (v7 <= 0) break;
                s32 v8 = strex(1 - v7, (s32)lock);
                if (v8 == 0) return;
            }
            clrex();
        }
        return;
    }
    goto L1A;
}

void sead::CriticalSection::lock()
{
    ((nn::os::CriticalSection*)&unk10)->enter();
}

void nn::os::CriticalSection::enter()
{
    if (tls() != mOwner) {
        nn::os::lockSimpleLock(&mLock);
        mOwner = tls();
    }
    mLockCount++;
}

// Takes the block out of the list of used address ranges.
void nn::os::AddressSpaceManager::free(nn::os::SharedMemoryBlock* block)
{
    mLock.enter();
    if (block->mPrev == block) {
        mBlocks = NULL;
    } else {
        nn::os::SharedMemoryBlock* blocks = mBlocks;
        if (blocks == block) mBlocks = blocks->mNext;
        block->mNext->mPrev = block->mPrev;
        block->mPrev->mNext = block->mNext;
    }
    block->mNext = NULL;
    block->mPrev = NULL;
    block->mAddress = 0;
    block->mSize = 0;
    mLock.leave();
}

void nn::os::CriticalSection::leave()
{
    s32 v = mLockCount - 1;
    mLockCount = v;
    if (v != 0) return;
    mOwner = 0;
    nn::os::unlockSimpleLock(&mLock);
}

void nn::os::Thread::join()
{
    s32 v2;
    if (!mIsJoined) {
        s32 v = ::svc<0x24, 0xd>(v2, mHandle, -1, -1);
        if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
        mIsJoined = true;
    }
}

// Its arguments mean nothing: they are what happened to be in the registers.
void nndbgPanic()
{
    nn::dbg::breakProcess(0);
}

void nn::dbg::breakProcess(s32 reason)
{
    s32 r2;
    s32 sBreakHandler2 = sBreakHandler;
    if (sBreakHandler2 != 0) {
        sBreakHandler = 0;
        ((void (*)(s32, s32, s32, s32, s32, s32))sBreakHandler2)(reason, 0, 0, 0, 0, r2);
    }
    nn::svc::breakProgram(reason);
}

s32 nn::dsp::cmdUnloadComponent(s32* session)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x120000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

// A negative alignment takes the memory from the end of the free block.
s32 nn::fnd::allocFromExpHeap(nn::fnd::ExpHeapHead* heap, s32 size, s32 alignment)
{
    if (size == 0) size = 1;
    void* result = NULL;
    s32 alignedSize = size + 3 & ~3;
    s32 isFirstFit = 1 & ~heap->mBlocks.mAllocMode;
    if (alignment < 0) {
        nn::fnd::ExpHeapBlock* block = heap->mBlocks.mLastFree;
        nn::fnd::ExpHeapBlock* foundFromEnd = NULL;
        u32 foundSizeFromEnd = -1;
        void* memoryFromEnd = foundFromEnd;
        if (block) {
            do {
                u32 size2 = block->mSize;
                s32 v4 = (s32)((u8*)block + size2 - alignedSize + 0x10) & ~(-alignment - 1);
                if (v4 - (s32)((u8*)block + 0x10) >= 0 && size2 < foundSizeFromEnd) {
                    foundFromEnd = block;
                    foundSizeFromEnd = size2;
                    memoryFromEnd = (void*)v4;
                    if (isFirstFit != 0 || (s32)foundSizeFromEnd == alignedSize) break;
                }
                block = block->mPrev;
            } while (block);
            if (foundFromEnd) result = nn::fnd::convertFreeBlockToUsedBlock(&heap->mBlocks, foundFromEnd, memoryFromEnd, alignedSize, 1);
        }
    } else {
        nn::fnd::ExpHeapBlock* freeBlock = heap->mBlocks.mFirstFree;
        nn::fnd::ExpHeapBlock* found = NULL;
        u32 foundSize = -1;
        void* memory = found;
        if (freeBlock) {
            do {
                u32 size3 = freeBlock->mSize;
                s32 v7 = (s32)((u8*)freeBlock + alignment + 0xF) & ~(alignment - 1);
                if (size3 >= (u32)(v7 - (s32)((u8*)freeBlock + 0x10) + alignedSize) && foundSize > size3) {
                    found = freeBlock;
                    foundSize = size3;
                    memory = (void*)v7;
                    if (isFirstFit != 0 || (s32)foundSize == alignedSize) break;
                }
                freeBlock = freeBlock->mNext;
            } while (freeBlock);
            if (found) result = nn::fnd::convertFreeBlockToUsedBlock(&heap->mBlocks, found, memory, alignedSize, (s32)result);
        }
    }
    return (s32)result;
}

s32 nn::fnd::getNextListObject(nn::fnd::List* list, s32 object)
{
    return object == 0 ? list->mHead : field<s32>(list->mOffset, object + 0x4);
}

// Returns the group from before.
s32 nn::fnd::setExpHeapGroupId(nn::fnd::ExpHeapHead* heap, u16 groupId)
{
    u16 groupId2 = heap->mBlocks.mGroupId;
    heap->mBlocks.mGroupId = groupId;
    return groupId2;
}

// Mode 0 takes the first free block that fits, 1 the smallest; returns the mode from before.
s32 nn::fnd::setExpHeapAllocMode(nn::fnd::ExpHeapHead* heap, s32 mode)
{
    u16 allocMode = heap->mBlocks.mAllocMode;
    heap->mBlocks.mAllocMode = mode & 1 | allocMode & ~1;
    return allocMode & 1;
}

bool nn::fnd::useMarginOfAlignment(nn::fnd::ExpHeapHead* heap, bool isUsed)
{
    bool usesMarginOfAlignment = heap->mBlocks.mUsesMarginOfAlignment;
    heap->mBlocks.mUsesMarginOfAlignment = isUsed;
    return usesMarginOfAlignment;
}
