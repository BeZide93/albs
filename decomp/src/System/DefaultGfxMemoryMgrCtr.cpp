#include "Heap/Heap.hpp"
#include "Layout/LayoutAllocator.hpp"
#include "Library/GxLowVram.hpp"
#include "Library/GxMemoryArea.hpp"
#include "Library/GxMemoryUse.hpp"
#include "Library/VramArea.hpp"
#include "System/DefaultGfxMemoryMgrCtr.hpp"
#include "Types.hpp"

void sead::DefaultGfxMemoryMgrCtr::free(GxMemoryArea area, GxMemoryUse use, s32 id, s32 address)
{
    if (area != cGxMemoryArea_Main) return;
    deleteObject((void*)address);
}

s32 sead::DefaultGfxMemoryMgrCtr::allocate(GxMemoryArea area, GxMemoryUse use, s32 id, s32 size)
{
    s32 alignment = 128;
    switch (use - 0x100) {
    case 0:
        alignment = 4;
        break;
    case 2: case 4: case 5:
        alignment = 16;
        break;
    case 3:
        alignment = 0xC0;
        break;
    case 1: default:
        break;
    }
    if (use - 0x100 == 1) {
        if (area == cGxMemoryArea_Main) return (s32)operator new[](size, mHeap, alignment);
        mTextureSize += size;
    } else if (use - 0x101 == 1) {
        if (area == cGxMemoryArea_Main) return (s32)operator new[](size, mHeap, alignment);
        mVertexBufferSize += size;
    }
    s32 address = 0;
    if (area != cGxMemoryArea_Main) {
        if (area == cGxMemoryArea_VramA) {
            s32 vramAAddress = mVramAAddress;
            address = vramAAddress < 0 ? (vramAAddress - alignment + 1) / alignment * alignment : (vramAAddress + alignment - 1) / alignment * alignment;
            s32 vramAEnd = mVramAEnd;
            s32 v4 = -(((u32)(address + size) >= (u32)vramAEnd) ^ 1);
            s32 v5 = address + size - vramAEnd;
            if (-v4 - ((0 >= (u32)v5) ^ 1) >= 0) {
                mVramAAddress = address + size;
                return address;
            }
        } else {
            if (area != cGxMemoryArea_VramB) return address;
            s32 vramBAddress = mVramBAddress;
            address = vramBAddress < 0 ? (vramBAddress - alignment + 1) / alignment * alignment : (vramBAddress + alignment - 1) / alignment * alignment;
            s32 vramBEnd = mVramBEnd;
            s32 v6 = -(((u32)(address + size) >= (u32)vramBEnd) ^ 1);
            s32 v7 = address + size - vramBEnd;
            if (-v6 - ((0 >= (u32)v7) ^ 1) >= 0) {
                mVramBAddress = address + size;
                return address;
            }
        }
        address = 0;
        return address;
    }
    return (s32)operator new[](size, mHeap, alignment);
}

sead::DefaultGfxMemoryMgrCtr::DefaultGfxMemoryMgrCtr(sead::Heap* a1)
{
    mIsInitializing = false;
    mVramAAddress = 0;
    mHeap = a1;
    mVramBAddress = 0;
    mVertexBufferSize = 0;
    mTextureSize = 0;
    mVramAAddress = nn::gxlow::getVramStartAddress(0x20000);
    mVramBAddress = nn::gxlow::getVramStartAddress(0x30000);
    mVramAEnd = nn::gxlow::getVramEndAddress(0x20000);
    mVramBEnd = nn::gxlow::getVramEndAddress(0x30000);
}
