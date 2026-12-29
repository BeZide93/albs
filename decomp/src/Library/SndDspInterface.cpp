#include "Library/SndDspInterface.hpp"

#include "Library/MathFrustumRotation.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/SndOutputMode.hpp"
#include "Library/SndVoiceManager.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Library/Sound/DspConfig.hpp"
#include "Library/Sound/DspStatus.hpp"
#include "Library/Sound/DspVoiceConfig.hpp"
#include "Library/ThreadStart.hpp"
#include "Raw.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// Called when the console goes to sleep: from now on the sound thread waits for sSndWakeUpEvent.
void nn::snd::sleep()
{
    if ((sIsSndInitialized & ~sIsSndSleeping) != 0) {
        sSndWakeUpEvent.initialize(true);
        sIsSndSleepRequested = true;
        sDspInterface.finalize(true);
        sIsSndSleeping = true;
    }
}

void nn::snd::Voice::initialize()
{
    mState = cSndVoiceState_Pause;
    mSampleRate = 0x7FD8;
    mPitch = 1.0f;
    mInterpolationType = 0;
    mFilterFlags = 0;
    field<s32>(this, 0x8) = 0;
    mBiquadCoefs.clear();
    mVolume = 1.0f;
    mPriority = 0;
    mPrev = NULL;
    mNext = NULL;
    mCallback = 0;
    mMix.mMainBus[0] = 1.0f;
    mMix.mMainBus[1] = 1.0f;
    mMix.mMainBus[2] = 0.0f;
    mMix.mMainBus[3] = 0.0f;
    mMix.mAuxBusA[0] = 0.0f;
    mMix.mAuxBusA[1] = 0.0f;
    mMix.mAuxBusA[2] = 0.0f;
    mMix.mAuxBusA[3] = 0.0f;
    mMix.mAuxBusB[0] = 0.0f;
    mMix.mAuxBusB[1] = 0.0f;
    mMix.mAuxBusB[2] = 0.0f;
    mMix.mAuxBusB[3] = 0.0f;
    mCallbackArg = 0;
    mImpl->initialize();
}

void nn::snd::Voice::setPriority(s32 priority)
{
    if (priority > 0x7FFF) priority = 0x7FFF;
    if (priority < 0) priority = 0;
    mPriority = priority;
    sVoiceManager.changePriority(this, priority);
}

void nn::snd::Voice::enableBiquadFilter(bool isEnabled)
{
    u8 filterFlags = mFilterFlags;
    s32 v = isEnabled ? filterFlags | 2 : filterFlags & ~2;
    mFilterFlags = v;
    mImpl->setFilterFlags((u8)v);
}

void nn::snd::Voice::setLowPassFreq(s32 freq)
{
    if ((u32)freq > 0x3E80) freq = 0x3E80;
    f32 cosTerm = 2.0f - nn::math::CosFIdx((f32)(u32)freq * 0.008f);
    f32 pole = __builtin_sqrtf(cosTerm * cosTerm - 1.0f) - cosTerm;
    mLowPassCoefs.mB0 = toInt((pole + 1.0f) * 32768.0f);
    mLowPassCoefs.mA1 = -toInt(pole * 32768.0f);
    mImpl->setLowPassCoefs(&mLowPassCoefs);
}

void nn::snd::Voice::setPitch(f32 pitch)
{
    f32 x = 0.0f;
    if (pitch >= x) x = pitch;
    mPitch = x;
    mImpl->setPitch(pitch);
}

nn::snd::Voice::Voice(s32 id)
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
}

s32 nn::snd::DspInterface::initialize(bool isWakeUp)
{
    s32 interruptHandle;
    s32 semaphoreHandle;
    s32 interruptResult;
    s32 v23;
    s32 v;
    if (nn::dsp::isComponentLoaded()) {
        if (!mIsInitialized) {
            if (mInterruptEvent != 0) {
                interruptResult = (s32)(s32)0xE0A0183B;
            } else {
                interruptResult = nn::svc::createEvent(&interruptHandle, 1);
                if ((s32)((u32)interruptResult >> 0x1F) == 0) {
                    interruptResult = 0;
                    mInterruptEvent = interruptHandle;
                }
            }
            if ((s32)((u32)interruptResult >> 0x1F) != 0) nn::err::handleFailure(interruptResult);
            s32 registerResult = nn::dsp::registerInterruptEvent(mInterruptEvent, 2, 2);
            if ((registerResult & (s32)0x80000000) < 0) {
                s32 interruptEvent = mInterruptEvent;
                if (interruptEvent != 0) {
                    s32 v22 = ::svc<0x23, 0x1>(v23, interruptEvent);
                    mInterruptEvent = 0;
                }
                v = registerResult;
                return v;
            }
            semaphoreHandle = 0;
            s32 semaphoreResult = nn::dsp::getSemaphoreEvent(&semaphoreHandle);
            if ((semaphoreResult & (s32)0x80000000) >= 0) {
                s32 semaphoreHandle2 = semaphoreHandle;
                if (semaphoreHandle2 != 0) {
                    mSemaphoreEvent = semaphoreHandle2;
                    nn::dsp::setSemaphoreMask(0x2000);
                    mLock.initialize();
                    setUpSharedMemory(isWakeUp);
                    if (!isWakeUp) {
                        mCallsAuxCallbacks = true;
                        mOutputCapture = NULL;
                        return 0;
                    }
                    sVoiceManager.resendParameter();
                    sDspMasterSettings.resendParameter();
                    nn::snd::FxManager::getInstance();
                    nn::snd::sendFxConfigs(nn::snd::getFxConfigs());
                    return 0;
                }
            }
            return semaphoreResult;
        }
        return 0;
    }
    v = (s32)(s32)0xC8A0A801;
    return v;
}

void nn::snd::DspInterface::setSyncMode(u16 mode)
{
    if (nn::dsp::isComponentLoaded()) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mSyncMode = mode;
        configs->mDirtyFlags2 |= 0x10000;
    }
}

void nn::snd::DspInterface::setAuxEnabled(s32 bus, bool isEnabled)
{
    s32 v2;
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mIsAuxEnabled[bus] = isEnabled;
        if (bus == 0) {
            v2 = configs->mDirtyFlags | 0x100;
        } else {
            if (bus != 1) goto L18;
            v2 = configs->mDirtyFlags | 0x200;
        }
        configs->mDirtyFlags = v2;
    L18:;
        v = true;
    }
}

void nn::snd::DspInterface::setRearRatio(s32 ratio)
{
    s32 v = ratio;
    bool v2 = nn::dsp::isComponentLoaded();
    if (v2) {
        if ((u32)v > 0x8000) v = 0x8000;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mRearRatio = v;
        configs->mDirtyFlags |= (s32)0x80000000;
        v2 = true;
    }
}

void nn::snd::DspInterface::sendParameter()
{
    s32 v18;
    if (nn::dsp::isComponentLoaded()) {
        nn::snd::FxManager* fxManager = nn::snd::FxManager::getInstance();
        s32 v = (s32)((u8*)this + mReadSide * 8);
        s32* p = (s32*)field<s32>(v, 0x12F0);
        s32* p2 = (s32*)field<s32>(v, 0x12F4);
        if (mCallsAuxCallbacks) {
            sMasterSettings.callAuxCallback(0, p);
            sMasterSettings.callAuxCallback(1, p2);
        }
        sMasterSettings.processAuxEffect(0, p);
        sMasterSettings.processAuxEffect(1, p2);
        sVoiceManager.sendParameter();
        sVoiceManager.sendWaveBuffers();
        s32 cycleLimit = mCycleLimit;
        s32 v14 = cycleLimit - sMasterSettings.getRequiredDspCycles();
        s32 requiredDspCycles2 = fxManager->getRequiredDspCycles();
        sVoiceManager.distributeCycles(v14 - requiredDspCycles2, mDebugInfo.mFrameCycles);
        *mFrameCounters[mWriteSide] = mFrameId;
        mFrameId++;
        s32 v17 = ::svc<0x18, 0x1>(v18, mSemaphoreEvent);
        if ((s32)((u32)v17 >> 0x1F) != 0) nn::err::handleFailure(v17);
        mWriteSide = mFrameId & 1;
        mFrameCount++;
    }
}

bool nn::snd::DspInterface::setVoiceMix(s32 voice, nn::snd::MixParam* mix)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 i = 4;
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        s32 v3 = (s32)((u8*)mix + -0x2);
        s32 v4 = (s32)((u8*)config + 0x2);
        do {
            i--;
            field<u16>(v4, 0x2) = field<u16>(v3, 0x2);
            u16 v5 = field<u16>(v3, 0x4);
            v3 += 4;
            field<u16>(v4, 0x4) = v5;
            v4 += 4;
        } while (i != 0);
        s32 v6 = (s32)((u8*)mix + 0xE);
        s32 v7 = (s32)((u8*)config + 0x12);
        s32 j = 4;
        do {
            j--;
            field<u16>(v7, 0x2) = field<u16>(v6, 0x2);
            u16 v8 = field<u16>(v6, 0x4);
            v6 += 4;
            field<u16>(v7, 0x4) = v8;
            v7 += 4;
        } while (j != 0);
        s32 v9 = (s32)((u8*)config + 0x22);
        s32 v10 = (s32)((u8*)mix + 0x1E);
        s32 k = 4;
        do {
            k--;
            field<u16>(v9, 0x2) = field<u16>(v10, 0x2);
            u16 v11 = field<u16>(v10, 0x4);
            v10 += 4;
            field<u16>(v9, 0x4) = v11;
            v9 += 4;
        } while (k != 0);
        config->mDirtyFlags |= 0xE000000;
        isLoaded = true;
    }
    return isLoaded;
}

bool nn::snd::DspInterface::setVoiceInterpolation(s32 voice, u8 type, u8 polyphaseFilter)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mInterpolationType = type;
        if (type == 0) config->mPolyphaseFilter = polyphaseFilter;
        config->mDirtyFlags |= 0x20000;
        isLoaded = true;
    }
    return isLoaded;
}

// Takes over what the DSP wrote for the frame it just finished.
void nn::snd::DspInterface::updateStatus()
{
    if (nn::dsp::isComponentLoaded() && mIsInitialized) {
        u16 frameCounter = *mFrameCounters[(1 & ~mFrameId)];
        if (frameCounter != 0) {
            s32 voice = 0;
            s32 v = (frameCounter + 1) * 0x10000;
            mFrameId = (u32)v >> 16;
            if ((s32)((u32)v >> 16) == 0) mFrameId = 2;
            mReadSide = mFrameId & 1;
            do {
                u16 readSide = mReadSide;
                sVoiceManager.updateStatus(voice, mVoiceStatuses[readSide][(u8)voice]);
                voice++;
            } while (voice < 0x18);
            memcpy(&mDebugInfo, mDebugInfos[mReadSide], 0x260);
            nn::snd::OutputCapture* outputCapture = mOutputCapture;
            if (outputCapture && outputCapture->mIsCapturing) outputCapture->append(mFinalSamples[mReadSide], 0xA0);
            sMasterSettings.updateDroppedFrameCount();
        }
    }
}

bool nn::snd::DspInterface::setVoiceRate(s32 voice, f32 rate)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mRate = rate;
        config->mDirtyFlags |= 0x40000;
        isLoaded = true;
    }
    return isLoaded;
}

void nn::snd::DspInterface::setClippingMode(u16 mode)
{
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mClippingMode = mode;
        configs->mDirtyFlags |= 0x8000000;
        v = true;
    }
}

void nn::snd::DspInterface::setMasterVolume(f32 volume)
{
    if (nn::dsp::isComponentLoaded()) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mMasterVolume = volume;
        configs->mDirtyFlags |= 0x10000;
    }
}

void nn::snd::DspInterface::setSurroundDepth(s32 depth)
{
    s32 v = depth;
    bool v2 = nn::dsp::isComponentLoaded();
    if (v2) {
        if ((u32)v >= 0x8000) v = 0x7FFF;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mSurroundDepth = v;
        configs->mDirtyFlags |= 0x20000000;
        v2 = true;
    }
}

void nn::snd::DspInterface::setAuxFrontBypass(s32 bus, bool isBypassed)
{
    s32 v2;
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mIsAuxFrontBypass[bus] = isBypassed;
        if (bus == 0) {
            v2 = configs->mDirtyFlags | 64;
        } else {
            if (bus != 1) goto L18;
            v2 = configs->mDirtyFlags | 128;
        }
        configs->mDirtyFlags = v2;
    L18:;
        v = true;
    }
}

bool nn::snd::DspInterface::setDelay(s32 bus, nn::snd::FxDelayConfig* config)
{
    s32 v5;
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        s32 v2 = bus * 5;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        if ((config->mDirtyFlags & 1) != 0) field<u16>(configs, v2 * 4 + 0x2E) = config->mIsEnabled;
        if ((config->mDirtyFlags & 4) != 0) {
            s32 v3 = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<u16>(v3, 0x2E) = config->mChannelNum;
            field<u16>(v3, 0x34) = config->mDelayFrames;
            field<u16>(v3, 0x36) = config->mFeedbackGain;
            field<u16>(v3, 0x38) = config->mLowPassCoefs[0];
            field<u16>(v3, 0x3A) = config->mLowPassCoefs[1];
        }
        if ((config->mDirtyFlags & 2) != 0) field<s32>(configs, v2 * 4 + 0x34) = config->mBufferAddress;
        s32 v4 = (s32)((u8*)configs + v2 * 4 + 0x4);
        field<u16>(v4, 0x28) = config->mDirtyFlags | field<u16>(v4, 0x28);
        if (bus == 0) {
            v5 = configs->mDirtyFlags | 0x400;
        } else {
            if (bus != 1) goto L36;
            v5 = configs->mDirtyFlags | 0x800;
        }
        configs->mDirtyFlags = v5;
    L36:;
        v = true;
    }
    return v;
}

void nn::snd::DspInterface::setAuxReturnVolume(s32 bus, f32 volume)
{
    s32 v;
    if (nn::dsp::isComponentLoaded()) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mAuxReturnVolumes[bus] = volume;
        if (bus == 0) {
            v = configs->mDirtyFlags | 0x1000000;
        } else {
            if (bus != 1) return;
            v = configs->mDirtyFlags | 0x2000000;
        }
        configs->mDirtyFlags = v;
    }
}

void nn::snd::DspInterface::stopVoice(s32 voice)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        isLoaded = true;
        field<u16>(config, 0xA0) &= ~0xFF;
        config->mDirtyFlags |= 0x10000;
    }
}

bool nn::snd::DspInterface::setReverb(s32 bus, nn::snd::FxReverbConfig* config)
{
    s32 v6;
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        s32 v2 = bus * 0xD;
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        if ((config->mDirtyFlags & 1) != 0) field<u16>(configs, v2 * 4 + 0x56) = config->mIsEnabled;
        if ((config->mDirtyFlags & 4) != 0) {
            s32 v3 = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<u16>(v3, 0x56) = config->mChannelNum;
            field<u16>(v3, 0x6C) = config->mEarlyReflectionFrames;
            field<u16>(v3, 0x6E) = config->mPreDelayFrames;
            field<u16>(v3, 0x70) = config->mCombFilterFrames[0];
            field<u16>(v3, 0x72) = config->mCombFilterFrames[1];
            field<u16>(v3, 0x74) = config->mAllPassFilterFrames;
            field<u16>(v3, 0x76) = config->mEarlyGain;
            field<u16>(v3, 0x78) = config->mFusedGain;
            field<u16>(v3, 0x7A) = config->mColoration;
            field<u16>(v3, 0x7C) = config->mCombFilterGains[0];
            field<u16>(v3, 0x7E) = config->mCombFilterGains[1];
            field<u16>(v3, 0x80) = config->mDampingCoefs[0];
            field<u16>(v3, 0x82) = config->mDampingCoefs[1];
        }
        if ((config->mDirtyFlags & 2) != 0) {
            s32 v4 = (s32)((u8*)configs + v2 * 4 + 0x4);
            field<s32>(v4, 0x58) = config->mBufferAddresses[0];
            field<s32>(v4, 0x5C) = config->mBufferAddresses[1];
            field<s32>(v4, 0x60) = config->mBufferAddresses[2];
            field<s32>(v4, 0x64) = config->mBufferAddresses[3];
            field<s32>(v4, 0x68) = config->mBufferAddresses[4];
        }
        s32 v5 = (s32)((u8*)configs + v2 * 4 + 0x4);
        field<u16>(v5, 0x50) = config->mDirtyFlags | field<u16>(v5, 0x50);
        if (bus == 0) {
            v6 = configs->mDirtyFlags | 0x1000;
        } else {
            if (bus != 1) goto L4F;
            v6 = configs->mDirtyFlags | 0x2000;
        }
        configs->mDirtyFlags = v6;
    L4F:;
        v = true;
    }
    return v;
}

void nn::snd::DspInterface::setOutputMode(SndOutputMode mode)
{
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mOutputMode = mode;
        configs->mDirtyFlags |= 0x4000000;
        v = true;
    }
}

// Asks the DSP where its shared memory lies and points everything there.
void nn::snd::DspInterface::setUpSharedMemory(bool isWakeUp)
{
    s32 targets[18];
    s32 mixBuffers[3];
    s32 pipeWords[3];
    s32 dspAddresses[8];
    s32 voiceStatuses[2];
    s32 adpcmCoefs[2];
    s32 voiceConfigs[2];
    u16 readSize;
    s32 v34;
    s32 v10;
    s32 v14;
    if (!mIsInitialized) {
        if (!isWakeUp) {
            field<u16>(pipeWords, 0x4) = 0;
        } else {
            field<u16>(pipeWords, 0x4) = 2;
            memcpy(mStatuses[0], &mSavedStatus, 0x1080);
            set_cp15<7, 10, 0, 4>(0);
        }
        nn::dsp::writePipe(2, (void*)((s32)pipeWords + 4), 4);
        nn::dsp::setSemaphore(0x4000);
        mLock.enter();
        s32 waitResult = ::svc<0x24, 0xd>(v10, mInterruptEvent, -1, -1);
        if ((s32)((u32)waitResult >> 0x1F) != 0) nn::err::handleFailure(waitResult);
        s32 clearResult = ::svc<0x19, 0x1>(v14, mInterruptEvent);
        if ((s32)((u32)clearResult >> 0x1F) != 0) nn::err::handleFailure(clearResult);
        mFrameCount++;
        mLock.leave();
        nn::dsp::readPipe(2, pipeWords, 2, &readSize);
        nn::dsp::readPipe(2, dspAddresses, 0xFFFF & field<u16>(pipeWords, 0x0) << 1, &readSize);
        targets[0] = (s32)mFrameCounters;
        targets[1] = (s32)voiceConfigs;
        targets[2] = (s32)voiceStatuses;
        targets[3] = (s32)adpcmCoefs;
        targets[4] = (s32)mConfigs;
        targets[7] = (s32)mixBuffers;
        targets[8] = (s32)mCompressorTables;
        targets[9] = (s32)mDebugInfos;
        targets[5] = (s32)mStatuses;
        targets[6] = (s32)mFinalSamples;
        targets[10] = (s32)((u8*)this + 0x1584);
        targets[11] = (s32)((u8*)this + 0x158C);
        targets[12] = (s32)((u8*)this + 0x1594);
        targets[13] = (s32)((u8*)this + 0x159C);
        targets[14] = (s32)((u8*)this + 0x15A4);
        for (s32 i = 0; field<u16>(pipeWords, 0x0) > i; i++) {
            s32 v23 = (s32)dspAddresses + (i << 1);
            nn::dsp::convertAddressFromDsp(field<u16>(v23, 0x0), (s32*)targets[i]);
            nn::dsp::convertAddressFromDsp(field<u16>(v23, 0x0) | 0x10000, (s32*)(targets[i] + 4));
        }
        mMixBuffers[0] = (s32*)field<s32>(mixBuffers, 0x0);
        mMixBuffers[1] = (s32*)(field<s32>(mixBuffers, 0x0) + 0xA00);
        mMixBuffers[2] = (s32*)field<s32>(mixBuffers, 0x4);
        mMixBuffers[3] = (s32*)(field<s32>(mixBuffers, 0x4) + 0xA00);
        s32 voice = 0;
        do {
            s32 v28 = voice * 3;
            s32 v29 = (s32)((u8*)this + voice * 4 + 0x1000);
            field<s32>(v29, 0xB0) = field<s32>(voiceConfigs, 0x0) + (v28 << 6);
            field<s32>(v29, 0x170) = field<s32>(voiceStatuses, 0x0) + (v28 << 2);
            field<s32>(v29, 0x230) = field<s32>(adpcmCoefs, 0x0) + (voice << 5);
            field<s32>(v29, 0x110) = field<s32>(voiceConfigs, 0x4) + (v28 << 6);
            field<s32>(v29, 0x1D0) = field<s32>(voiceStatuses, 0x4) + (v28 << 2);
            s32 v30 = field<s32>(adpcmCoefs, 0x4) + (voice << 5);
            voice++;
            field<s32>(v29, 0x290) = v30;
        } while (voice < 0x18);
        nn::dsp::setSemaphore(0x4000);
        mFrameCount = 0;
        mFrameId = 4;
        *mFrameCounters[0] = 4;
        mFrameId++;
        s32 signalResult = ::svc<0x18, 0x1>(v34, mSemaphoreEvent);
        if ((s32)((u32)signalResult >> 0x1F) != 0) nn::err::handleFailure(signalResult);
        s32 side = mFrameId & 1;
        mWriteSide = side;
        mReadSide = side;
        mIsInitialized = true;
    }
}

void nn::snd::DspInterface::startVoice(s32 voice)
{
    if (nn::dsp::isComponentLoaded()) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mIsPlaying = 1;
        config->mDirtyFlags |= 0x10000;
    }
}

bool nn::snd::DspInterface::setVoiceSyncCount(s32 voice, s32 count)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        config->mSyncCount = count;
        config->mDirtyFlags |= 0x10000000;
        isLoaded = true;
    }
    return isLoaded;
}

s32 nn::snd::DspInterface::getDroppedFrameNum()
{
    s32 droppedFrameNum;
    if (!nn::dsp::isComponentLoaded()) {
        droppedFrameNum = -1;
    } else {
        droppedFrameNum = mStatuses[mReadSide]->mDroppedFrameNum;
    }
    return droppedFrameNum;
}

bool nn::snd::DspInterface::setVoiceAdpcmCoefs(s32 voice, s16* coefs)
{
    bool isLoaded = nn::dsp::isComponentLoaded();
    if (isLoaded) {
        u16 writeSide = mWriteSide;
        s32 side = mFrameId & 1;
        nn::snd::DspVoiceConfig* config = mVoiceConfigs[side][voice];
        memcpy(mAdpcmCoefs[writeSide][voice], coefs, 32);
        config->mDirtyFlags |= 4;
        isLoaded = true;
    }
    return isLoaded;
}

void nn::snd::DspInterface::setOutputBufferNum(u16 num)
{
    if (nn::dsp::isComponentLoaded()) {
        nn::snd::DspConfig* config = mConfigs[mWriteSide];
        config->mOutputBufferNum = num;
        config->mDirtyFlags |= 0x8000;
    }
}
