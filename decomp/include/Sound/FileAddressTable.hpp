#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class FileAddressTable; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::FileAddressTable
{
public:
    u32 mCount; // 0
    void* mAddresses[1]; // 4
};
