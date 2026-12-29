#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class HardwareEffectSlot; } } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::driver::HardwareEffectSlot
{
public:
    HardwareEffectSlot(); // 00418488

    void* mEffect; // 0
    bool mIsUsed; // 4
    u8 unk5[0x3];
};
