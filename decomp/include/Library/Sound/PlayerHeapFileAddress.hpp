#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PlayerHeapFileAddress; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::PlayerHeapFileAddress
{
public:
    u32 mFileId; // 0
    void* mAddress; // 4
};
