#pragma once

#include "Types.hpp"

namespace nw { namespace snd { namespace internal { namespace driver { class SoundThreadLoadRecord; } } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::driver::SoundThreadLoadRecord
{
public:
    f32 mLoad; // 0
    u8 mVoiceCount; // 4
    u8 unk5[0x3];
};
