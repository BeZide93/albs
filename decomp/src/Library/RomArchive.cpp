#include "Library/RomArchive.hpp"

#include "Library/OsLightEvent.hpp"
#include "Library/RomArchiveMount.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The system call that stops the program (svcBreak).
void nn::svc::breakProgram(s32 reason)
{
    s32 unused;
    ::svc<0x3C, 1>(unused, reason);
}

s32 nn::fs::getRomRequiredMemorySize(s32 maxFile, s32 maxDirectory, bool isCacheUsed)
{
    s32 b10[3];
    field<s32>(b10, 0x0) = 0;
    field<s32>(b10, 0x4) = 0;
    field<s32>(b10, 0x8) = 0;
    return nn::fs::getRomRequiredMemorySize(maxFile, maxDirectory, isCacheUsed, b10);
}

s32* nn::fs::getUserSession()
{
    if (sFsUserSession == 0) nn::err::throwFatalErr((s32)(s32)0xE0A046DB, 0x10D138);
    return (s32*)sFsUserSession;
}

void nn::fs::mountRom(s32 maxFile, s32 maxDirectory, void* memory, u32 memorySize, bool isCacheUsed)
{
    nn::fs::mountRom("rom:", maxFile, maxDirectory, memory, memorySize, isCacheUsed);
}

// Cuts a used block out of a free one. What is left in front and behind becomes a free block if it is big enough.
void* nn::fnd::convertFreeBlockToUsedBlock(nn::fnd::ExpHeapBlockLists* lists, nn::fnd::ExpHeapBlock* freeBlock, void* memory, s32 size, s32 isFromTail)
{
    nn::fnd::ExpHeapBlock* nextOfUsed;
    nn::fnd::ExpHeapBlock* nextOfFront;
    nn::fnd::ExpHeapBlock* nextOfBack;
    s32 usedStart = (s32)((u8*)memory + -0x10);
    s32 freeEnd = (s32)((u8*)freeBlock + freeBlock->mSize + 0x10);
    s32 usedEnd = (s32)((u8*)memory + size);
    nn::fnd::ExpHeapBlock* prev = freeBlock->mPrev;
    s32 freeStart = (s32)((u8*)freeBlock + -((u32)(freeBlock->mAttribute << 0x11) >> 0x19));
    nn::fnd::ExpHeapBlock* next = freeBlock->mNext;
    if (prev) {
        prev->mNext = next;
    } else {
        lists->mFirstFree = next;
    }
    s32 frontSize = usedStart - freeStart;
    if (next) {
        next->mPrev = prev;
    } else {
        lists->mLastFree = prev;
    }
    s32 usedBlock = usedStart;
    if ((u32)frontSize < 0x14 || (isFromTail == 0 && !lists->mUsesMarginOfAlignment)) {
        usedStart = freeStart;
    } else {
        field<u16>(freeStart, 0x0) = 0x4652;
        field<u16>(freeStart, 0x2) = 0;
        field<s32>(freeStart, 0xC) = 0;
        field<s32>(freeStart, 0x8) = (s32)prev;
        field<s32>(freeStart, 0x4) = frontSize - 16;
        if (prev) {
            nextOfFront = prev->mNext;
            prev->mNext = (nn::fnd::ExpHeapBlock*)freeStart;
        } else {
            nextOfFront = lists->mFirstFree;
            lists->mFirstFree = (nn::fnd::ExpHeapBlock*)freeStart;
        }
        field<s32>(freeStart, 0xC) = (s32)nextOfFront;
        prev = (nn::fnd::ExpHeapBlock*)freeStart;
        if (nextOfFront) {
            nextOfFront->mPrev = (nn::fnd::ExpHeapBlock*)freeStart;
        } else {
            lists->mLastFree = (nn::fnd::ExpHeapBlock*)freeStart;
        }
    }
    s32 backSize = freeEnd - usedEnd;
    if ((u32)backSize < 0x14 || (isFromTail == 1 && !lists->mUsesMarginOfAlignment)) {
        usedEnd = freeEnd;
    } else {
        field<u16>(usedEnd, 0x0) = 0x4652;
        field<u16>(usedEnd, 0x2) = 0;
        field<s32>(usedEnd, 0xC) = 0;
        field<s32>(usedEnd, 0x8) = (s32)prev;
        field<s32>(usedEnd, 0x4) = backSize - 16;
        if (prev) {
            nextOfBack = prev->mNext;
            prev->mNext = (nn::fnd::ExpHeapBlock*)usedEnd;
        } else {
            nextOfBack = lists->mFirstFree;
            lists->mFirstFree = (nn::fnd::ExpHeapBlock*)usedEnd;
        }
        field<s32>(usedEnd, 0xC) = (s32)nextOfBack;
        if (nextOfBack) {
            nextOfBack->mPrev = (nn::fnd::ExpHeapBlock*)usedEnd;
        } else {
            lists->mLastFree = (nn::fnd::ExpHeapBlock*)usedEnd;
        }
    }
    s32 usedSize = usedEnd - usedStart;
    if ((field<s32>(lists, -0x4) & 1) != 0 && (u32)usedSize > 3) {
        s32 word = usedStart - 4;
        if (usedSize << 0x1D < 0) {
            field<s32>(word, 0x4) = 0;
            word += 4;
        }
        s32 pairsLeft = (u32)usedSize >> 3;
        if (pairsLeft != 0) {
            do {
                field<s32>(word, 0x4) = 0;
                pairsLeft--;
                field<s32>(word, 0x8) = 0;
                word += 8;
            } while (pairsLeft != 0);
        }
    }
    field<u16>(usedBlock, 0x0) = 0x5544;
    field<s32>(usedBlock, 0x8) = 0;
    field<s32>(usedBlock, 0x4) = usedEnd - usedBlock - 16;
    field<s32>(usedBlock, 0xC) = 0;
    s32 attribute = (0 | isFromTail << 0xF) & ~0x7F00 | (usedBlock - usedStart & 0x7F) << 8;
    field<u16>(usedBlock, 0x2) = attribute;
    field<u16>(usedBlock, 0x2) = attribute & ~0xFF | (u8)lists->mGroupId;
    nn::fnd::ExpHeapBlock* lastUsed = lists->mLastUsed;
    field<s32>(usedBlock, 0x8) = (s32)lastUsed;
    if (lastUsed) {
        nextOfUsed = lastUsed->mNext;
        lastUsed->mNext = (nn::fnd::ExpHeapBlock*)usedBlock;
    } else {
        nextOfUsed = lists->mFirstUsed;
        lists->mFirstUsed = (nn::fnd::ExpHeapBlock*)usedBlock;
    }
    field<s32>(usedBlock, 0xC) = (s32)nextOfUsed;
    if (nextOfUsed) {
        nextOfUsed->mPrev = (nn::fnd::ExpHeapBlock*)usedBlock;
    } else {
        lists->mLastUsed = (nn::fnd::ExpHeapBlock*)usedBlock;
    }
    return memory;
}
