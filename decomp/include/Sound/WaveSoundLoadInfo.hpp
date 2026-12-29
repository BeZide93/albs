#pragma once

#include "Library/Sound/AdshrCurve.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class SoundArchive; } }
namespace nw { namespace snd { class SoundDataManager; } }
namespace nw { namespace snd { namespace internal { class WaveSoundDataRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundNoteRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundParamRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveSoundPlayParam; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class WaveSoundLoadInfo; } } } }

// 0x18 bytes, as far as is known
class nw::snd::internal::driver::WaveSoundLoadInfo
{
public:
    nw::snd::SoundArchive* mSoundArchive; // 0
    nw::snd::SoundDataManager* mSoundDataManager; // 4
    nw::snd::SoundPlayer* mSoundPlayer; // 8
    nw::snd::internal::LoadItemInfo mWaveSoundFile; // C
    s32 mIndex; // 14
};

// 0x4 bytes, as far as is known
class nw::snd::internal::WaveSoundParamRecord
{
public:
    u8 getLowPassFreq(); // 0056A338
    void getSends(u8* mainSend, u8* fxSends, s32 count); // 0056A35C
    nw::snd::internal::AdshrCurve* getAdshrCurve(); // 0056A448
    u8 getBiquadFilterType(); // 0056A480
    u8 getBiquadFilterValue(); // 0056A4A8
    s8 getSurroundPan(); // 0056A4D0
    u8 getPan(); // 0056A4F8
    f32 getPitch(); // 0056A51C

    nw::snd::internal::BitFlag mOptions; // 0
};

// 0x14 bytes, as far as is known
class nw::snd::internal::WaveSoundPlayParam
{
public:
    f32 mPitch; // 0
    nw::snd::internal::AdshrCurve mAdshrCurve; // 4
    u8 mPan; // 9
    u8 mSurroundPan; // A
    u8 mMainSend; // B
    u8 mFxSends[2]; // C
    u8 mLowPassFreq; // E
    u8 mBiquadFilterType; // F
    u8 mBiquadFilterValue; // 10
    u8 unk11[0x3];
};

// 0x18 bytes, as far as is known
class nw::snd::internal::WaveSoundDataRecord
{
public:
    nw::snd::internal::WaveSoundParamRecord* getParam(); // 0056A32C
    nw::snd::internal::WaveSoundNoteRecord* getNote(s32 index); // 0056A2F0

    u8 unk0[0x4];
    s32 mParamOffset; // 4
    u8 unk8[0xc];
    s32 mNoteTableOffset; // 14
};
