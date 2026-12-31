#pragma once

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/Sound/BlockReference.hpp"
#include "Sound/MultiVoiceWaveBuffer.hpp"
#include "Sound/SoundTask.hpp"
#include "Types.hpp"

struct S_00413124__0;
struct S_00413124__0_0;
struct S_00413124__14;
struct S_00413124__14_0;
struct S_00413124__18;
struct S_0056C80C;
namespace nw { namespace snd { namespace internal { class AdpcmChannelInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamChannelInfoRecord; } } }
namespace nw { namespace snd { namespace internal { class StreamChannelInfoTable; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundFileHeader; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundFileInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundFileInfoBlock; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundFileReader; } } }
namespace nw { namespace snd { namespace internal { class StreamSoundTrackInfo; } } }
namespace nw { namespace snd { namespace internal { class StreamTrackInfoTable; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamAdpcmInfo; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamDecoder; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamHeaderLoadTask; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamHeaderLoadedCommand; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundLoader; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer; } } } }

// 0x44 bytes, as far as is known
struct S_00413124__0_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x38 bytes, as far as is known
class nw::snd::internal::StreamSoundFileHeader
{
public:
    s32 getInfoBlockSize(); // 0056AAD4
    s32 getDataBlockOffset(); // 0056AB0C
    s32 getInfoBlockOffset(); // 0056AB4C
    s32 getSeekBlockOffset(); // 0056AB84

    u32 mSignature; // 0
    u8 unk4[0x4];
    u32 mVersion; // 8
    u8 unkC[0x8];
    nw::snd::internal::BlockReference mBlocks[3]; // 14
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamSoundTrackInfo
{
public:
    u8 mVolume; // 0
    u8 mPan; // 1
    u8 mSurroundPan; // 2
    u8 mSurroundMode; // 3
    u8 mChannelCount; // 4
    u8 mChannelIndices[2]; // 5
    u8 unk7[0x1];
};

// 0x30 bytes, as far as is known
struct S_00413124__18
{
    u8 unk0; // 0
    u8 unk1[0x3];
    s32 unk4; // 4
    u8 unk8; // 8
    u8 unk9[0x3];
    s32 unkC; // C
    u8 unk10[0x8];
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
};

// 0x44 bytes, as far as is known
struct S_00413124__14_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x3c bytes, as far as is known
class nw::snd::internal::driver::StreamHeaderLoadedCommand
{
public:
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5[0x7];
    s32 unkC; // C
    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 10
    bool mIsSucceeded; // 14
    u8 unk15[0x3];
    nw::snd::internal::driver::StreamAdpcmInfo* mAdpcmInfos[8]; // 18
    u16 mAssignNumber; // 38
    u8 unk3A[0x2];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamTrackInfoTable
{
public:
    void* getTrackInfo(s32 index); // 0056AC2C

    u32 mCount; // 0
    u8 unk4[0x4];
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamChannelInfoTable
{
public:
    nw::snd::internal::StreamChannelInfoRecord* getChannelInfo(s32 index); // 0056AC60

    u32 mCount; // 0
    u8 unk4[0x4];
};

// Reads the header of a CSTM file.
// 0x8 bytes, as far as is known
class nw::snd::internal::StreamSoundFileReader
{
public:
    StreamSoundFileReader(); // 00413384
    void initialize(void* file); // 00413320
    void finalize(); // 00413374
    bool isValidFileHeader(void* file); // 0056C830
    bool readStreamSoundInfo(nw::snd::internal::StreamSoundFileInfo* info); // 0056C860
    bool readTrackInfo(nw::snd::internal::StreamSoundTrackInfo* info, s32 index); // 0056C890
    bool isTrackInfoAvailable(); // 0056C934
    bool readAdpcmInfo(nw::snd::internal::AdpcmChannelInfo* info, nn::snd::AdpcmContext* loopContext, s32 channel); // 0056C954

    nw::snd::internal::StreamSoundFileHeader* mFile; // 0
    nw::snd::internal::StreamSoundFileInfoBlock* mInfoBlock; // 4
};

// 0x8 bytes, as far as is known
struct S_0056C80C
{
    s32 unk0; // 0
    u16 unk4; // 4
    u8 unk6[0x2];
};

// 0x4 bytes, as far as is known
struct S_00413124__0
{
    S_00413124__0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00413124__14
{
    S_00413124__14_0* unk0; // 0
};

// 0x8 bytes, as far as is known
class nw::snd::internal::StreamChannelInfoRecord
{
public:
    void* getAdpcmInfo(); // 0056ABC4

    u16 mAdpcmInfoType; // 0
    u8 unk2[0x2];
    s32 mAdpcmInfoOffset; // 4
};

// 0x18 bytes, as far as is known
class nw::snd::internal::StreamSoundFileInfoBlock
{
public:
    nw::snd::internal::StreamTrackInfoTable* getTrackInfoTable(); // 0056ABDC
    nw::snd::internal::StreamSoundFileInfo* getStreamSoundInfo(); // 0056ABF8
    nw::snd::internal::StreamChannelInfoTable* getChannelInfoTable(); // 0056AC10

    u16 mStreamInfoType; // 0
    u8 unk2[0x2];
    s32 mStreamInfoOffset; // 4
    u16 mTrackTableType; // 8
    u8 unkA[0x2];
    s32 mTrackTableOffset; // C
    u16 mChannelTableType; // 10
    u8 unk12[0x2];
    s32 mChannelTableOffset; // 14
};

// 0x28 bytes, as far as is known
class nw::snd::internal::AdpcmChannelInfo
{
public:
    nn::snd::AdpcmParam mParam; // 0
    nn::snd::AdpcmContext mContext; // 20
    u8 unk26[0x2];
};

// 0x38 bytes, as far as is known
class nw::snd::internal::StreamSoundFileInfo
{
public:
    u8 mEncoding; // 0
    u8 mIsLoop; // 1
    u8 mChannelCount; // 2
    u8 unk3[0x1];
    u32 mSampleRate; // 4
    u32 mLoopStart; // 8
    u32 mSampleCount; // C
    u32 mBlockCount; // 10
    u32 mBlockSize; // 14
    u32 mBlockSampleCount; // 18
    u32 mLastBlockSize; // 1C
    u32 mLastBlockSampleCount; // 20
    u32 mLastBlockPaddedSize; // 24
    u32 mSeekEntrySize; // 28
    u32 mSeekIntervalSampleCount; // 2C
    u32 mSamplesType; // 30
    s32 mSamplesOffset; // 34
};

// Reads the start of a stream's file and tells the player what is in it.
// 0x20 bytes, as far as is known
class nw::snd::internal::driver::StreamHeaderLoadTask : public nw::snd::internal::Task
{
public:
    virtual void execute(); // 00416158 v08

    nw::snd::internal::driver::StreamSoundLoader* mLoader; // 1C
};

namespace nw { namespace snd { namespace internal { u8 getSampleFormat(u8 encoding); } } } // 0041077C

extern nw::snd::internal::driver::StreamDecoder* sStreamDecoder;
extern u8 sStreamLoadBuffer[16384];
