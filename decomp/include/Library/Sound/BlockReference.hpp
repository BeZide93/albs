#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class BlockReference; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::BlockReference
{
public:
    u16 mType; // 0
    u8 unk2[0x2];
    s32 mOffset; // 4
    s32 mSize; // 8
};
