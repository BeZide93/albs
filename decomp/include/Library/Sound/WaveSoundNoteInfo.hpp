#pragma once

#include "Library/Sound/AdshrCurve.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class WaveSoundNoteInfo; } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::WaveSoundNoteInfo
{
public:
    u32 mWaveArchiveId; // 0
    s32 mWaveIndex; // 4
    nw::snd::internal::AdshrCurve mAdshrCurve; // 8
    u8 mOriginalKey; // D
    u8 mPan; // E
    u8 mSurroundPan; // F
    u8 mVolume; // 10
    u8 unk11[0x3];
    f32 mPitch; // 14
};
