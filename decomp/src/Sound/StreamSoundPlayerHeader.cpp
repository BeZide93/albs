#include "Sound/StreamSoundPlayerHeader.hpp"

#include "Raw.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/MultiVoiceWaveBuffer.hpp"
#include "Sound/StreamBufferPool.hpp"
#include "Sound/StreamChannel.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Types.hpp"

bool nw::snd::internal::driver::StreamSoundPlayer::loadHeader(bool isSucceeded, nn::snd::AdpcmParam** adpcmParams, u16 assignNumber)
{
    void* bufferAddresses[9];
    u32 v22;
    bool isSetUp = mIsSetUp;
    if (isSetUp) {
        if (mAssignNumber == assignNumber) {
            if (!isSucceeded) {
                mIsFinished = true;
                stop();
                isSetUp = false;
                return isSetUp;
            }
            for (s32 i = 0; mTrackCount > (u32)i; i++) {
                s32 paramRecord = (s32)((u8*)this + i * 13);
                s32 trackRecord = (s32)((u8*)this + i * 36);
                field<u8>(trackRecord, 0x1B11) = field<u8>(paramRecord, 0xB4);
                field<u8>(trackRecord, 0x1B12) = field<u8>(paramRecord, 0xB5);
                field<u8>(0x1B11 | 0x1B11 >> 0xB, trackRecord) = field<u8>(paramRecord, 0xB6);
                field<u8>(trackRecord, 0x1B14) = field<u8>(paramRecord, 0xB8);
                s32 v5 = 0x1B14 | 0x1B14 >> 0xC;
                field<u8>(v5, trackRecord) = field<u8>(paramRecord, 0xB9);
                field<u8>(v5, trackRecord + 0x1) = field<u8>(paramRecord, 0xBA);
                s32 v6 = v5 + 1 | v5 + 1 >> 0xB;
                field<u8>(v6, trackRecord) = field<u8>(paramRecord, 0xBB);
                field<u8>(v6, trackRecord + 0x1) = field<u8>(paramRecord, 0xBC);
                field<u8>(v6, trackRecord + 0x2) = field<u8>(paramRecord, 0xBD);
                field<u8>(v6, trackRecord + 0x3) = field<u8>(paramRecord, 0xB7);
                field<u8>(v6, trackRecord - 0x7) = field<u8>(paramRecord, 0xBE);
                s32 channelNo = field<u8>(paramRecord, 0xBE);
                if (channelNo != 0) {
                    channelNo &= 1;
                    if (channelNo == 1) {
                        u8 v8 = field<u8>(paramRecord, 0xBF);
                        field<s32>(trackRecord, 0x1B08) = (s32)&mChannels[v8];
                    }
                }
                while (field<u8>(paramRecord, 0xBE) > channelNo) {
                    s32 v9 = paramRecord + channelNo + 0xB4;
                    s32 v10 = trackRecord + (channelNo << 2);
                    u8 v11 = field<u8>(v9, 0xB);
                    field<s32>(v10, 0x1B08) = (s32)&mChannels[v11];
                    u8 v12 = field<u8>(v9, 0xC);
                    channelNo += 2;
                    field<s32>(v10, 0x1B0C) = (s32)&mChannels[v12];
                }
            }
            s32 blockSize = mDataInfo.mBlockSize;
            u32 bufferSize = mBufferPool->mBlockSize;
            if ((u32)blockSize <= 0x2000) {
                s32 blockCount = bufferSize / (u32)blockSize;
                mBufferBlockCount = blockCount;
                if ((u32)blockCount >= 4) {
                    if ((u32)blockCount > 32) blockCount = 32;
                    mBufferBlockCount = blockCount;
                    mLoadingBlockIndex = 0;
                    mPlayingBlockIndex = 0;
                    mPlaySamplePosition = 0;
                    if (1 != 0) {
                        s32 j = 0;
                        mPrepareCounter = 0;
                        if (blockCount != 0) {
                            do {
                                for (s32 k = 0; mChannelCount > (u32)k; k++) {
                                    bufferAddresses[k] = (u8*)mChannels[k].mBuffer + mDataInfo.mBlockSize * mLoadingBlockIndex;
                                }
                                u8 startOffsetType = mStartOffsetType;
                                s32 startOffset = 0;
                                if (startOffsetType == 0) {
                                    startOffset = mStartOffset;
                                } else if (startOffsetType == 1) {
                                    s32 startOffset2 = mStartOffset;
                                    s32 sampleRate = mDataInfo.mSampleRate;
                                    s32 v14 = (s32)((s64)((u64)(u32)startOffset2 * (u32)sampleRate));
                                    s32 v15 = startOffset2 * 0 + ((startOffset2 >> 0x1F) * sampleRate + (s32)(((s64)((u64)(u32)startOffset2 * (u32)sampleRate)) >> 32));
                                    s32 v16 = (s32)(((s64)((u64)join(v14, v15) / (u64)join(0x3E8, 0))) >> 32);
                                    s32 v17 = (s32)((s64)((u64)join(v14, v15) / (u64)join(0x3E8, 0)));
                                    startOffset = (s32)((join(0, 0) + join(~v16, 0) + join(((u32)-1 >= (u32)v17), 0)) >> 32) != 0 ? (s32)((s64)((u64)join((s32)((s64)((u64)(u32)startOffset2 * (u32)sampleRate)), startOffset2 * 0 + ((startOffset2 >> 0x1F) * sampleRate + (s32)(((s64)((u64)(u32)startOffset2 * (u32)sampleRate)) >> 32))) / (u64)join(0x3E8, 0))) : -1;
                                }
                                bool isStarted = mIsStarted;
                                mStartOffset = 0;
                                mLoader->requestLoadData((void**)bufferAddresses, mLoadingBlockIndex, startOffset, isStarted ? 2 : 1);
                                j++;
                                s32 v20 = (s32)mLoadingBlockIndex + 1;
                                u32 v21 = mBufferBlockCount;
                                mLoadingBlockIndex = v20;
                                if ((u32)v20 >= v21) mLoadingBlockIndex = 0;
                                v22 = mBufferBlockCount;
                                mPrepareCounter++;
                            } while (v22 > (u32)j);
                        }
                        s32 m = 0;
                        if ((s32)mChannelCount != 0) {
                            for (;;) {
                                nw::snd::internal::driver::StreamChannel* channel = &mChannels[m];
                                nw::snd::internal::driver::MultiVoice* voice = nw::snd::internal::driver::MultiVoiceManager::getInstance()->alloc(1, 0x7FFF, (s32)&nw::snd::internal::driver::StreamSoundPlayer::voiceCallback, (s32)channel);
                                if (!voice) break;
                                channel->mVoice = voice;
                                m++;
                                if (mChannelCount <= (u32)m) goto LE1;
                            }
                            for (s32 n = 0; (u32)n < (u32)m; n++) {
                                s32 voiceSlot = (s32)((u8*)this + n * 832);
                                nw::snd::internal::driver::MultiVoice* allocatedVoice = (nw::snd::internal::driver::MultiVoice*)field<s32>(voiceSlot, 0x134);
                                if (allocatedVoice) {
                                    allocatedVoice->free();
                                    field<s32>(voiceSlot, 0x134) = 0;
                                }
                            }
                            s32 freedIndex = 0;
                            if ((s32)mChannelCount == 0) return false;
                            for (;;) {
                                s32 bufferSlot = (s32)((u8*)this + freedIndex * 832);
                                void* buffer = (void*)field<s32>(bufferSlot, 0x104);
                                if (buffer) {
                                    mBufferPool->free(buffer);
                                    field<s32>(bufferSlot, 0x104) = 0;
                                }
                                freedIndex++;
                                if (mChannelCount <= (u32)freedIndex) return false;
                            }
                        }
                    LE1:;
                        for (s32 trackNo = 0; mTrackCount > (u32)trackNo; trackNo++) {
                            s32 trackSlot = (s32)((u8*)this + trackNo * 36);
                            for (s32 trackChannel = 0; field<u8>(trackSlot, 0x1B10) > trackChannel; trackChannel++) {
                                u8 v34 = field<u8>(trackSlot, 0x1B1A);
                                nw::snd::internal::driver::MultiVoice* trackVoice = (nw::snd::internal::driver::MultiVoice*)field<s32>(field<s32>(trackSlot, trackChannel * 4 + 0x1B08), 0x30);
                                if (v34 == 0) {
                                    trackVoice->setFrontBypass(false);
                                    trackVoice->setSurroundPreprocessed(false);
                                } else if (v34 == 1) {
                                    trackVoice->setFrontBypass(true);
                                    trackVoice->setSurroundPreprocessed(false);
                                } else if (v34 == 2) {
                                    trackVoice->setFrontBypass(false);
                                    trackVoice->setSurroundPreprocessed(true);
                                }
                            }
                        }
                        for (s32 channelIndex = 0; mChannelCount > (u32)channelIndex; channelIndex++) {
                            nn::snd::AdpcmParam* adpcmParam = adpcmParams[channelIndex];
                            if (adpcmParam) mChannels[channelIndex].mVoice->setAdpcmParam(0, adpcmParam);
                        }
                        return true;
                    }
                }
            }
        }
        return false;
    }
    return isSetUp;
}

void nw::snd::internal::driver::StreamSoundPlayer::setTrackPan(u32 trackFlags, f32 pan)
{
    s32 i = 0;
    while (mTrackCount > (u32)i && (s32)trackFlags != 0) {
        if ((s32)(trackFlags & 1) != 0) mTracks[i].mPan = pan;
        i++;
        trackFlags >>= 1;
    }
}
