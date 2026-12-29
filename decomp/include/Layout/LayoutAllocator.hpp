#pragma once

#include "Library/Util/IAllocator.hpp"
#include "Types.hpp"

class LayoutAllocator;

// Gives nw::lyt memory from the current heap of the game.
// 0x4 bytes, as far as is known
class LayoutAllocator : public nw::os::IAllocator
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual void* alloc(u32 size, u8 alignment); // 0058FAA0 v08
    virtual void free(void* memory); // 00503BDC v0C

};

void deleteObject(void* memory); // 0058FA5C
