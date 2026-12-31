#include "Heap/VramHeapSet.hpp"

#include "Gfx/GfxMemoryMgr.hpp"
#include "Gfx/VramBank.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/VramArea.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// Makes new pairs of heaps from what is left of the current ones, up to this index.
void VramHeapSet::push(s32 index)
{
    VramHeapPair* r10;
    s32 r8;
    s32 bankA;
    s32 bankB;
    s32 index3;
    VramHeapSet* vramHeapSet = this;
    if (mIndex < index && index != 0) {
        do {
            s32 oldIndex = vramHeapSet->mIndex;
            VramHeapPair* oldPair = &vramHeapSet->mPairs[safeIndex(oldIndex, 7)];
            if ((u32)(oldIndex + 1) < 7) r10 = &vramHeapSet->mPairs[oldIndex + 1];
            vramHeapSet->mIndex = oldIndex + 1;
            VramHeap* heapA = oldPair->mHeapA;
            if ((u32)(oldIndex + 1) >= 7) r10 = &vramHeapSet->mPairs[0];
            heapA->mMark = heapA->mPosition;
            VramHeap* heapB = oldPair->mHeapB;
            heapB->mMark = heapB->mPosition;
            VramHeap* oldHeapA = oldPair->mHeapA;
            s32 position = oldHeapA->mPosition;
            s32 startA = position < 0 ? (position - 0x7F) / 128 << 7 : (position + 0x7F) / 128 << 7;
            VramHeap* oldHeapB = oldPair->mHeapB;
            s32 endA = oldHeapA->mSize + oldHeapA->mStart;
            if ((u32)startA < (u32)endA) r8 = endA - startA;
            s32 position2 = oldHeapB->mPosition;
            if ((u32)startA >= (u32)endA) r8 = 0;
            s32 startB = position2 < 0 ? (position2 - 0x7F) / 128 << 7 : (position2 + 0x7F) / 128 << 7;
            s32 endB = oldHeapB->mSize + oldHeapB->mStart;
            s32 restB = (u32)startB >= (u32)endB ? 0 : endB - startB;
            if (r8 > 0) {
                VramHeap* heapA3 = r10->mHeapA;
                s32 newStartA = position < 0 ? (position - 0x7F) / 128 << 7 : (position + 0x7F) / 128 << 7;
                oldHeapA->mPosition = newStartA + r8;
                heapA3->mStart = newStartA;
                if (newStartA != 0) {
                    heapA3->mMark = 0;
                    heapA3->mPosition = newStartA;
                    heapA3->mSize = r8;
                    if ((u32)heapA3->mStart >= 0x1F000000) {
                        s32 v7 = nn::gxlow::getVramEndAddress(0x20000);
                        if ((u32)v7 >= (u32)(heapA3->mStart + heapA3->mSize - 1)) {
                            bankA = 0;
                            goto L6D;
                        }
                    }
                    if ((u32)heapA3->mStart >= 0x1F300000) {
                        s32 v9 = nn::gxlow::getVramEndAddress(0x30000);
                        if ((u32)(heapA3->mStart + heapA3->mSize - 1) <= (u32)v9) {
                            bankA = 1;
                            goto L6D;
                        }
                    }
                }
                bankA = 2;
            L6D:;
                heapA3->mBank = (VramBank)bankA;
            }
            VramHeap* heapB3 = oldPair->mHeapB;
            if (restB > 0) {
                s32 position3 = heapB3->mPosition;
                VramHeap* heapB4 = r10->mHeapB;
                s32 newStartB = position3 < 0 ? (position3 - 0x7F) / 128 << 7 : (position3 + 0x7F) / 128 << 7;
                heapB3->mPosition = newStartB + restB;
                heapB4->mStart = newStartB;
                if (newStartB != 0) {
                    heapB4->mMark = 0;
                    heapB4->mPosition = newStartB;
                    heapB4->mSize = restB;
                    if ((u32)heapB4->mStart >= 0x1F000000) {
                        s32 v11 = nn::gxlow::getVramEndAddress(0x20000);
                        if ((u32)v11 >= (u32)(heapB4->mStart + heapB4->mSize - 1)) {
                            bankB = 0;
                            goto LA0;
                        }
                    }
                    if ((u32)heapB4->mStart >= 0x1F300000) {
                        s32 v13 = nn::gxlow::getVramEndAddress(0x30000);
                        if ((u32)(heapB4->mStart + heapB4->mSize - 1) <= (u32)v13) {
                            bankB = 1;
                            goto LA0;
                        }
                    }
                }
                bankB = 2;
            LA0:;
                heapB4->mBank = (VramBank)bankB;
            }
            index3 = vramHeapSet->mIndex;
        } while (index3 < index);
        GfxMemoryMgr* sGfxMemoryMgr2 = sGfxMemoryMgr;
        sGfxMemoryMgr2->mCurrentHeapA = vramHeapSet->mPairs[safeIndex(index3, 7)].mHeapA;
        s32 index4 = vramHeapSet->mIndex;
        if ((u32)index4 < 7) vramHeapSet = (VramHeapSet*)&vramHeapSet->mPairs[index4];
        sGfxMemoryMgr2->mCurrentHeapB = vramHeapSet->mPairs[0].mHeapB;
    }
}

// Frees the pair with this index and goes back to the one before it.
void VramHeapSet::pop(s32 index)
{
    VramHeapSet* self = this;
    if (index <= self->mIndex && index != 0) {
        VramHeapPair* pair = &self->mPairs[safeIndex(index, 7)];
        VramHeap* heapA = pair->mHeapA;
        (f32&)heapA->mPosition = flt(heapA->mStart);
        heapA->mMark = 0;
        VramHeap* heapB = pair->mHeapB;
        heapB->mPosition = heapB->mStart;
        heapB->mMark = 0;
        VramHeapPair* previousPair = &self->mPairs[safeIndex(index - 1, 7)];
        self->mIndex = index - 1;
        VramHeap* previousHeapA = previousPair->mHeapA;
        s32 markA = previousHeapA->mMark;
        if (markA != 0) {
            previousHeapA->mPosition = markA;
            previousHeapA->mMark = 0;
        }
        VramHeap* previousHeapB = previousPair->mHeapB;
        s32 markB = previousHeapB->mMark;
        if (markB != 0) {
            previousHeapB->mPosition = markB;
            previousHeapB->mMark = 0;
        }
        GfxMemoryMgr* sGfxMemoryMgr2 = sGfxMemoryMgr;
        s32 index2 = self->mIndex;
        sGfxMemoryMgr2->mCurrentHeapA = self->mPairs[safeIndex(index2, 7)].mHeapA;
        s32 index3 = self->mIndex;
        if ((u32)index3 < 7) self = (VramHeapSet*)&self->mPairs[index3];
        sGfxMemoryMgr2->mCurrentHeapB = self->mPairs[0].mHeapB;
    }
}
