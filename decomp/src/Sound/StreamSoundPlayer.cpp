#include "Sound/StreamBufferPool.hpp"

#include "Library/Sound/StreamSoundPlayer_44.hpp"
#include "Raw.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/StreamChannel.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Sound/StreamSoundPlayerBuffer.hpp"
#include "Sound/StreamTrackData.hpp"
#include "Sound/TaskManager.hpp"
#include "Sound/WaveInfo.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamBufferPool::free(void* block)
{
    s32 blockIndex = (u32)(s32)((u8*)block + -(s32)mBuffer) / mBlockSize;
    s32 usedFlagSlot = (s32)((u8*)this + ((u32)blockIndex >> 3));
    field<u8>(usedFlagSlot, 0x14) = field<u8>(usedFlagSlot, 0x14) & ~lsl(1, blockIndex & 7);
    mAllocCount--;
}

void* nw::snd::internal::driver::StreamBufferPool::alloc()
{
    s32 freeFlag;
    s32 bitIndex;
    u32 blockCount = mBlockCount;
    if ((s32)blockCount > mAllocCount) {
        s32 flagCount = (s32)blockCount + 7 & ~7;
        s32 byteIndex = 0;
        s32 flagByteCount = (s32)(flagCount + ((u32)(flagCount >> 0x1F) >> 0x1D)) >> 3;
        if (flagByteCount > 0) {
            for (;;) {
                u8 usedFlags = field<u8>(this, byteIndex + 0x14);
                if (usedFlags != 0xFF) {
                    freeFlag = 1;
                    bitIndex = 0;
                    while ((usedFlags & freeFlag) != 0) {
                        bitIndex++;
                        freeFlag = (u32)(freeFlag << 0x19) >> 0x18;
                        if (bitIndex >= 8) goto L1A;
                    }
                    field<u8>(this, byteIndex + 0x14) = freeFlag | field<u8>(this, byteIndex + 0x14);
                    mAllocCount++;
                    return (u8*)mBuffer + mBlockSize * (bitIndex + (byteIndex << 3));
                }
            L1A:;
                byteIndex++;
                if (byteIndex >= flagByteCount) return NULL;
            }
            field<u8>(this, byteIndex + 0x14) = freeFlag | field<u8>(this, byteIndex + 0x14);
            mAllocCount++;
            return (u8*)mBuffer + mBlockSize * (bitIndex + (byteIndex << 3));
        }
    }
    return NULL;
}

void nw::snd::internal::driver::StreamSoundPlayer::initialize()
{
    nw::snd::internal::driver::BasicSoundPlayer::initialize();
    mIsSetUp = false;
    mIsPrepared = false;
    mAreVoicesPaused = false;
    mIsWaitingForLoad = false;
    mIsLoadFinished = false;
    mIsFinalizing = false;
    mLoopCounter = 0;
    mInitialPitch = 1.0f;
    mInitialMainSend = 0x7F;
    mInitialFxSends[0] = 0;
    s32 trackIndex = 0;
    mInitialFxSends[1] = 0;
    do {
        s32 v3 = trackIndex * 9;
        trackIndex++;
        s32 trackSlot = (s32)((u8*)this + v3 * 4 + 0x1B04);
        field<u8>(trackSlot, 0x0) = 0;
        field<u8>(trackSlot, 0xC) = 0;
        field<u8>(trackSlot, 0xD) = 0x7F;
        field<u8>(trackSlot, 0xE) = 64;
        field<f32>(trackSlot, 0x18) = 1.0f;
        field<f32>(trackSlot, 0x1C) = 0.0f;
        field<f32>(trackSlot, 0x20) = 0.0f;
    } while ((u32)trackIndex < 4);
    s32 channelIndex = 0;
    do {
        s32 v5 = channelIndex * 0xD;
        channelIndex++;
        s32 channelSlot = (s32)((u8*)this + v5 * 64);
        field<s32>(channelSlot, 0x104) = 0;
        field<s32>(channelSlot, 0x134) = 0;
    } while ((u32)channelIndex < 8);
}

void nw::snd::internal::driver::StreamSoundPlayer::stop()
{
    nw::snd::internal::driver::StreamSoundLoader* loader = mLoader;
    nw::snd::internal::TaskManager::getInstance()->cancelTaskById((s32)loader);
    for (s32 i = 0; mChannelCount > (u32)i; i++) {
        nw::snd::internal::driver::MultiVoice* voice = mChannels[i].mVoice;
        if (voice) voice->stop();
    }
    if (mIsStarted) {
        nw::snd::internal::driver::SoundThread::getInstance()->unregisterUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::StreamSoundPlayer_44&)*this));
        mIsStarted = false;
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::pause(bool isPaused)
{
    mIsPaused = isPaused;
    if (isPaused) mIsWaitingForLoad = true;
    bool isWaitingForLoad = mIsWaitingForLoad;
    s32 shouldPause = isPaused ? 1 : 0;
    bool areVoicesPaused = mAreVoicesPaused;
    if (isWaitingForLoad) shouldPause = 1;
    if (areVoicesPaused != shouldPause) {
        for (s32 i = 0; mChannelCount > (u32)i; i++) {
            nw::snd::internal::driver::MultiVoice* voice = mChannels[i].mVoice;
            if (voice) voice->pause(shouldPause);
        }
        mAreVoicesPaused = shouldPause;
    }
}

s32 nw::snd::internal::driver::StreamSoundPlayer::setup(nw::snd::internal::driver::StreamBufferPool* bufferPool, u32 channelCount, u32 trackFlags, f32 pitch, nw::snd::internal::driver::StreamTrackParam* trackParams, u8 streamType, bool isLoop, s32 loopStart, s32 loopEnd, u8 mainSend, u8* fxSends)
{
    s32 v;
    s32 result;
    s32 channelIndex;
    void* buffer;
    s32 v10;
    s32 trackIndex;
    s32 paramOffset;
    s32 trackParam;
    s32 freedIndex;
    s32 channelSlot;
L0_0:;
    if (channelCount > 8) goto LB_1;
    goto LC;
LB_1:;
    channelCount = 8;
LC:;
    mChannelCount = channelCount;
    mStreamType = streamType;
    mIsLoop = isLoop;
    mLoopStart = loopStart;
    mLoopEnd = loopEnd;
    mInitialPitch = pitch;
    mInitialMainSend = mainSend;
    mInitialFxSends[0] = *fxSends;
    mInitialFxSends[1] = fxSends[1];
    s32 i = 0;
    if ((s32)trackFlags == 0) goto L27;
L1B:;
    if ((s32)(trackFlags & 1) == 0) goto L24;
L1D:;
    if ((u32)i >= 4) goto L27;
L1F:;
    mTracks[i].mIsActive = true;
L24:;
    v = trackFlags & 1;
    trackFlags >>= 1;
    i++;
    if ((s32)trackFlags != 0) goto L1B_240;
    goto L27;
L1B_240:;
    if ((s32)(trackFlags & 1) == 0) goto L24;
    goto L1D;
L27:;
    if ((u32)i > 4) goto L29_1;
    goto L2A;
L29_1:;
    i = 4;
L2A:;
    mTrackCount = i;
    if (i == 0) goto L2C_1;
    goto L2E;
L2C_1:;
    result = 2;
    goto L52;
L2E:;
    mBufferPool = bufferPool;
    channelIndex = 0;
    if ((s32)mChannelCount == 0) goto L40;
L33:;
    buffer = mBufferPool->alloc();
    if (!buffer) goto L53;
    goto L38;
L53:;
    freedIndex = 0;
    if (channelIndex == 0) goto L61;
L57:;
    channelSlot = (s32)((u8*)this + freedIndex * 832);
    mBufferPool->free((void*)field<s32>(channelSlot, 0x104));
    freedIndex++;
    field<s32>(channelSlot, 0x104) = 0;
    if ((u32)channelIndex > (u32)freedIndex) goto L57;
L61:;
    nw::snd::internal::driver::BasicSoundPlayer::finalize();
    unk10 = 1;
    return 1;
L38:;
    v10 = channelIndex * 0xD;
    channelIndex++;
    field<s32>(this, v10 * 64 + 0x104) = (s32)buffer;
    if (mChannelCount > (u32)channelIndex) goto L33;
L40:;
    trackIndex = 0;
L41:;
    paramOffset = trackIndex * 0xD;
    trackIndex++;
    field<s32>(this, paramOffset + 0xB4) = field<s32>(trackParams, paramOffset);
    trackParam = (s32)((u8*)this + paramOffset + 0xB4);
    field<s32>(trackParam, 0x4) = field<s32>(trackParams, paramOffset + 0x4);
    field<s32>(trackParam, 0x8) = field<s32>(trackParams, paramOffset + 0x8);
    field<u8>(trackParam, 0xC) = trackParams->mChannelIndices[paramOffset + 1];
    if ((u32)trackIndex < 4) goto L41;
L50:;
    result = 0;
    mIsSetUp = true;
L52:;
    return result;
}

void nw::snd::internal::driver::StreamSoundPlayer::start()
{
    nw::snd::internal::WaveInfo waveInfo;
    if (!mIsStarted) {
        for (s32 i = 0; mTrackCount > (u32)i; i++) {
            nw::snd::internal::driver::StreamTrack* track = &mTracks[i];
            if (track->mIsActive) {
                waveInfo.mSampleFormat = mDataInfo.mSampleFormat;
                waveInfo.mChannelCount = track->mChannelCount;
                waveInfo.mSampleRate = mDataInfo.mSampleRate;
                for (s32 j = 0; track->mChannelCount > j; j++) {
                    nw::snd::internal::driver::StreamChannel* channel = track->mChannels[j];
                    if (channel) {
                        nw::snd::internal::driver::MultiVoice* voice = channel->mVoice;
                        if (voice) {
                            voice->setFormat(&waveInfo);
                            voice->start();
                        }
                    }
                }
            }
        }
        s32 shouldPause = 0;
        bool isWaitingForLoad = mIsWaitingForLoad;
        if (mIsPaused) shouldPause = 1;
        bool areVoicesPaused = mAreVoicesPaused;
        if (isWaitingForLoad) shouldPause = 1;
        if (areVoicesPaused != shouldPause) {
            for (s32 k = 0; mChannelCount > (u32)k; k++) {
                nw::snd::internal::driver::MultiVoice* voice2 = mChannels[k].mVoice;
                if (voice2) voice2->pause(shouldPause);
            }
            mAreVoicesPaused = shouldPause;
        }
        nw::snd::internal::driver::SoundThread::getInstance()->registerUpdateCallback((nw::snd::internal::driver::SoundThreadPlayerCallback*)&((nw::snd::internal::driver::StreamSoundPlayer_44&)*this));
        mIsStarted = true;
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::finalize()
{
    if (!mIsSetUp) return;
    mIsFinalizing = true;
    for (s32 bufferIndex = 0; mChannelCount > (u32)bufferIndex; bufferIndex++) {
        s32 bufferSlot = (s32)((u8*)this + bufferIndex * 832);
        void* buffer = (void*)field<s32>(bufferSlot, 0x104);
        if (buffer) {
            mBufferPool->free(buffer);
            field<s32>(bufferSlot, 0x104) = 0;
        }
    }
    for (s32 i = 0; mChannelCount > (u32)i; i++) {
        s32 voiceSlot = (s32)((u8*)this + i * 832);
        nw::snd::internal::driver::MultiVoice* voice = (nw::snd::internal::driver::MultiVoice*)field<s32>(voiceSlot, 0x134);
        if (voice) {
            voice->free();
            field<s32>(voiceSlot, 0x134) = 0;
        }
    }
    mBufferPool = NULL;
    mIsActive = false;
    mIsSetUp = false;
    nw::snd::internal::driver::BasicSoundPlayer::finalize();
}

nw::snd::internal::driver::StreamSoundPlayer::StreamSoundPlayer() : mChannelCount(0), mTrackCount(0)
{
    mPlayerCallbackLink.mNext = NULL;
    mPlayerCallbackLink.mPrev = NULL;
}

nw::snd::internal::driver::StreamSoundPlayer::~StreamSoundPlayer()
{
    if (mIsSetUp) {
        mIsFinalizing = true;
        for (s32 bufferIndex = 0; mChannelCount > (u32)bufferIndex; bufferIndex++) {
            s32 bufferSlot = (s32)((u8*)this + bufferIndex * 832);
            void* buffer = (void*)field<s32>(bufferSlot, 0x104);
            if (buffer) {
                mBufferPool->free(buffer);
                field<s32>(bufferSlot, 0x104) = 0;
            }
        }
        for (s32 i = 0; mChannelCount > (u32)i; i++) {
            s32 voiceSlot = (s32)((u8*)this + i * 832);
            nw::snd::internal::driver::MultiVoice* voice = (nw::snd::internal::driver::MultiVoice*)field<s32>(voiceSlot, 0x134);
            if (voice) {
                voice->free();
                field<s32>(voiceSlot, 0x134) = 0;
            }
        }
        mBufferPool = NULL;
        mIsActive = false;
        mIsSetUp = false;
        nw::snd::internal::driver::BasicSoundPlayer::finalize();
    }
}
