#pragma once

#include "Library/Sound/AdshrCurve.hpp"
#include "Library/Sound/WaveChannelInfo.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class BankFileReader; } } }
namespace nw { namespace snd { namespace internal { class BankInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class BankInstrument; } } }
namespace nw { namespace snd { namespace internal { class BankKeyRegion; } } }
namespace nw { namespace snd { namespace internal { class BankVelocityRegion; } } }
namespace nw { namespace snd { namespace internal { class InfoTable; } } }
namespace nw { namespace snd { namespace internal { class VelocityRegionInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveArchiveFileReader; } } }
namespace nw { namespace snd { namespace internal { class WaveChannelRecord; } } }
namespace nw { namespace snd { namespace internal { class WaveIdTable; } } }
namespace nw { namespace snd { namespace internal { class WaveInfo; } } }
namespace nw { namespace snd { namespace internal { class WaveInfoBlock; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Bank; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class NoteOnInfo; } } } }

// 0x74 bytes, as far as is known
class nw::snd::internal::WaveInfo
{
public:
    u8 mSampleFormat; // 0
    bool mIsLoop; // 1
    u8 unk2[0x2];
    s32 mChannelCount; // 4
    s32 mSampleRate; // 8
    s32 mLoopStartFrame; // C
    s32 mLoopEndFrame; // 10
    nw::snd::internal::WaveChannelInfo mChannels[2]; // 14
};

// 0x10 bytes, as far as is known
class nw::snd::internal::WaveChannelRecord
{
public:
    void* getAdpcmInfo(); // 0056F230
    void* getSampleAddress(void* dataBlock); // 0056F23C

    u8 unk0[0x4];
    s32 mSamplesOffset; // 4
    u8 unk8[0x4];
    s32 mAdpcmInfoOffset; // C
};

// 0x18 bytes, as far as is known
class nw::snd::internal::VelocityRegionInfo
{
public:
    u32 mWaveArchiveId; // 0
    u32 mWaveIndex; // 4
    f32 mPitch; // 8
    nw::snd::internal::AdshrCurve mAdshrCurve; // C
    u8 mOriginalKey; // 11
    u8 mVolume; // 12
    u8 mPan; // 13
    bool mIsIgnoreNoteOff; // 14
    u8 mKeyGroup; // 15
    u8 mInterpolationType; // 16
    u8 unk17[0x1];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::BankInstrument
{
public:
    nw::snd::internal::BankKeyRegion* getKeyRegion(s32 key); // 0056ED08

    u16 mDivisionType; // 0
    u8 unk2[0x2];
    s32 mDivisionOffset; // 4
};

// 0x8 bytes, as far as is known
class nw::snd::internal::BankVelocityRegion
{
public:
    s32 getKeyGroup(); // 0056EE18
    void* getAdshrCurve(); // 0056EE44
    s32 getOriginalKey(); // 0056EE80
    bool isIgnoreNoteOff(); // 0056EEA8
    void* getRegionParameter(); // 0056EED4
    s32 getInterpolationType(); // 0056EEEC
    s32 getPan(); // 0056EF18
    f32 getPitch(); // 0056EF40
    s32 getVolume(); // 0056EFB4

    s32 mWaveIdIndex; // 0
    nw::snd::internal::BitFlag mOptions; // 4
};

// 0x8 bytes, as far as is known
class nw::snd::internal::BankKeyRegion
{
public:
    nw::snd::internal::BankVelocityRegion* getVelocityRegion(s32 velocity); // 0056EFDC

    u16 mDivisionType; // 0
    u8 unk2[0x2];
    s32 mDivisionOffset; // 4
};

// 0x20 bytes, as far as is known
class nw::snd::internal::WaveInfoBlock
{
public:
    nw::snd::internal::WaveChannelRecord* getChannelInfo(s32 index); // 0056F248

    u8 mEncoding; // 0
    bool mIsLoop; // 1
    u8 unk2[0x2];
    s32 mSampleRate; // 4
    s32 mLoopStartFrame; // 8
    s32 mLoopEndFrame; // C
    u8 unk10[0x4];
    s32 mChannelCount; // 14
    u8 unk18[0x4];
    s32 unk1C; // 1C
};

// Has nothing in it; only its function is needed.
// 0x4 bytes, as far as is known
class nw::snd::internal::driver::Bank
{
public:
    nw::snd::internal::driver::Channel* noteOn(nw::snd::internal::BankFileReader* bankReader, nw::snd::internal::WaveArchiveFileReader* waveArchiveReader, nw::snd::internal::driver::NoteOnInfo* info); // 0056D6B0

    nw::snd::internal::driver::NoteOnInfo* unk0; // 0
};

// 0x20 bytes, as far as is known
class nw::snd::internal::driver::NoteOnInfo
{
public:
    s32 mProgramNo; // 0
    s32 mKey; // 4
    s32 mVelocity; // 8
    s32 mLength; // C
    s32 mInitPan; // 10
    s32 mPriority; // 14
    s32 mCallback; // 18
    void* mCallbackArg; // 1C
};

// A bank: instruments, which are divided by key, then by velocity; each of the pieces has a wave.
// 0x10 bytes, as far as is known
class nw::snd::internal::BankInfoBlock
{
public:
    nw::snd::internal::BankInstrument* getInstrument(s32 programNo); // 0056EDBC
    nw::snd::internal::WaveIdTable* getWaveIdTable(); // 0056EE00
    nw::snd::internal::InfoTable* getInstrumentTable(); // 0056EE0C

    u8 unk0[0x4];
    s32 mWaveIdTableOffset; // 4
    u8 unk8[0x4];
    s32 mInstrumentTableOffset; // C
};

extern nw::snd::internal::AdshrCurve sDefaultVelocityRegionAdshrCurve;
