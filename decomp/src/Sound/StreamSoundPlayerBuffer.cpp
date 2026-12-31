#include "Sound/StreamSoundPlayerBuffer.hpp"

#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/SndWaveBufferStatus.hpp"
#include "Library/Sound/StreamBlockInfo.hpp"
#include "Raw.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/StreamChannel.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Types.hpp"

void nw::snd::internal::driver::StreamSoundPlayer::updateBuffer()
{
    void* bufferAddresses[9];
    if (mIsStarted && mTracks[0].mIsActive) {
        nw::snd::internal::driver::MultiVoice* voice = mChannels[0].mVoice;
        if (voice && voice->isPlaying()) {
            for (;;) {
                u32 playingBlockIndex = mPlayingBlockIndex;
                s32 waveBufferSlot = (s32)((u8*)this + playingBlockIndex * 24);
                if (field<u8>(waveBufferSlot, 0x149) != 3) break;
                ((nn::snd::WaveBuffer*)(waveBufferSlot + 0x138))->initialize();
                mLoopCounter = mBlockInfos[mPlayingBlockIndex].mLoopCount + mLoopCounter;
                for (s32 i = 0; mChannelCount > (u32)i; i++) {
                    bufferAddresses[i] = (u8*)mChannels[i].mBuffer + mDataInfo.mBlockSize * mLoadingBlockIndex;
                }
                u8 startOffsetType = mStartOffsetType;
                s32 startOffset = 0;
                if (startOffsetType == 0) {
                    startOffset = mStartOffset;
                } else if (startOffsetType == 1) {
                    s32 startOffset2 = mStartOffset;
                    s32 sampleRate = mDataInfo.mSampleRate;
                    s32 v3 = (s32)((s64)((u64)(u32)startOffset2 * (u32)sampleRate));
                    s32 v4 = startOffset2 * 0 + ((startOffset2 >> 0x1F) * sampleRate + (s32)(((s64)((u64)(u32)startOffset2 * (u32)sampleRate)) >> 32));
                    s32 v5 = (s32)(((s64)((u64)join(v3, v4) / (u64)join(0x3E8, 0))) >> 32);
                    s32 v6 = (s32)((s64)((u64)join(v3, v4) / (u64)join(0x3E8, 0)));
                    startOffset = (s32)((join(0, 0) + join(~v5, 0) + join(((u32)-1 >= (u32)v6), 0)) >> 32) != 0 ? (s32)((s64)((u64)join((s32)((s64)((u64)(u32)startOffset2 * (u32)sampleRate)), startOffset2 * 0 + ((startOffset2 >> 0x1F) * sampleRate + (s32)(((s64)((u64)(u32)startOffset2 * (u32)sampleRate)) >> 32))) / (u64)join(0x3E8, 0))) : -1;
                }
                bool isStarted = mIsStarted;
                mStartOffset = 0;
                mLoader->requestLoadData((void**)bufferAddresses, mLoadingBlockIndex, startOffset, isStarted ? 2 : 1);
                s32 nextLoadingIndex = (s32)mLoadingBlockIndex + 1;
                u32 v10 = mBufferBlockCount;
                mLoadingBlockIndex = nextLoadingIndex;
                if ((u32)nextLoadingIndex >= v10) mLoadingBlockIndex = 0;
                s32 nextPlayingIndex = (s32)mPlayingBlockIndex + 1;
                u32 v12 = mBufferBlockCount;
                mPlayingBlockIndex = nextPlayingIndex;
                if ((u32)nextPlayingIndex >= v12) mPlayingBlockIndex = 0;
            }
            if (!mIsWaitingForLoad) {
                nw::snd::internal::driver::StreamSoundLoader* loader = mLoader;
                if (!loader->mIsLoadFinished && (s32)loader->mLoadTasks.mCount != 0) {
                    u32 bufferBlockCount = mBufferBlockCount;
                    for (s32 j = 0; bufferBlockCount > (u32)j; j++) {
                        SndWaveBufferStatus status = mChannels[0].mWaveBuffers[j].mStatus;
                        if (status == cSndWaveBufferStatus_Play || status == cSndWaveBufferStatus_Wait) goto L9B;
                    }
                    mIsLoadDelayed = true;
                    mIsWaitingForLoad = true;
                    if (mAreVoicesPaused == 1) return;
                    for (s32 k = 0; mChannelCount > (u32)k; k++) {
                        nw::snd::internal::driver::MultiVoice* voice2 = mChannels[k].mVoice;
                        if (voice2) voice2->pause(true);
                    }
                    mAreVoicesPaused = true;
                    return;
                }
            }
        L9B:;
            s32 playPosition = voice->getPlayPosition();
            mPlaySamplePosition = mBlockInfos[mPlayingBlockIndex].mStartSample + playPosition;
        }
    }
}

bool nw::snd::internal::driver::StreamSoundPlayer::loadStreamData(bool isSucceeded, s32 blockIndex, s32 sampleCount, s32 startSample, s32 startOffset, nn::snd::AdpcmContext** adpcmContexts, s32 loopCount, bool isLastBlock)
{
    bool isSetUp = mIsSetUp;
    if (isSetUp) {
        if (isSucceeded) {
            if (sampleCount != 0) {
                for (s32 i = 0; mChannelCount > (u32)i; i++) {
                    s32 channelSlot = (s32)((u8*)this + i * 832);
                    s32 restSamples = sampleCount;
                    s32 dataAddress = mDataInfo.mBlockSize * blockIndex + field<s32>(channelSlot, 0x104);
                    if (startOffset != 0) {
                        restSamples = sampleCount - startOffset;
                        dataAddress += nw::snd::internal::driver::MultiVoice::frameToByte(startOffset, mDataInfo.mSampleFormat);
                    }
                    nn::snd::WaveBuffer* waveBuffer = (nn::snd::WaveBuffer*)(channelSlot + blockIndex * 0x18 + 0x138);
                    waveBuffer->initialize();
                    waveBuffer->mData = dataAddress;
                    waveBuffer->mSampleNum = restSamples;
                    waveBuffer->mAdpcmContext = adpcmContexts[i];
                    ((nw::snd::internal::driver::StreamChannel*)(channelSlot + 0x104))->appendWaveBuffer(waveBuffer, isLastBlock);
                }
            }
            nw::snd::internal::driver::StreamBlockInfo* blockInfo = &mBlockInfos[blockIndex];
            blockInfo->mStartSample = startSample;
            blockInfo->mLoopCount = loopCount;
            if (isLastBlock) mIsLoadFinished = true;
            if (!mIsPrepared) {
                s32 prepareCounter = mPrepareCounter - 1;
                mPrepareCounter = prepareCounter;
                if (prepareCounter == 0 || mIsLoadFinished) mIsPrepared = true;
            }
            return true;
        }
        mIsFinished = true;
        stop();
        isSetUp = false;
    }
    return isSetUp;
}

void nw::snd::internal::driver::StreamSoundPlayer::setTrackVolume(u32 trackFlags, f32 volume)
{
    s32 i = 0;
    while (mTrackCount > (u32)i && (s32)trackFlags != 0) {
        if ((s32)(trackFlags & 1) != 0) mTracks[i].mVolume = volume;
        i++;
        trackFlags >>= 1;
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::updateVoiceParams(nw::snd::internal::driver::StreamTrack* track)
{
    f32 fxSends[3];
    if (track->mIsActive) {
        u8 initialPan = track->mInitialPan;
        f32 pitch = mInitialPitch * mPitch;
        f32 volume = track->mVolume * ((f32)(u32)track->mInitialVolume * 0.007874016f * mVolume);
        u8 initialSurroundPan = track->mInitialSurroundPan;
        f32 surroundPan = track->mSurroundPan;
        f32 pan = track->mPan + (mPan + (f32)(initialPan <= 1 ? initialPan - 0x3F : initialPan - 64) * 0.015873017f);
        f32 surroundPan2 = mSurroundPan;
        f32 lowPassFreq = mLowPassFreq;
        s32 i = 0;
        s8 biquadFilterType = mBiquadFilterType;
        s32 biquadFilterType2 = track->mBiquadFilterType;
        u8 mainSend = track->mMainSend;
        f32 trackLowPassFreq = (f32)(u32)track->mLowPassFreq;
        u8 trackFilterValue = track->mBiquadFilterValue;
        if (biquadFilterType != -1) biquadFilterType2 = biquadFilterType;
        f32 biquadFilterValue = biquadFilterType != -1 ? mBiquadFilterValue : (f32)(u32)trackFilterValue * 0.007874016f;
        f32 x6 = (f32)(u32)mainSend * 0.007874016f - 1.0f + ((f32)(u32)mInitialMainSend * 0.007874016f - 1.0f + mMainSend);
        do {
            s32 fxSendSlot = (s32)&fxSends[i];
            field<f32>(fxSendSlot, 0x0) = 0.0f;
            f32 fxSend2 = getFxSend((u8)i);
            s32 v3 = (s32)((u8*)this + i);
            s32 v4 = (s32)((u8*)track + i);
            f32 x7 = fxSend2 + field<f32>(fxSendSlot, 0x0);
            i++;
            field<f32>(fxSendSlot, 0x0) = x7;
            f32 x8 = x7 + (f32)(u32)field<u8>(v3, 0xF9) * 0.007874016f;
            field<f32>(fxSendSlot, 0x0) = x8;
            field<f32>(fxSendSlot, 0x0) = x8 + (f32)(u32)field<u8>(v4, 0x11) * 0.007874016f;
        } while (i < 2);
        for (s32 j = 0; track->mChannelCount > j; j++) {
            nw::snd::internal::driver::MultiVoice* voice = track->mChannels[j]->mVoice;
            if (voice) {
                voice->setVolume(volume);
                voice->setPitch(pitch);
                voice->setLowPassFreq(lowPassFreq + trackLowPassFreq * 0.015625f);
                voice->setBiquadFilter(biquadFilterType2, biquadFilterValue);
                voice->setMainSend(x6);
                for (s32 k = 0; k < 2; k++) {
                    voice->setFxSend((u8)k, fxSends[k]);
                }
                u8 channelCount = track->mChannelCount;
                if (channelCount == 1) {
                    voice->setPan(pan);
                } else if (channelCount == 2) {
                    f32 voicePan = pan;
                    if (j == 0) {
                        voicePan -= 1.0f;
                    } else if (j == 1) {
                        voicePan += 1.0f;
                    }
                    voice->setPan(voicePan);
                }
                voice->setSurroundPan(surroundPan2 + (initialSurroundPan > 0x3F ? surroundPan + (f32)(u32)(initialSurroundPan + 1) * 0.015625f : surroundPan + (f32)(u32)initialSurroundPan * 0.015873017f));
            }
        }
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::StreamChannel* channel)
{
    s32 v = 0;
    if (status != v) v = 1;
    if (status == v) {
        voice->free();
        channel->mVoice = NULL;
        return;
    }
    if (status == 2 || status == 3) channel->mVoice = NULL;
}

void nw::snd::internal::driver::StreamSoundPlayer::setTrackSurroundPan(u32 trackFlags, f32 pan)
{
    s32 i = 0;
    while (mTrackCount > (u32)i && (s32)trackFlags != 0) {
        if ((s32)(trackFlags & 1) != 0) mTracks[i].mSurroundPan = pan;
        i++;
        trackFlags >>= 1;
    }
}

void nw::snd::internal::driver::StreamSoundPlayer::setTrackInitialVolume(u32 trackFlags, u8 volume)
{
    s32 i = 0;
    while (mTrackCount > (u32)i && (s32)trackFlags != 0) {
        if ((s32)(trackFlags & 1) != 0) mTracks[i].mInitialVolume = volume;
        i++;
        trackFlags >>= 1;
    }
}
