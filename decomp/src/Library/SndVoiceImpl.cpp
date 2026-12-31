#include "Library/SndVoiceImpl.hpp"

#include "Library/SndDspInterface.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/SndSoftwareDelay.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Library/SndWaveBufferStatus.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Types.hpp"

extern s32 sSndCyclesPerRate[6];
extern s32 sSndInterpolationCycles[6];
extern s32 sSndFilterCycles[8];

void nn::snd::freeVoice(nn::snd::Voice* voice)
{
    sVoiceManager.free(voice);
}

void nn::snd::setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay)
{
    sMasterSettings.setAuxDelay(bus, delay);
}

void nn::snd::setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    sMasterSettings.setAuxReverb(bus, reverb);
}

void nn::snd::VoiceImpl::initialize()
{
    mState = cSndVoiceState_Pause;
    mIsPlaying = false;
    mPlayPosition = 0;
    mUsesAdpcmContext = false;
    mIsBufferCanceled = false;
    mFormat = mFormat & ~0x7F | 5;
    mVolume = 1.0f;
    mDirtyFlags |= 1;
    mMix.mMainBus[0] = 1.0f;
    mMix.mMainBus[2] = 0.0f;
    mMix.mMainBus[1] = 1.0f;
    mMix.mMainBus[3] = 0.0f;
    mMix.mAuxBusA[0] = 0.0f;
    mMix.mAuxBusA[1] = 0.0f;
    mMix.mAuxBusA[2] = 0.0f;
    mMix.mAuxBusA[3] = 0.0f;
    mMix.mAuxBusB[0] = 0.0f;
    mMix.mAuxBusB[1] = 0.0f;
    mMix.mAuxBusB[2] = 0.0f;
    mMix.mAuxBusB[3] = 0.0f;
    mDirtyFlags |= 1;
    u16 dirtyFlags = mDirtyFlags;
    mSampleRate = 0x7FD8;
    mPitch = 1.0f;
    mInterpolationType = 0;
    mDirtyFlags = (u16)((u16)(dirtyFlags | 2) | 2) | 32;
    mFilterFlags = 0;
    mDirtyFlags |= 4;
    field<s32>(this, 0x10) = 0;
    mBiquadCoefs.clear();
    mDspCycles = 0;
    mFirstBuffer = NULL;
    mQueuedNum = 0;
    mQueueIndex = 0;
    mNextBufferId = 0;
}

void nn::snd::Voice::setMix(nn::snd::MixParam* mix)
{
    copy<8>(&mMix, mix);
    copy<4>((void*)mMix.mAuxBusB, (void*)mix->mAuxBusB);
    mImpl->setMix(mix);
}

void nn::snd::VoiceImpl::setMix(nn::snd::MixParam* mix)
{
    f32 mainBus = mix->mMainBus[1];
    f32 mainBus2 = mix->mMainBus[2];
    f32 mainBus3 = mix->mMainBus[3];
    f32 auxBusA2 = mix->mAuxBusA[0];
    f32 auxBusA3 = mix->mAuxBusA[1];
    f32 auxBusA4 = mix->mAuxBusA[2];
    f32 auxBusA = mix->mAuxBusA[3];
    mMix.mMainBus[0] = mix->mMainBus[0];
    mMix.mMainBus[1] = mainBus;
    mMix.mMainBus[2] = mainBus2;
    mMix.mMainBus[3] = mainBus3;
    mMix.mAuxBusA[0] = auxBusA2;
    mMix.mAuxBusA[1] = auxBusA3;
    mMix.mAuxBusA[2] = auxBusA4;
    mMix.mAuxBusA[3] = auxBusA;
    f32 auxBusB2 = mix->mAuxBusB[0];
    f32 auxBusB3 = mix->mAuxBusB[1];
    f32 auxBusB = mix->mAuxBusB[2];
    mMix.mAuxBusB[3] = mix->mAuxBusB[3];
    mMix.mAuxBusB[0] = auxBusB2;
    mMix.mAuxBusB[1] = auxBusB3;
    mMix.mAuxBusB[2] = auxBusB;
    mDirtyFlags |= 1;
}

// The voice's own volume goes into the three buses' volumes here.
void nn::snd::VoiceImpl::sendMix()
{
    nn::snd::MixParam mix;
    f32 auxBusA = mMix.mAuxBusA[0];
    f32 auxBusA2 = mMix.mAuxBusA[1];
    f32 auxBusA3 = mMix.mAuxBusA[2];
    f32 auxBusA4 = mMix.mAuxBusA[3];
    copy<4>(&mix, &mMix);
    mix.mAuxBusA[0] = auxBusA;
    mix.mAuxBusA[1] = auxBusA2;
    mix.mAuxBusA[2] = auxBusA3;
    mix.mAuxBusA[3] = auxBusA4;
    f32 auxBusB = mMix.mAuxBusB[0];
    f32 auxBusB3 = mMix.mAuxBusB[1];
    f32 auxBusB4 = mMix.mAuxBusB[2];
    f32 auxBusB2 = mMix.mAuxBusB[3];
    mix.mAuxBusB[0] = auxBusB;
    mix.mAuxBusB[1] = auxBusB3;
    mix.mAuxBusB[2] = auxBusB4;
    mix.mAuxBusB[3] = auxBusB2;
    f32 volume = mVolume;
    f32 x = mix.mMainBus[1] * volume;
    f32 x2 = mix.mMainBus[2] * volume;
    f32 x3 = mix.mMainBus[3] * volume;
    mix.mMainBus[0] *= volume;
    mix.mAuxBusA[0] = auxBusA * volume;
    mix.mAuxBusB[0] = auxBusB * volume;
    mix.mMainBus[1] = x;
    mix.mAuxBusA[1] = auxBusA2 * volume;
    mix.mAuxBusB[1] = auxBusB3 * volume;
    mix.mMainBus[2] = x2;
    mix.mAuxBusA[2] = auxBusA3 * volume;
    mix.mAuxBusB[2] = auxBusB4 * volume;
    mix.mMainBus[3] = x3;
    mix.mAuxBusA[3] = auxBusA4 * volume;
    mix.mAuxBusB[3] = auxBusB2 * volume;
    sDspInterface.setVoiceMix((u8)mId, &mix);
}

void nn::snd::VoiceImpl::sendSyncCount()
{
    if ((mDirtyFlags & 0x8000) != 0) {
        sDspInterface.setVoiceSyncCount((u8)mId, mSyncCount);
        mDirtyFlags &= ~0x8000;
    }
}

void nn::snd::VoiceImpl::resendParameter()
{
    mDirtyFlags = -1;
    sendParameter();
}

// Sends what has changed, and estimates how much of the DSP's time the voice takes.
void nn::snd::VoiceImpl::sendParameter()
{
    s32 busNum;
    u16 format;
    s32 v16;
    s32 v17;
    s32 v18;
    s32 hasNewCost = 0;
    if ((mDirtyFlags & 1) != 0) {
        sendMix();
        hasNewCost = 1;
    }
    if ((mDirtyFlags & 2) == 0) {
        if ((mDirtyFlags & 4) == 0) goto L29;
    } else {
        f32 x5 = mPitch * ((f32)mSampleRate * 0.000030554878f);
        mRate = x5;
        sDspInterface.setVoiceRate((u8)mId, x5);
        if (mInterpolationType == 0) mDirtyFlags |= 32;
        hasNewCost = 1;
        if ((mDirtyFlags & 4) == 0) goto L29;
    }
    sDspInterface.setVoiceFilterFlags((u8)mId, mFilterFlags);
    hasNewCost = 1;
L29:;
    if ((mDirtyFlags & 8) != 0) sDspInterface.setVoiceLowPass((u8)mId, mLowPassCoefs.mB0, mLowPassCoefs.mA1);
    if ((mDirtyFlags & 16) != 0) sDspInterface.setVoiceBiquad((u8)mId, mBiquadCoefs.mB0, mBiquadCoefs.mB1, mBiquadCoefs.mB2, mBiquadCoefs.mA1, mBiquadCoefs.mA2);
    if ((mDirtyFlags & 32) == 0) {
        if (hasNewCost == 0) goto L9A;
    } else {
        u8 interpolationType = mInterpolationType;
        s32 type = 2;
        s32 polyphaseFilter = 1;
        if (interpolationType == 0) {
            f32 rate = mRate;
            polyphaseFilter = 1;
            type = 0;
            if (rate > 1.3333334f) {
                polyphaseFilter = 0;
            } else if (rate <= 1.0f) {
                polyphaseFilter = 2;
            }
        } else if (interpolationType == 1) {
            type = 1;
        }
        sDspInterface.setVoiceInterpolation((u8)mId, type, polyphaseFilter);
    }
    format = mFormat;
    mDspCycles = 0x578;
    v16 = toUInt(1400.0f + (f32)field<s32>(&(u8&)sSndCyclesPerRate, (0x18 & format << 1) + (format & 3) * 4) * mRate);
    mDspCycles = v16;
    v17 = v16 + sSndInterpolationCycles[mInterpolationType * 2 + (format & 3)];
    mDspCycles = v17;
    v18 = v17 + sSndFilterCycles[mFilterFlags * 2 + (format & 3)];
    mDspCycles = v18;
    busNum = bits(mMix.mAuxBusA[0]) == 0 && bits(mMix.mAuxBusA[1]) == 0 && bits(mMix.mAuxBusA[2]) == 0 && bits(mMix.mAuxBusA[3]) == 0 ? 1 : 2;
    if (bits(mMix.mAuxBusB[0]) != 0 || bits(mMix.mAuxBusB[1]) != 0 || bits(mMix.mAuxBusB[2]) != 0 || bits(mMix.mAuxBusB[3]) != 0) busNum++;
    mDspCycles = v18 + (busNum * 0x113 << 3);
L9A:;
    mDirtyFlags &= 0x8000;
}

void nn::snd::VoiceManager::updateStatus(s32 index, nn::snd::DspVoiceStatus* status)
{
    mVoices[index]->mImpl->updateStatus(status);
}

// Everything in front of the wave that the DSP is at now has been played.
void nn::snd::VoiceImpl::updateStatus(nn::snd::DspVoiceStatus* status)
{
    nn::snd::WaveBuffer* finishedBuffers[5];
    if (status->mSyncCount == mSyncCount) {
        mPlayPosition = ror(status->mPlayPosition, 16);
        if ((status->mFlags & 0xFF00) != 0) {
            u16 currentBufferId = status->mCurrentBufferId;
            u16 lastBufferId = status->mLastBufferId;
            mLock.enter();
            nn::snd::WaveBuffer* buffer = mFirstBuffer;
            if (!buffer) {
                mLock.leave();
            } else {
                s32 finishedNum = 0;
                if ((u16)mQueuedNum != 0) {
                    while (buffer->mId != currentBufferId) {
                        s32 buffersLeft = (s16)((u16)mQueuedNum - 1);
                        mQueuedNum = buffersLeft;
                        finishedBuffers[finishedNum] = buffer;
                        finishedNum++;
                        s32 isLast = currentBufferId == 0 && (buffer->mId == lastBufferId || lastBufferId == 0) ? 1 : 0;
                        buffer = buffer->mNext;
                        if (isLast != 0 || buffersLeft == 0) goto L3C;
                    }
                    buffer->mStatus = cSndWaveBufferStatus_Play;
                }
            L3C:;
                if (currentBufferId == 0) mQueuedNum = 0;
                set_cp15<7, 10, 0, 5>(0);
                s32 j = 0;
                if (finishedNum > 0) {
                    do {
                        s32 finishedBuffers2 = (s32)finishedBuffers[j];
                        j++;
                        field<u8>(finishedBuffers2, 0x11) = 3;
                    } while (finishedNum > j);
                }
                mFirstBuffer = buffer;
                mLock.leave();
            }
        }
    }
    s32 isPlaying = (u8)status->mFlags;
    if (isPlaying != 1) isPlaying = 0;
    mIsPlaying = isPlaying;
}

void nn::snd::Voice::setAdpcmCoefs(s16* coefs)
{
    mImpl->setAdpcmCoefs(coefs);
}

void nn::snd::VoiceImpl::setAdpcmCoefs(s16* coefs)
{
    sDspInterface.setVoiceAdpcmCoefs((u8)mId, coefs);
}

void nn::snd::Voice::enableLowPassFilter(bool isEnabled)
{
    u8 filterFlags = mFilterFlags;
    s32 v = isEnabled ? filterFlags | 1 : filterFlags & ~1;
    mFilterFlags = v;
    mImpl->setFilterFlags((u8)v);
}

void nn::snd::VoiceImpl::setFilterFlags(u8 flags)
{
    u16 dirtyFlags = mDirtyFlags;
    mFilterFlags = flags;
    mDirtyFlags = dirtyFlags | 4;
}

void nn::snd::Voice::setSampleRate(s32 rate)
{
    mSampleRate = rate < 0 ? 0 : rate;
    nn::snd::VoiceImpl* impl = mImpl;
    if (rate < 0) rate = 0;
    u16 dirtyFlags = impl->mDirtyFlags;
    impl->mSampleRate = rate;
    impl->mDirtyFlags = dirtyFlags | 2;
}

// Gives the DSP the next waves: the first one to play, up to four more to wait.
void nn::snd::VoiceImpl::sendWaveBuffers()
{
    s32 format[1];
    mLock.enter();
    if (mIsBufferCanceled) {
        sDspInterface.clearVoiceQueue((u8)mId);
        nn::snd::WaveBuffer* firstBuffer = mFirstBuffer;
        if (firstBuffer && firstBuffer->mStatus == cSndWaveBufferStatus_Cancel) {
            mQueuedNum = 0;
        } else if (mQueuedNum > 0) {
            sDspInterface.updateVoiceBuffer((u8)mId, firstBuffer);
            mQueuedNum = 1;
        }
        mQueueIndex = 0;
        nn::snd::WaveBuffer* buffer = mFirstBuffer;
        for (;;) {
            if (buffer) {
                if (buffer->mStatus != cSndWaveBufferStatus_Cancel) break;
                nn::snd::WaveBuffer* canceledBuffer = buffer;
                buffer = buffer->mNext;
                set_cp15<7, 10, 0, 5>(0);
                canceledBuffer->mStatus = cSndWaveBufferStatus_Done;
                continue;
            }
            mFirstBuffer = buffer;
        L38:;
            mIsBufferCanceled = false;
            goto L39;
        }
        mFirstBuffer = buffer;
        for (;;) {
            nn::snd::WaveBuffer* next = buffer->mNext;
            if (next && next->mStatus == cSndWaveBufferStatus_Cancel) {
                buffer->mNext = next->mNext;
                set_cp15<7, 10, 0, 5>(0);
                next->mStatus = cSndWaveBufferStatus_Done;
            } else {
                buffer = next;
            }
            if (!buffer) goto L38;
        }
    }
L39:;
    s32 queuedNum = mQueuedNum;
    nn::snd::WaveBuffer* nextBuffer = mFirstBuffer;
    s32 sentNum = queuedNum;
    while (queuedNum != 0 && nextBuffer) {
        nextBuffer = nextBuffer->mNext;
        queuedNum--;
    }
    while (sentNum < 5) {
        if (nextBuffer) {
            if ((u16)mQueuedNum == 0) {
                mQueueIndex = 0;
                sDspInterface.clearVoiceQueue((u8)mId);
                nextBuffer->mStatus = cSndWaveBufferStatus_Play;
                if (2 == (s32)((u32)(mFormat << 0x1C) >> 0x1E) && (mUsesAdpcmContext || nextBuffer->mAdpcmContext)) mUsesAdpcmContext = true;
                field<u16>(format, 0x0) = mFormat;
                sDspInterface.setVoiceBuffer((u8)mId, nextBuffer, field<s32>(format, 0x0));
            } else {
                sDspInterface.queueVoiceBuffer((u8)mId, nextBuffer, mQueueIndex);
                s32 nextIndex = (s16)((u16)mQueueIndex + 1);
                mQueueIndex = nextIndex;
                if (nextIndex >= 4) mQueueIndex = 0;
            }
            nextBuffer = nextBuffer->mNext;
            mQueuedNum = (u16)mQueuedNum + 1;
        }
        sentNum++;
    }
    mLock.leave();
}

void nn::snd::Voice::setChannelNum(s32 num)
{
    mImpl->setChannelNum(num);
}

void nn::snd::VoiceImpl::setChannelNum(s32 num)
{
    mFormat = num & 3 | mFormat & ~3;
}

void nn::snd::Voice::setSampleFormat(s32 format)
{
    mImpl->setSampleFormat(format);
}

void nn::snd::VoiceImpl::setSampleFormat(s32 format)
{
    mFormat = 0xC & format << 2 | mFormat & ~0xC;
}

void nn::snd::Voice::appendWaveBuffer(nn::snd::WaveBuffer* buffer)
{
    mImpl->appendWaveBuffer(buffer);
}

// Adds a piece of a wave to the end of what the voice plays.
void nn::snd::VoiceImpl::appendWaveBuffer(nn::snd::WaveBuffer* buffer)
{
    if (buffer->mSampleNum == 0) {
        buffer->mStatus = cSndWaveBufferStatus_Done;
        return;
    }
    buffer->mNext = NULL;
    buffer->mStatus = cSndWaveBufferStatus_Wait;
    mLock.enter();
    nn::snd::WaveBuffer* lastBuffer = mFirstBuffer;
    if (!lastBuffer) {
        mFirstBuffer = buffer;
    } else {
        nn::snd::WaveBuffer* next = lastBuffer->mNext;
        while (next) {
            lastBuffer = next;
            next = next->mNext;
        }
        lastBuffer->mNext = buffer;
    }
    s32 nextBufferId = mNextBufferId;
    if (nextBufferId == 0) {
        nextBufferId = 1;
        mNextBufferId = nextBufferId;
    }
    buffer->mId = nextBufferId;
    mNextBufferId++;
    mLock.leave();
}

// All waves that are waiting count as played.
void nn::snd::VoiceImpl::clearWaveBuffers()
{
    mLock.enter();
    nn::snd::WaveBuffer* buffer = mFirstBuffer;
    while (buffer) {
        nn::snd::WaveBuffer* finishedBuffer = buffer;
        buffer = buffer->mNext;
        finishedBuffer->mStatus = cSndWaveBufferStatus_Done;
    }
    mFirstBuffer = NULL;
    mQueuedNum = 0;
    mQueueIndex = 0;
    mLock.leave();
    s32 v5 = (u16)mSyncCount + 1;
    mDirtyFlags |= 0x8000;
    mSyncCount = v5;
}

void nn::snd::Voice::setFrontBypass(bool isBypassed)
{
    mImpl->setFrontBypass(isBypassed);
}

void nn::snd::VoiceImpl::setFrontBypass(bool isBypassed)
{
    mFormat = mFormat & ~16 | isBypassed << 4;
}

void nn::snd::Voice::setInterpolationType(u8 type)
{
    mInterpolationType = type;
    mImpl->setInterpolationType(type);
}

void nn::snd::VoiceImpl::setInterpolationType(u8 type)
{
    u16 dirtyFlags = mDirtyFlags;
    mInterpolationType = type;
    mDirtyFlags = dirtyFlags | 32;
}

void nn::snd::VoiceImpl::sendWaveBuffersIfPlaying()
{
    if (mState != cSndVoiceState_Play) return;
    sendWaveBuffers();
}

// The wave has the surround effect already and must not get it again.
void nn::snd::Voice::setSurroundPreprocessed(bool isPreprocessed)
{
    mImpl->setSurroundPreprocessed(isPreprocessed);
}

void nn::snd::VoiceImpl::setSurroundPreprocessed(bool isPreprocessed)
{
    mFormat = mFormat & ~64 | isPreprocessed << 6;
}

void nn::snd::VoiceImpl::setLowPassCoefs(nn::snd::LowPassFilterCoefs* coefs)
{
    field<s32>(this, 0x10) = field<s32>(coefs, 0x0);
    mDirtyFlags |= 8;
}

void nn::snd::Voice::setBiquadFilterCoefs(nn::snd::BiquadFilterCoefs* coefs)
{
    field<s32>(this, 0xC) = field<s32>(coefs, 0x0);
    field<s32>(this, 0x10) = field<s32>(coefs, 0x4);
    mBiquadCoefs.mA2 = (u16)coefs->mA2;
    nn::snd::VoiceImpl* voiceImpl = mImpl;
    field<s32>(voiceImpl, 0x14) = field<s32>(this, 0xC);
    field<s32>(voiceImpl, 0x18) = field<s32>(this, 0x10);
    voiceImpl->mBiquadCoefs.mA2 = (u16)mBiquadCoefs.mA2;
    voiceImpl->mDirtyFlags |= 16;
}

void nn::snd::VoiceImpl::start()
{
    sDspInterface.startVoice((u8)mId);
    mIsPlaying = true;
}

void nn::snd::VoiceImpl::setPitch(f32 pitch)
{
    s32 v = mDirtyFlags | 2;
    if (!(pitch >= 0.0f)) pitch = 0.0f;
    mPitch = pitch;
    mDirtyFlags = v;
}

// Stopping also counts all waves that are waiting as played.
void nn::snd::Voice::setState(SndVoiceState state)
{
    mState = state;
    if (state == cSndVoiceState_Stop) mImpl->clearWaveBuffers();
    mImpl->setState(state);
}

void nn::snd::VoiceImpl::setState(SndVoiceState state)
{
    mState = state;
    if (state != cSndVoiceState_Play) {
        if (state == cSndVoiceState_Stop) {
            sDspInterface.stopVoice((u8)mId);
            mIsPlaying = false;
            sDspInterface.resetVoice((u8)mId);
            return;
        }
        if (state == cSndVoiceState_Pause) sDspInterface.stopVoice((u8)mId);
    }
}

void nn::snd::Voice::setVolume(f32 volume)
{
    mVolume = volume;
    mImpl->setVolume(volume);
}

void nn::snd::VoiceImpl::setVolume(f32 volume)
{
    u16 dirtyFlags = mDirtyFlags;
    mVolume = volume;
    mDirtyFlags = dirtyFlags | 1;
}

nn::snd::VoiceImpl::VoiceImpl(s32 id)
{
    mId = id;
    mMix.mAuxBusB[0] = 0.0f;
    mMix.mAuxBusA[0] = 0.0f;
    mMix.mMainBus[0] = 0.0f;
    mMix.mAuxBusB[1] = 0.0f;
    mMix.mAuxBusA[1] = 0.0f;
    mMix.mMainBus[1] = 0.0f;
    mMix.mAuxBusB[2] = 0.0f;
    mMix.mAuxBusA[2] = 0.0f;
    mMix.mMainBus[2] = 0.0f;
    mMix.mAuxBusB[3] = 0.0f;
    mMix.mAuxBusA[3] = 0.0f;
    mMix.mMainBus[3] = 0.0f;
    mLock.mLock = 0;
    mLock.mOwner = 0;
    mLock.mLockCount = -1;
    mLock.initialize();
    mSyncCount = 1;
    mDirtyFlags |= 0x8000;
}

void func_003E1808()
{

}

void nn::srv::NotificationHandlerList::clear()
{
    nn::fnd::IntrusiveLinkedListNode* first = mFirst;
    if (first) {
        do {
            nn::fnd::IntrusiveLinkedListNode* intrusiveLinkedListNode = first;
            first = first->mNext;
            intrusiveLinkedListNode->mNext = NULL;
            intrusiveLinkedListNode->mPrev = NULL;
        } while (first);
        mFirst = NULL;
    }
}
