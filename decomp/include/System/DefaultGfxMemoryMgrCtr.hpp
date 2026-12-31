#pragma once

#include "Library/GxMemoryArea.hpp"
#include "Library/GxMemoryUse.hpp"
#include "Types.hpp"

namespace sead { class DefaultGfxMemoryMgrCtr; }
namespace sead { class Heap; }

// Main memory comes from the heap; VRAM is only ever given out from the start on and never comes back.
// 0x24 bytes
class sead::DefaultGfxMemoryMgrCtr
{
public:
    DefaultGfxMemoryMgrCtr(sead::Heap* a1); // 00499738
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 allocate(GxMemoryArea area, GxMemoryUse use, s32 id, s32 size); // 004995A4 v08
    virtual void free(GxMemoryArea area, GxMemoryUse use, s32 id, s32 address); // 00499590 v0C

    bool mIsInitializing; // 4
    u8 unk5[0x3];
    sead::Heap* mHeap; // 8
    s32 mVramAAddress; // C
    s32 mVramBAddress; // 10
    s32 mVramAEnd; // 14
    s32 mVramBEnd; // 18
    s32 mVertexBufferSize; // 1C
    s32 mTextureSize; // 20
};
