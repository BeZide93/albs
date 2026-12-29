#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { namespace internal { class LoadItemInfo; } } }
namespace nw { namespace snd { namespace internal { class PanInfo; } } }
namespace nw { namespace snd { namespace internal { class SoundArchiveLoader; } } }

// 0x4 bytes, as far as is known
class nw::snd::internal::PanInfo
{
public:
    u8 mCurve; // 0
    bool mIsCenterZero; // 1
    bool mIsZeroClamp; // 2
    bool mIsFrontBypass; // 3
};

namespace nw { namespace snd { namespace internal { namespace Util { s32 calcRandom(); } } } } // 004137E4
namespace nw { namespace snd { namespace internal { namespace Util { s32 calcLowPassFreq(f32 scale); } } } } // 00413810
namespace nw { namespace snd { namespace internal { namespace Util { f32 calcPanRatio(f32 pan, nw::snd::internal::PanInfo* panInfo); } } } } // 004138A8
namespace nw { namespace snd { namespace internal { namespace Util { f32 calcPitchRatio(s32 pitch); } } } } // 004139B0
namespace nw { namespace snd { namespace internal { namespace Util { f32 calcVolumeRatio(f32 decibels); } } } } // 00413ADC
namespace nw { namespace snd { namespace internal { namespace Util { s32 getByteBySample(s32 sampleCount, s32 format); } } } } // 00413B34
namespace nw { namespace snd { namespace internal { namespace Util { f32 calcSurroundPanRatio(f32 surroundPan, nw::snd::internal::PanInfo* panInfo); } } } } // 00413BA4
namespace nw { namespace snd { namespace internal { s32 findBankWaveArchive(nw::snd::internal::LoadItemInfo* outWaveArchive, bool* outIsLoadIndividual, void* bankFile, nw::snd::SoundArchive* soundArchive, nw::snd::internal::SoundArchiveLoader* loader); } } } // 00413C2C
namespace nw { namespace snd { namespace internal { void* findWaveSoundWaveFile(void* waveSoundFile, s32 waveSoundIndex, nw::snd::SoundArchive* soundArchive, nw::snd::internal::SoundArchiveLoader* loader); } } } // 00413D54
