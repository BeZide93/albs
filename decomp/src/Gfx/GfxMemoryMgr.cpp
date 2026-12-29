#include "Gfx/GfxMemoryMgrParts.hpp"

#include "Gfx/GfxMemoryMgr.hpp"
#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/VramArea.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

GfxMemoryMgr::GfxMemoryMgr()
{
    s32 bankA;
    s32 bankB;
    unk4 = 0;
    mHeapA = NULL;
    mHeapB = NULL;
    mCurrentHeapA = NULL;
    mCurrentHeapB = NULL;
    s32 sizeA = getVramSize(0x20000);
    s32 sizeB = getVramSize(0x30000);
    void* heapA = operator new(0x14);
    if (!heapA) {
        heapA = NULL;
    } else {
        field<s32>(heapA, 0x0) = 0x1F000000;
        field<s32>(heapA, 0x4) = sizeA;
        field<s32>(heapA, 0xC) = 0;
        field<s32>(heapA, 0x8) = 0x1F000000;
        s32 v4 = nn::gxlow::getVramEndAddress(0x20000);
        s32 v5 = field<s32>(heapA, 0x0);
        if ((u32)v4 >= (u32)(field<s32>(heapA, 0x4) + v5 - 1)) {
            bankA = 0;
        } else {
            if ((u32)v5 >= 0x1F300000) {
                s32 v7 = nn::gxlow::getVramEndAddress(0x30000);
                if ((u32)v7 >= (u32)(field<s32>(heapA, 0x4) + field<s32>(heapA, 0x0) - 1)) {
                    bankA = 1;
                    goto L30;
                }
            }
            bankA = 2;
        }
    L30:;
        field<u8>(heapA, 0x10) = bankA;
    }
    mHeapA = (VramHeap*)heapA;
    void* heapB = operator new(0x14);
    if (heapB) {
        field<s32>(heapB, 0x8) = 0;
        field<s32>(heapB, 0xC) = 0;
        field<s32>(heapB, 0x0) = 0x1F300000;
        field<s32>(heapB, 0x4) = sizeB;
        field<s32>(heapB, 0x8) = 0x1F300000;
        s32 v9 = nn::gxlow::getVramEndAddress(0x20000);
        s32 v10 = field<s32>(heapB, 0x0);
        if ((u32)v9 >= (u32)(field<s32>(heapB, 0x4) + v10 - 1)) {
            bankB = 0;
        } else {
            if ((u32)v10 >= 0x1F300000) {
                s32 v12 = nn::gxlow::getVramEndAddress(0x30000);
                if ((u32)v12 >= (u32)(field<s32>(heapB, 0x4) + field<s32>(heapB, 0x0) - 1)) {
                    bankB = 1;
                    goto L52;
                }
            }
            bankB = 2;
        }
    L52:;
        field<u8>(heapB, 0x10) = bankB;
    }
    mHeapB = (VramHeap*)heapB;
    mCurrentHeapA = mHeapA;
    mCurrentHeapB = (VramHeap*)heapB;
}

// Area 0x20000 is bank A, 0x30000 bank B.
s32 getVramSize(s32 area)
{
    s32 size;
    if (area == 0x20000) {
        if (nn::gxlow::isVramShared()) return 0x180000;
    } else {
        if (area != 0x30000) {
            size = 0;
            return size;
        }
        if (nn::gxlow::isVramShared()) {
            size = 0x280000;
            return size;
        }
    }
    size = 0x300000;
    return size;
}

void GfxMemoryMgr::free(s32 area, s32 aim, s32 id, s32 address)
{
    if (area != 0x10000) return;
    deleteArray((void*)address);
}

// What it's for decides the alignment.
void* GfxMemoryMgr::allocate(s32 area, s32 aim, s32 id, s32 size)
{
    VramHeap* currentHeapA;
    s32 alignment2;
    s32 position;
    s32 address = 0;
    s32 alignment = 128;
    switch (aim - 0x100) {
    case 0:
        alignment = 4;
        break;
    case 2:
        alignment = 32;
        break;
    case 3:
        alignment = 0xC0;
        break;
    case 4: case 5:
        alignment = 16;
        break;
    case 1: default:
        break;
    }
    if (area == 0x10000) {
        if (size > 0) {
            sead::Heap* heap = mHeap;
            if (!heap) heap = sead::Heap::getCurrent();
            return operator new[](size, heap, alignment);
        }
        address = 0;
    } else {
        if (area == 0x20000) {
            currentHeapA = mCurrentHeapA;
            alignment2 = alignment;
            position = currentHeapA->mPosition;
            if (position >= 0) goto L35;
        } else {
            if (area != 0x30000) return (void*)address;
            currentHeapA = mCurrentHeapB;
            alignment2 = alignment;
            position = currentHeapA->mPosition;
            if (position >= 0) goto L35;
        }
        address = (position - alignment2 + 1) / alignment * alignment2;
        goto L41;
    L35:;
        address = (position + alignment2 - 1) / alignment * alignment2;
    L41:;
        currentHeapA->mPosition = address + size;
    }
    return (void*)address;
}

GfxMemoryMgr::~GfxMemoryMgr()
{
    deleteObject(mHeapA);
    deleteObject(mHeapB);
}
