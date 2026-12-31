#pragma once

#include "Types.hpp"

namespace nngx { class Buffer; }
namespace nngx { class VertexBufferState; }

// 0x854 bytes, as far as is known
class nngx::VertexBufferState
{
public:
    nngx::Buffer* mBuffers[512]; // 0
    s32 unk800; // 800
    u8 unk804[0x8];
    nngx::Buffer* mElementBuffer; // 80C
    nngx::Buffer* mAttributeBuffers[16]; // 810
    u8 unk850[0x4];
};
