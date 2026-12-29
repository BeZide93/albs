#pragma once

#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class PlayerInfoRecord; } } }

// 0xc bytes, as far as is known
class nw::snd::internal::PlayerInfoRecord
{
public:
    u32 getHeapSize(); // 0056AED8

    s32 mPlayableSoundCount; // 0
    nw::snd::internal::BitFlag mOptions; // 4
    u8 unk8[0x4];
};
