#pragma once

#include "Library/Sound/StreamBlockInfo.hpp"
#include "Library/Sound/StreamSoundPlayer_44.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/StreamChannel.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSoundPlayerBuffer.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class AdpcmParam; } }
namespace nw { namespace snd { class StreamDataInfo; } }
namespace nw { namespace snd { namespace internal { namespace driver { class MultiVoice; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamBufferPool; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamSoundPlayer; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class StreamTrackParam; } } } }

// Plays a sound that is read from the file while it plays. The blocks go around in a ring of buffers that every channel has.
// 0x1c98 bytes, as far as is known
class nw::snd::internal::driver::StreamSoundPlayer : public nw::snd::internal::driver::BasicSoundPlayer, public nw::snd::internal::driver::StreamSoundPlayer_44
{
public:
    StreamSoundPlayer(); // 0041B1B8
    ~StreamSoundPlayer(); // 0041B208
    virtual void initialize(); // 00419C7C v08
    virtual void finalize(); // 0041B0F4 v0C
    virtual void start(); // 0041AD20 v10
    virtual void stop(); // 0041AA90 v14
    virtual void pause(bool isPaused); // 0041AB08 v18
    virtual void onUpdateFrame(); // v1C
    virtual void onBeginFrame(); // v20
    virtual s32 vf24() { return 0; } // never called: not in the game, v24
    bool loadHeader(bool isSucceeded, nn::snd::AdpcmParam** adpcmParams, u16 assignNumber); // 00419D34
    void setTrackPan(u32 trackFlags, f32 pan); // 0041A294
    void updateBuffer(); // 0041A2DC
    bool loadStreamData(bool isSucceeded, s32 blockIndex, s32 sampleCount, s32 startSample, s32 startOffset, nn::snd::AdpcmContext** adpcmContexts, s32 loopCount, bool isLastBlock); // 0041A57C
    void setTrackVolume(u32 trackFlags, f32 volume); // 0041A6E8
    void updateVoiceParams(nw::snd::internal::driver::StreamTrack* track); // 0041A728
    static void voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::StreamChannel* channel); // 0041A9D0
    void setTrackSurroundPan(u32 trackFlags, f32 pan); // 0041AA08
    void setTrackInitialVolume(u32 trackFlags, u8 volume); // 0041AA48
    void update(); // 0041AE74
    bool prepare(nw::snd::internal::driver::StreamSoundLoader* loader, u8 startOffsetType, s32 startOffset); // 0041B018
    s32 setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, u32 channelCount, u32 trackFlags, f32 pitch, nw::snd::internal::driver::StreamTrackParam* trackParams, u8 streamType, bool isLoop, s32 loopStart, s32 loopEnd, u8 mainSend, u8* fxSends); // 0041AB88
    bool readStreamDataInfo(nw::snd::StreamDataInfo* info); // 0056D5AC
    s32 getPlaySamplePosition(); // 0056D620

    nw::ut::internal::LinkListNode mPlayerCallbackLink; // 48
    bool mIsSetUp; // 50
    bool mIsPrepared; // 51
    bool mIsFinalizing; // 52
    bool mAreVoicesPaused; // 53
    bool mIsWaitingForLoad; // 54
    bool mIsLoadFinished; // 55
    bool mIsLoadDelayed; // 56
    u8 unk57[0x1];
    s32 mLoopCounter; // 58
    s32 mPrepareCounter; // 5C
    nw::snd::internal::driver::StreamSoundLoader* mLoader; // 60
    nw::snd::internal::driver::StreamBufferPool* mBufferPool; // 64
    u32 mBufferBlockCount; // 68
    u32 mLoadingBlockIndex; // 6C
    u32 mPlayingBlockIndex; // 70
    s32 mPlaySamplePosition; // 74
    u8 mStartOffsetType; // 78
    u8 unk79[0x3];
    s32 mStartOffset; // 7C
    nw::snd::internal::driver::StreamDataInfoDetail mDataInfo; // 80
    u8 mStreamType; // E8
    bool mIsLoop; // E9
    u8 unkEA[0x2];
    s32 mLoopStart; // EC
    s32 mLoopEnd; // F0
    f32 mInitialPitch; // F4
    u8 mInitialMainSend; // F8
    u8 mInitialFxSends[2]; // F9
    u8 unkFB[0x1];
    u32 mChannelCount; // FC
    u32 mTrackCount; // 100
    nw::snd::internal::driver::StreamChannel mChannels[8]; // 104
    nw::snd::internal::driver::StreamTrack mTracks[4]; // 1B04
    nw::snd::internal::driver::StreamBlockInfo mBlockInfos[32]; // 1B94
    u16 mAssignNumber; // 1C94
    u8 unk1C96[0x2];
};
