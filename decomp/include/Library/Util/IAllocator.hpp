#pragma once

#include "Types.hpp"

namespace nw { namespace os { class IAllocator; } }

// 0x4 bytes, as far as is known
class nw::os::IAllocator
{
public:
    virtual s32 vf00() = 0; // v00
    virtual s32 vf04() = 0; // v04
    virtual void* alloc(u32 size, u8 alignment) = 0; // v08
    virtual void free(void* memory) = 0; // v0C

};
