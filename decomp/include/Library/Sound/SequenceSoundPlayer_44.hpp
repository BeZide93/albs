#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class SequenceSoundPlayer_44; } } } }

// 0xc bytes, as far as is known
class nw::snd::internal::driver::SequenceSoundPlayer_44
{
public:
    virtual void sf00_44() {} // v00
    virtual void sf04_44() {} // v04
    virtual void invalidateData(void* start, void* end) = 0; // v08

    u8 unk4[0x8];
};
