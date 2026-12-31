#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/Sound/StreamAdpcmInfo.hpp"
#include "Library/Sound/StreamTrackInfo.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundTask.hpp"
#include "Sound/StreamHeaderLoadTask.hpp"
#include "Types.hpp"

struct S_00413250_0;
struct S_00413250_0_0;
struct S_00413250_10;
struct S_00413250_14;
struct S_00413250_14_0;
struct S_00416204_;
struct S_00416204_48;
struct S_004169CC_14;
struct S_004169CC_14_0;
struct S_004169CC_18;
namespace nw { namespace snd { namespace internal { class ArchiveFileStream; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamDataInfoDetail; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamDataLoadTask; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamDataLoadedCommand; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundLoader; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer; } } } }

// 0x44 bytes, as far as is known
struct S_00413250_0_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x50 bytes, as far as is known
class nw::snd::internal::driver::StreamDataLoadedCommand
{
public:
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5[0x7];
    s32 unkC; // C
    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 10
    bool mIsSucceeded; // 14
    u8 unk15[0x3];
    s32 mBlockIndex; // 18
    s32 mStartSample; // 1C
    s32 mSampleCount; // 20
    nn::snd::AdpcmContext* mAdpcmContexts[8]; // 24
    s32 mStartOffset; // 44
    s32 mLoopCount; // 48
    bool mIsLastBlock; // 4C
    u8 unk4D[0x3];
};

// 0x68 bytes, as far as is known
class nw::snd::internal::driver::StreamDataInfoDetail
{
public:
    u8 mSampleFormat; // 0
    u8 unk1[0x3];
    s32 mSampleRate; // 4
    bool mIsLoop; // 8
    u8 unk9[0x3];
    s32 mLoopStart; // C
    f32 mPitch; // 10
    u8 mMainSend; // 14
    u8 mFxSends[2]; // 15
    u8 unk17[0x1];
    s32 mSampleCount; // 18
    s32 mBlockSampleCount; // 1C
    s32 mBlockSize; // 20
    s32 mLastBlockSize; // 24
    s32 mLastBlockSampleCount; // 28
    u32 mChannelCount; // 2C
    u32 mTrackCount; // 30
    nw::snd::internal::driver::StreamTrackInfo mTrackInfos[4]; // 34
};

// 0x4 bytes, as far as is known
struct S_00416204_48
{
    u8 unk0[0x4];
};

// 0x44 bytes, as far as is known
struct S_00413250_14_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x53 bytes, as far as is known
struct S_00413250_10
{
    u8 unk0[0x52];
    u8 unk52; // 52
};

// 0x8 bytes, as far as is known
struct S_00416204_
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x44 bytes, as far as is known
struct S_004169CC_14_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x2c bytes, as far as is known
struct S_004169CC_18
{
    u8 unk0[0x8];
    u8 unk8; // 8
    u8 unk9[0x3];
    s32 unkC; // C
    u8 unk10[0x8];
    s32 unk18; // 18
    s32 unk1C; // 1C
    u8 unk20[0x8];
    s32 unk28; // 28
};

// Fills one block of a stream's ring buffer.
// 0x50 bytes, as far as is known
class nw::snd::internal::driver::StreamDataLoadTask : public nw::snd::internal::Task
{
public:
    StreamDataLoadTask(); // 0041612C
    ~StreamDataLoadTask(); // 004137D0
    virtual void execute(); // 00416044 v08

    void* mBuffers[8]; // 1C
    s32 mBlockIndex; // 3C
    s32 mStartOffset; // 40
    nw::snd::internal::driver::StreamSoundLoader* mLoader; // 44
    nw::ut::internal::LinkListNode mLoaderLink; // 48
};

// Gets a stream's samples out of its file, block by block; everything that reads runs in the task thread.
// 0xc34 bytes, as far as is known
class nw::snd::internal::driver::StreamSoundLoader
{
public:
    StreamSoundLoader(); // 00416E34
    ~StreamSoundLoader(); // 00416EAC
    void initialize(); // 004157F4
    void waitFinalize(); // 00415EB4
    void cancelRequest(); // 004161EC
    bool loadFileHeader(void* buffer, u32 size); // 00413124
    void finalizeReader(); // 0041336C
    bool loadHeader(nw::snd::internal::driver::StreamHeaderLoadedCommand* command); // 00415838
    bool loadDecoderHeader(nw::snd::internal::driver::StreamHeaderLoadedCommand* command); // 00415C34
    bool loadData(nw::snd::internal::driver::StreamDataLoadedCommand* command, void** buffers, s32 blockIndex, s32 startOffset); // 00416204
    bool loadDecoderData(nw::snd::internal::driver::StreamDataLoadedCommand* command, void** buffers, s32 blockIndex, s32 startOffset); // 004169CC
    bool readSeekInfo(u16* history1, u16* history2, s32 blockIndex, s32 channelCount); // 00413250
    bool readStreamSoundInfo(nw::snd::internal::StreamSoundFileInfo* info); // 0056C7C4
    u32 getFileChannelCount(); // 0056C7E8
    bool readAdpcmInfo(nw::snd::internal::AdpcmChannelInfo* info, nn::snd::AdpcmContext* loopContext, s32 channel); // 0056C80C
    void requestLoadData(void** bufferAddresses, u32 blockIndex, s32 startOffset, s32 priority); // 00415F4C

    nw::snd::internal::ArchiveFileStream* mHeaderStream; // 0
    nw::snd::internal::StreamSoundFileReader mReader; // 4
    s32 mSeekBlockOffset; // C
    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 10
    nw::snd::internal::ArchiveFileStream* mFileStream; // 14
    nw::snd::internal::driver::StreamDataInfoDetail* mDataInfo; // 18
    u8 mStreamType; // 1C
    u8 unk1D[0x3];
    u32 mChannelCount; // 20
    bool mIsLoop; // 24
    u8 unk25[0x3];
    s32 mLoopStart; // 28
    s32 mLoopEnd; // 2C
    f32 mPitch; // 30
    u8 mMainSend; // 34
    u8 mFxSends[2]; // 35
    u8 unk37[0x1];
    u16 mAssignNumber; // 38
    u8 unk3A[0x2];
    u32 mLoadingBlockIndex; // 3C
    u32 mLastBlockIndex; // 40
    u32 mLoopStartBlockIndex; // 44
    s32 mSamplesFilePosition; // 48
    s32 mLoopStartFilePosition; // 4C
    s32 mLoopStartBlockOffset; // 50
    bool mIsLoopJumped; // 54
    bool mIsLoadFinished; // 55
    u8 unk56[0x2];
    s32 mRegionIndex; // 58
    u32 mSamplePosition; // 5C
    u32 mRegionStart; // 60
    u32 mRegionEnd; // 64
    nw::snd::internal::driver::StreamHeaderLoadTask mHeaderLoadTask; // 68
    nw::ut::internal::LinkListImpl mLoadTasks; // 88
    nw::snd::internal::PoolImpl mLoadTaskPool; // 94
    nw::snd::internal::driver::StreamDataLoadTask mDataLoadTasks[32]; // 98
    u8 mSampleFormat; // A98
    u8 unkA99[0x1];
    nw::snd::internal::driver::StreamAdpcmInfo mAdpcmInfos[8]; // A9A
    nn::snd::AdpcmContext mAdpcmContexts[8]; // BFA
    u8 unkC2A[0x2];
    void* mRegionCallback; // C2C
    void* mRegionCallbackArg; // C30
};

// 0x4 bytes, as far as is known
struct S_00413250_0
{
    S_00413250_0_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00413250_14
{
    S_00413250_14_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004169CC_14
{
    S_004169CC_14_0* unk0; // 0
};
