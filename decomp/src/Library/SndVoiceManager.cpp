#include "Library/SndVoiceManager.hpp"

#include "Library/MathFrustumRotation.hpp"
#include "Library/SndFxReverb.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Library/Sound/FxReverbFilterSize.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Sound/AudioFxDspReverb.hpp"
#include "Sound/AudioRenderer.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern nn::snd::FxManager sFxManager;

bool nn::snd::FxReverb::setParam(nn::snd::FxReverbParam* param)
{
    nn::snd::FxReverbConfig config;
    f32 inputCoef;
    s8 bus = mBus;
    if ((bus == 0 || bus == 1) && mBuffer != 0 && mBufferSize != 0) {
        f32 coloration = param->mColoration;
        if (!(coloration < 0.0f) && coloration <= 1.0f) {
            f32 damping = param->mDamping;
            if (!(damping < 0.0f) && damping <= 1.0f) {
                f32 earlyGain = param->mEarlyGain;
                if (!(earlyGain < 0.0f) && earlyGain <= 1.0f) {
                    f32 fusedGain = param->mFusedGain;
                    if (!(fusedGain < 0.0f) && fusedGain <= 1.0f) {
                        s32 i = 0;
                        s32 earlyFrames = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(param->mEarlyReflectionTime * 0x3E8))) >> 32) >> 0xC;
                        s32 preDelayTime = param->mPreDelayTime;
                        if (earlyFrames < 1) earlyFrames = 1;
                        config.mEarlyReflectionFrames = earlyFrames;
                        s32 preDelayFrames = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xD6853CC1 * (u32)(preDelayTime * 0x3E8))) >> 32) >> 0xC;
                        if (preDelayFrames < 1) preDelayFrames = 1;
                        config.mPreDelayFrames = preDelayFrames;
                        config.mChannelNum = 2;
                        nn::snd::FxReverbFilterSize* filterSize = param->mFilterSize;
                        s32 fusedTime = param->mFusedTime;
                        if (!filterSize) filterSize = &sDefaultFxReverbFilterSize;
                        config.mCombFilterFrames[0] = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)filterSize->mCombLengths[0])) >> 32) >> 7;
                        config.mCombFilterFrames[1] = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)filterSize->mCombLengths[1])) >> 32) >> 7;
                        do {
                            s32 v4 = (s32)((u8*)&config + i * 2);
                            s16 v5 = field<s16>(v4, 0x20);
                            i++;
                            field<u16>(v4, 0x2C) = toInt(powf(10.0f, (f32)(v5 * 0xA0) * -3.0f / ((f32)(u32)fusedTime * 0.001f * 32728.0f)) * 128.0f);
                        } while (i < 2);
                        config.mEarlyGain = toUInt(param->mEarlyGain * 128.0f);
                        config.mFusedGain = toUInt(param->mFusedGain * 128.0f);
                        config.mColoration = toUInt(param->mColoration * 128.0f);
                        config.mAllPassFilterFrames = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xCCCCCCCD * (u32)filterSize->mAllPassLength)) >> 32) >> 7;
                        f32 dampingCoef = param->mDamping;
                        bool usesHighPassDamping = param->mUsesHighPassDamping;
                        if (dampingCoef > 0.95f) dampingCoef = 0.95f;
                        if (usesHighPassDamping != 1) {
                            inputCoef = 1.0f - dampingCoef;
                        } else {
                            f32 x5 = dampingCoef;
                            dampingCoef = -dampingCoef;
                            inputCoef = x5 - 1.0f;
                        }
                        s32 preDelayOffset = earlyFrames * 0x500;
                        config.mDirtyFlags = 4;
                        config.mDampingCoefs[0] = toInt(inputCoef * 128.0f);
                        config.mDampingCoefs[1] = toInt(dampingCoef * 128.0f);
                        s32 buffer = mBuffer;
                        config.mBufferAddresses[0] = (u32)(buffer + 0xC000000) >> 16 | buffer << 16;
                        if ((u32)mBufferSize >= (u32)preDelayOffset) {
                            config.mBufferAddresses[1] = (u32)(buffer + preDelayOffset + 0xC000000) >> 16 | (buffer + preDelayOffset) * 0x10000;
                            s32 combOffset = preDelayOffset + preDelayFrames * 0x500;
                            if ((u32)mBufferSize >= (u32)combOffset) {
                                config.mBufferAddresses[2] = (u32)(buffer + combOffset + 0xC000000) >> 16 | (buffer + combOffset) * 0x10000;
                                s32 combFilterFrames = (s16)config.mCombFilterFrames[0];
                                s32 combOffset2 = combOffset + combFilterFrames * 0x500;
                                s32 combFilterFrames2 = (s16)config.mCombFilterFrames[1];
                                config.mBufferAddresses[3] = (u32)(buffer + combOffset2 + 0xC000000) >> 16 | (buffer + combOffset2) * 0x10000;
                                s32 allPassOffset = combOffset2 + combFilterFrames2 * 0x500;
                                if ((u32)mBufferSize >= (u32)allPassOffset) config.mBufferAddresses[4] = (u32)(buffer + allPassOffset + 0xC000000) >> 16 | (buffer + allPassOffset) * 0x10000;
                            }
                        }
                        config.mDirtyFlags = 6;
                        __aeabi_memclr((void*)mBuffer, mBufferSize);
                        nn::dsp::flushDataCache(mBuffer, mBufferSize);
                        s8 bus2 = mBus;
                        return nn::snd::FxManager::getInstance()->setReverb(bus2, &config);
                    }
                }
            }
        }
    }
    return false;
}

nn::snd::FxReverb::FxReverb()
{
    mBuffer = 0;
    mPhysicalAddress = 0;
    mBufferSize = 0;
    mIsBufferAssigned = false;
    mBus = 0xFF;
    mIsEnabled = false;
    mDisableFrame = 0;
}

nn::snd::FxManager* nn::snd::FxManager::getInstance()
{
    return &sFxManager;
}

// 10000 for each delay that is on, 40000 for each reverb.
s32 nn::snd::FxManager::getRequiredDspCycles()
{
    s32 cycles = 0;
    s32 bus = cycles;
    do {
        bool* p = &mIsDelayUsed[(s8)bus];
        bool* p2 = &mIsReverbUsed[(s8)bus];
        bus++;
        cycles = cycles + ((p[4] ? p[8] : 0) * 0x271 << 4) + ((p2[4] ? p2[8] : 0) * 0x271 << 6);
    } while (bus < 2);
    return cycles;
}

// The DSP has one delay (kind 0) and one reverb (kind 1) for each bus. Returns whether it was free.
bool nn::snd::FxManager::acquire(s32 kind, s32 bus)
{
    s32 isAcquired;
    bool* isBusUsed = &mIsDelayUsed[kind * 2];
    if (!isBusUsed[bus]) {
        isBusUsed[bus] = true;
        isAcquired = 1;
    } else {
        isAcquired = 0;
    }
    return isAcquired;
}

bool nn::snd::FxManager::release(s32 kind, s32 bus)
{
    mIsDelayUsed[kind * 2 + bus] = false;
    return true;
}

s32 nn::snd::getDspCycles()
{
    return sDspInterface.mDebugInfo.mDspCycles;
}

// With all 24 voices taken, the least important one is taken away from its owner, if it is less important than the new one.
nn::snd::Voice* nn::snd::VoiceManager::alloc(s32 priority, s32 callback, s32 callbackArg)
{
    if ((u32)priority >= 0x8000) return NULL;
    mLock.enter();
    if (nn::math::CountPopulation(mUsedMask) == 0x18) {
        nn::snd::Voice* leastImportant = mLast;
        s32 priority2 = leastImportant->mPriority;
        if (priority2 - 0x7F00 == 0xFF || priority2 > priority) {
            mLock.leave();
            return NULL;
        }
        s32 callback2 = leastImportant->mCallback;
        s32 callbackArg2 = leastImportant->mCallbackArg;
        free(leastImportant);
        if (callback2 != 0) ((void (*)(s32, s32))callback2)((s32)leastImportant, callbackArg2);
    }
    s32 usedMask = mUsedMask;
    nn::snd::Voice* voice = NULL;
    s32 index = 0x1F - clz(usedMask + 1 & ~usedMask);
    if (index != -1 && index < 0x18) {
        mUsedMask = usedMask | lsl(1, index);
        mUsedCount++;
        voice = mVoices[index];
        voice->initialize();
    }
    voice->mPriority = priority;
    nn::snd::Voice* other = mFirst;
    if (other) {
        while (other->mPriority > priority) {
            nn::snd::Voice* next = other->mNext;
            if (!next) {
                other->mNext = voice;
                voice->mPrev = other;
                voice->mNext = NULL;
                goto L56;
            }
            other = next;
        }
        nn::snd::Voice* prev = other->mPrev;
        voice->mNext = other;
        voice->mPrev = prev;
        if (prev) {
            prev->mNext = voice;
        } else {
            voice->mPrev = NULL;
            mFirst = voice;
        }
        other->mPrev = voice;
        goto L57;
    }
    voice->mPrev = NULL;
    mFirst = voice;
    voice->mNext = NULL;
L56:;
    mLast = voice;
L57:;
    mLock.leave();
    voice->mImpl->setState(cSndVoiceState_Pause);
    nn::snd::VoiceImpl* impl = voice->mImpl;
    impl->mSyncCount = (u16)impl->mSyncCount + 1;
    voice->mCallback = callback;
    voice->mCallbackArg = callbackArg;
    return voice;
}

void nn::snd::VoiceManager::changePriority(nn::snd::Voice* voice, s32 priority)
{
    mLock.enter();
    nn::snd::Voice* prev = voice->mPrev;
    nn::snd::Voice* next = voice->mNext;
    if (((s32)prev | (s32)next) == 0) {
        mFirst = NULL;
        mLast = NULL;
    } else {
        if (next) {
            next->mPrev = prev;
            if (!prev) mFirst = next;
        }
        if (prev) {
            nn::snd::Voice* next2 = voice->mNext;
            prev->mNext = next2;
            if (!next2) mLast = prev;
        }
    }
    nn::snd::Voice* other = mFirst;
    if (other) {
        while (other->mPriority > priority) {
            nn::snd::Voice* next3 = other->mNext;
            if (!next3) {
                other->mNext = voice;
                voice->mPrev = other;
                voice->mNext = NULL;
                goto L33;
            }
            other = next3;
        }
        nn::snd::Voice* prev2 = other->mPrev;
        voice->mPrev = prev2;
        voice->mNext = other;
        if (prev2) {
            prev2->mNext = voice;
        } else {
            voice->mPrev = NULL;
            mFirst = voice;
        }
        other->mPrev = voice;
        goto L34;
    }
    voice->mPrev = NULL;
    mFirst = voice;
    voice->mNext = NULL;
L33:;
    mLast = voice;
L34:;
    mLock.leave();
}

void nn::snd::VoiceManager::sendParameter()
{
    for (s32 i = 0; i < 0x18; i++) {
        mVoices[i]->mImpl->sendParameter();
    }
}

void nn::snd::VoiceManager::resendParameter()
{
    for (s32 i = 0; i < 0x18; i++) {
        mVoices[i]->mImpl->resendParameter();
    }
}

// From the most important voice on: starts those that the DSP still has the time for and takes the others away from their owners.
void nn::snd::VoiceManager::distributeCycles(s32 cycleLimit, s32 frameCycles)
{
    s32 cyclesLeft = mSubtractsOverrun == 1 && frameCycles - 0x9FFC4 > 0 ? cycleLimit - (frameCycles - 0x9FFC4) : cycleLimit;
    mLock.enter();
    nn::snd::Voice* voice = mFirst;
    while (voice) {
        nn::snd::VoiceImpl* impl = voice->mImpl;
        if (impl->mState == cSndVoiceState_Play && impl->mFirstBuffer) {
            s32 dspCycles = impl->mDspCycles;
            if (dspCycles > cyclesLeft && voice->mPriority != 0x7FFF) {
                if ((mUsedMask & lsl(1, voice->mId)) != 0) {
                    if (voice->mState != cSndVoiceState_Stop) voice->setState(cSndVoiceState_Stop);
                    mLock.enter();
                    nn::snd::Voice* prev = voice->mPrev;
                    nn::snd::Voice* next = voice->mNext;
                    if (((s32)prev | (s32)next) == 0) {
                        mFirst = NULL;
                        mLast = NULL;
                    } else {
                        if (next) {
                            next->mPrev = prev;
                            if (!prev) mFirst = next;
                        }
                        if (prev) {
                            nn::snd::Voice* next2 = voice->mNext;
                            prev->mNext = next2;
                            if (!next2) mLast = prev;
                        }
                    }
                    mUsedMask &= ~lsl(1, voice->mId);
                    mUsedCount--;
                    mLock.leave();
                }
                s32 callback = voice->mCallback;
                if (callback != 0) ((void (*)(s32, s32))callback)((s32)voice, voice->mCallbackArg);
            } else {
                voice->mImpl->sendSyncCount();
                nn::snd::VoiceImpl* impl2 = voice->mImpl;
                if (!impl2->mIsPlaying) impl2->start();
                cyclesLeft -= dspCycles;
            }
        }
        voice = voice->mNext;
    }
    mLock.leave();
}

void nn::snd::VoiceManager::sendWaveBuffers()
{
    for (s32 i = 0; i < 0x18; i++) {
        mVoices[i]->mImpl->sendWaveBuffersIfPlaying();
    }
}
