#include "Library/SndDspInterfaceVoice.hpp"

#include "Library/DspSession.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/SndDspInterface.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/SndSoftwareDelay.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/Sound/DspConfig.hpp"
#include "Library/Sound/DspVoiceConfig.hpp"
#include "Menu/MenuMgrPinRecord.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

bool nn::snd::DspInterface::clearVoiceQueue(s32 voice)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mDirtyFlags |= 16;
        isLoaded = true;
    }
    return isLoaded;
}

bool nn::snd::DspInterface::queueVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, s32 slot)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 data = buffer->mData;
        s32 sampleNum = buffer->mSampleNum;
        u16 id = buffer->mId;
        if ((u32)(data + (s32)(s32)0xEC000000) < 0x8000000) {
            s32 dataEnd = data;
            s32 side = mFrameId & 1;
            nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
            s32 format = (u16)field<s32>(config, 0xB4);
            if ((format & 0xC) == 0) {
                if ((format & 3) == 1) dataEnd = data + sampleNum;
                if ((format & 3) == 2) dataEnd = dataEnd + (sampleNum << 1);
            }
            if (1 == (s32)((u32)(format << 0x1C) >> 0x1E)) {
                if ((format & 3) == 1) dataEnd = dataEnd + (sampleNum << 1);
                if ((format & 3) == 2) dataEnd = dataEnd + (sampleNum << 2);
            }
            if (2 == (s32)((u32)(format << 0x1C) >> 0x1E) && (format & 3) == 1) {
                s32 v5 = (s32)((join(0, sampleNum + 0xD) + (s64)(s32)(s32)0x92492493 * (sampleNum + 0xD)) >> 32);
                dataEnd = dataEnd + ((v5 >> 3) - (v5 >> 0x1F)) * 8;
            }
            if ((u32)dataEnd > 0x14000000 && (u32)dataEnd <= 0x1C000000) {
                s32 queueEntry = (s32)((u8*)config + slot * 20 + 0x4);
                field<u16>(queueEntry, 0x58) = id;
                field<s32>(queueEntry, 0x48) = ror(data + 0xC000000, 16);
                field<s32>(queueEntry, 0x4C) = ror(sampleNum, 16);
                nn::snd::AdpcmContext* adpcmContext = buffer->mAdpcmContext;
                if (!adpcmContext) {
                    field<u16>(queueEntry, 0x56) &= ~0xFF;
                } else {
                    copySixBytes((void*)(queueEntry + 0x50), adpcmContext);
                    field<u8>(queueEntry, 0x56) = 1;
                }
                config->mQueueDirtyFlags |= lsl(1, slot);
                field<u8>(queueEntry, 0x57) = buffer->mIsLoop;
                config->mDirtyFlags |= 0x80000;
                return true;
            }
        }
        isLoaded = false;
    }
    return isLoaded;
}

bool nn::snd::DspInterface::setVoiceFilterFlags(s32 voice, u16 flags)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mFilterFlags = flags;
        config->mDirtyFlags |= 0x400000;
        isLoaded = true;
    }
    return isLoaded;
}

// Only while the DSP is still at this wave: its length and whether it loops may change.
bool nn::snd::DspInterface::updateVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        u16 id = buffer->mId;
        u16 readSide = mReadSide;
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        if (mVoiceStatuses[readSide][voice]->mCurrentBufferId == id) {
            config->mBufferId = id;
            config->mBufferFlags = config->mBufferFlags & ~2 | 2 & buffer->mIsLoop << 1;
            config->mSampleNum = ror(buffer->mSampleNum, 16);
            config->mDirtyFlags |= 8;
        }
        isLoaded = true;
    }
    return isLoaded;
}

bool nn::snd::DspInterface::setVoiceLowPass(s32 voice, u16 b0, u16 a1)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mLowPassCoefs[0] = b0;
        config->mLowPassCoefs[1] = a1;
        config->mDirtyFlags |= 0x800000;
        isLoaded = true;
    }
    return isLoaded;
}

bool nn::snd::DspInterface::setVoiceBiquad(s32 voice, s32 b0, u16 b1, u16 b2, u16 a1, u16 a2)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mBiquadCoefs[0] = a2;
        config->mBiquadCoefs[1] = a1;
        config->mBiquadCoefs[2] = b2;
        config->mBiquadCoefs[3] = b1;
        config->mBiquadCoefs[4] = b0;
        config->mDirtyFlags |= 0x1000000;
        isLoaded = true;
    }
    return isLoaded;
}

bool nn::snd::DspInterface::setSurroundSpeakerPosition(u16 position)
{
    bool isDone = nn::dsp::isComponentLoaded();
    if (isDone) {
        if (position != 0 && position != 1) {
            isDone = false;
        } else {
            nn::snd::DspConfig* config = mConfigs[mWriteSide];
            config->mSpeakerPosition = position;
            config->mDirtyFlags |= 0x40000000;
            isDone = true;
        }
    }
    return isDone;
}

void nn::snd::DspInterface::resetVoice(s32 voice)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mDirtyFlags |= 0x20000000;
        isLoaded = true;
    }
}

void nn::snd::DspInterface::finalize(bool isSleep)
{
    s32 message[4];
    s32 v12;
    s32 v16;
    field<u16>(message, 0x0) = isSleep ? 3 : 1;
    nn::dsp::writePipe(2, message, 4);
    for (;;) {
        field<u16>(message, 0x4) = 0;
        nn::dsp::isRecvDataReady(0, (u8*)((s32)message + 8));
        if (field<u8>(message, 0x8) != 0) nn::dsp::recvData(0, (u16*)((s32)message + 4));
        if (field<u16>(message, 0x4) == 1) break;
        nn::os::sleepThread(0x4A95C0, 0);
    }
    if (isSleep) memcpy(&mSavedStatus, mStatuses[0], 0x1080);
    mLock.enter();
    mIsInitialized = false;
    s32 interruptEvent = mInterruptEvent;
    if (interruptEvent != 0) {
        s32 interruptResult = ::svc<0x23, 0x1>(v12, interruptEvent);
        mInterruptEvent = 0;
    }
    nn::dsp::registerInterruptEvent(mInterruptEvent, 2, 2);
    s32 semaphoreResult = ::svc<0x23, 0x1>(v16, mSemaphoreEvent);
    mSemaphoreEvent = 0;
    mLock.leave();
    mLock.mLockCount = -1;
}

// Returns false after the time given, a 64-bit number of nanoseconds; the first argument only fills the register in front of it.
bool nn::snd::DspInterface::waitForSync(s32 unused, s32 timeoutLow, s32 timeoutHigh)
{
    s32 v4;
    s32 isSignaled;
    s32 v9;
    mLock.enter();
    s32 waitResult = ::svc<0x24, 0xd>(v4, mInterruptEvent, timeoutLow, timeoutHigh);
    if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailure(waitResult);
    if ((s32)(s32)0xFF800000 != waitResult << 0x16) {
        isSignaled = 1;
        s32 clearResult = ::svc<0x19, 0x1>(v9, mInterruptEvent);
        if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailure(clearResult);
        mFrameCount++;
    } else {
        isSignaled = 0;
    }
    mLock.leave();
    return isSignaled;
}

void nn::snd::DspInterface::waitForSync()
{
    s32 v4;
    s32 v8;
    mLock.enter();
    s32 waitResult = ::svc<0x24, 0xd>(v4, mInterruptEvent, -1, -1);
    if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailure(waitResult);
    s32 clearResult = ::svc<0x19, 0x1>(v8, mInterruptEvent);
    if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailure(clearResult);
    mFrameCount++;
    mLock.leave();
}

// Refuses waves that do not lie entirely in the memory that the DSP can read.
bool nn::snd::DspInterface::setVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, u16 format)
{
    s32 bufferFlags;
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 data = buffer->mData;
        s32 sampleNum = buffer->mSampleNum;
        u16 id = buffer->mId;
        if ((u32)(data + (s32)(s32)0xEC000000) < 0x8000000) {
            s32 dataEnd = data;
            if (((u16)format & 0xC) == 0) {
                s32 v3 = (u16)format & 3;
                if (v3 == 1) dataEnd = data + sampleNum;
                if (v3 == 2) dataEnd = dataEnd + (sampleNum << 1);
            }
            s32 v4 = (u16)format << 0x1C;
            if (1 == (s32)((u32)v4 >> 0x1E)) {
                s32 v5 = (u16)format & 3;
                if (v5 == 1) dataEnd = dataEnd + (sampleNum << 1);
                if (v5 == 2) dataEnd = dataEnd + (sampleNum << 2);
            }
            s32 v6 = 2;
            s32 v7 = (u32)v4 >> 0x1E;
            if (v6 == v7) {
                v6 = (u16)format & 3;
                v7 = 1;
            }
            if (v6 == v7) {
                s32 v8 = (s32)((join(0, sampleNum + 0xD) + (s64)(s32)(s32)0x92492493 * (sampleNum + 0xD)) >> 32);
                dataEnd = dataEnd + ((v8 >> 3) - (v8 >> 0x1F)) * 8;
            }
            if ((u32)dataEnd > 0x14000000 && (u32)dataEnd <= 0x1C000000) {
                s32 side = mFrameId & 1;
                nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
                config->mBufferId = id;
                config->mSampleNum = ror(sampleNum, 16);
                config->mAddress = ror(data + 0xC000000, 16);
                config->mFormat = format;
                config->mBufferFlags = config->mBufferFlags & ~2 | 2 & buffer->mIsLoop << 1;
                if (2 == (s32)((u32)((u16)format << 0x1C) >> 0x1E)) {
                    nn::snd::AdpcmContext* adpcmContext = buffer->mAdpcmContext;
                    if (adpcmContext) {
                        s32 v10 = (s32)&config->mAdpcmContext;
                        s32 v11 = (s32)adpcmContext;
                        s32 i = 1;
                        config->mAdpcmContext.mPredictorScale = adpcmContext->mPredictorScale;
                        do {
                            i--;
                            field<u16>(v10, 0x2) = field<u16>(v11, 0x2);
                            u16 v12 = field<u16>(v11, 0x4);
                            v11 += 4;
                            field<u16>(v10, 0x4) = v12;
                            v10 += 4;
                        } while (i != 0);
                        if (buffer->mAdpcmContext) {
                            bufferFlags = config->mBufferFlags | 1;
                            goto L65;
                        }
                    }
                    bufferFlags = config->mBufferFlags & ~1;
                L65:;
                    config->mBufferFlags = bufferFlags;
                }
                config->mDirtyFlags |= 0x40200000;
                config->mPlayPosition = 0;
                return true;
            }
        }
        isLoaded = false;
    }
    return isLoaded;
}

nn::snd::DspInterface::~DspInterface()
{
    s32 v4;
    s32 v2;
    s32 semaphoreEvent = mSemaphoreEvent;
    if (semaphoreEvent != 0) {
        s32 v = ::svc<0x23, 0x1>(v2, semaphoreEvent);
        mSemaphoreEvent = 0;
    }
    s32 interruptEvent = mInterruptEvent;
    if (interruptEvent != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, interruptEvent);
        mInterruptEvent = 0;
    }
}

void nn::snd::wakeUp()
{
    if ((sIsSndInitialized & sIsSndSleeping) == 0) return;
    sDspInterface.initialize(true);
    s8 isHeadphoneConnected = (*(s8*)0x1FF810C0);
    sIsSndHeadphoneConnected = isHeadphoneConnected;
    sMasterSettings.setHeadphoneConnected(isHeadphoneConnected);
    sIsSndSleeping = false;
    sIsSndSleepRequested = false;
    set_cp15<7, 10, 0, 4>(0);
    sSndWakeUpEvent.signal();
}

void nn::snd::SoftwareDelay::reset()
{
    s32 isReset;
    if (mIsInitialized) {
        isReset = 0;
    } else {
        mMaxDelayTime = mParam.mDelayTime;
        mIsMaxSurround = mParam.mIsSurround;
        s32 delayFrames = mDelayFrames;
        s32 linesStart = mWorkBuffer + 0x1F & ~0x1F;
        s32 channelNum = mChannelNum;
        if (channelNum != 0) {
            s32 i = 0;
            do {
                s32 v3 = delayFrames * 0x280 * i + linesStart;
                s32 v4 = (s32)((u8*)this + i * 4);
                channelNum--;
                i++;
                field<s32>(v4, 0x1C) = v3;
            } while (channelNum != 0);
        }
        mCurrentFrame = 0;
        __aeabi_memclr((void*)mWorkBuffer, mWorkBufferSize);
        s32 channelNum2 = mChannelNum;
        if (channelNum2 != 0) {
            s32 j = 0;
            do {
                s32 v7 = (s32)((u8*)this + j * 4);
                channelNum2--;
                j++;
                field<s32>(v7, 0x2C) = 0;
            } while (channelNum2 != 0);
        }
        isReset = 1;
        mIsInitialized = isReset;
    }
}

void nn::snd::SoftwareDelay::process(nn::snd::AuxBusData* samples)
{
    s32* channels[5];
    if (!mIsInitialized) return;
    s32 channel = 0;
    channels[0] = samples->mFrontLeft;
    channels[1] = samples->mFrontRight;
    channels[2] = samples->mRearLeft;
    channels[3] = samples->mRearRight;
    s32 currentFrame = mCurrentFrame;
    if (mChannelNum != 0) {
        do {
            s32 v = (s32)((u8*)this + channel * 4);
            s32 sample = (s32)channels[channel];
            s32 j = 0;
            s32 line = field<s32>(v, 0x1C) + currentFrame * 0x280;
            s32 filterState = field<s32>(v, 0x2C);
            do {
                s32 delayed = field<s32>(line, 0x0);
                s32 input = field<s32>(sample, 0x0);
                j++;
                s32 inputCoef = mInputCoef;
                s32 dampingCoef = mDampingCoef;
                s32 feedback = (delayed >= 0 ? delayed : -delayed) * mFeedbackCoef >> 7;
                if (delayed < 0) feedback = -feedback;
                filterState = dampingCoef * filterState + inputCoef * (input - feedback) >> 7;
                field<s32>(line, 0x0) = filterState;
                line += 4;
                field<s32>(sample, 0x0) = delayed;
                sample += 4;
            } while ((u32)j < 0xA0);
            field<s32>(v, 0x2C) = filterState;
            channel++;
        } while ((u32)channel < mChannelNum);
    }
    s32 nextFrame = mCurrentFrame + 1;
    s32 v8 = mDelayFrames;
    mCurrentFrame = nextFrame;
    if ((u32)v8 <= (u32)nextFrame) mCurrentFrame = 0;
}
