#pragma once

#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class AdshrCurve; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundNoteRecord; } } }

// How one wave of a wave sound is played; what the file leaves out has a default.
// 0x8 bytes, as far as is known
class nw::snd::internal::WaveSoundNoteRecord
{
public:
    nw::snd::internal::AdshrCurve* getAdshrCurve(); // 0056A58C
    u8 getOriginalKey(); // 0056A5C8
    u8 getSurroundPan(); // 0056A5F0
    u8 getPan(); // 0056A61C
    f32 getPitch(); // 0056A644
    u8 getVolume(); // 0056A6B8

    s32 mWaveIdIndex; // 0
    nw::snd::internal::BitFlag mOptions; // 4
};
