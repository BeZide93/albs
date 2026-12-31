#pragma once

#include "Types.hpp"

namespace nngx { class Buffer; }
namespace nngx { class Renderbuffer; }

// 0x10 bytes, as far as is known
class nngx::Buffer
{
public:
    s32 mId; // 0
    nngx::Renderbuffer* unk4; // 4
    s32 mData; // 8
    nngx::Buffer* mNext; // C
};
