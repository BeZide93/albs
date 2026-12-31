#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class InternalFileInfo; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::InternalFileInfo
{
public:
    u8 unk0[0x4];
    s32 mOffset; // 4
    u32 mSize; // 8
};
