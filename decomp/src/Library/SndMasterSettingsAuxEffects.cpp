#include "Library/SndMasterSettingsAuxEffects.hpp"

#include "Library/OsLightEvent.hpp"
#include "Library/SndDspInterface.hpp"
#include "Library/SndSoftwareDelay.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Library/ThreadParam.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/AudioRenderer.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern s32 data_00716160;
extern nn::snd::SoundThread sSndSoundThread;
extern s32 data_007A1CA4;
extern s32 data_007A1CE4;
extern s32 data_007A1CEC;

bool nn::snd::MasterSettings::setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay)
{
    if (!delay) return false;
    mLock.enter();
    s32 v3 = (s32)((u8*)this + bus * 8);
    nn::snd::SoftwareDelay* softwareDelay = (nn::snd::SoftwareDelay*)field<s32>(v3, 0x34);
    if (softwareDelay) softwareDelay->finalize();
    nn::snd::SoftwareReverb* softwareReverb = (nn::snd::SoftwareReverb*)field<s32>(v3, 0x38);
    if (softwareReverb) softwareReverb->finalize();
    field<s32>(v3, 0x34) = 0;
    field<s32>(v3, 0x38) = 0;
    sDspMasterSettings.setAuxEnabled(bus, false);
    mLock.leave();
    mLock.enter();
    field<s32>(v3, 0x34) = (s32)delay;
    delay->reset();
    sDspMasterSettings.setAuxEnabled(bus, true);
    mLock.leave();
    return true;
}

bool nn::snd::MasterSettings::setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb)
{
    if (!reverb) return false;
    mLock.enter();
    s32 v3 = (s32)((u8*)this + bus * 8);
    nn::snd::SoftwareDelay* softwareDelay = (nn::snd::SoftwareDelay*)field<s32>(v3, 0x34);
    if (softwareDelay) softwareDelay->finalize();
    nn::snd::SoftwareReverb* softwareReverb = (nn::snd::SoftwareReverb*)field<s32>(v3, 0x38);
    if (softwareReverb) softwareReverb->finalize();
    field<s32>(v3, 0x34) = 0;
    field<s32>(v3, 0x38) = 0;
    sDspMasterSettings.setAuxEnabled(bus, false);
    mLock.leave();
    mLock.enter();
    field<s32>(v3, 0x38) = (s32)reverb;
    reverb->reset();
    sDspMasterSettings.setAuxEnabled(bus, true);
    mLock.leave();
    return true;
}

nn::snd::MasterSettings::~MasterSettings()
{

}

void nn::snd::OutputCapture::append(s32 samples, s32 sampleNum)
{
    memcpy((void*)(mBuffer + (mPosition << 2)), (void*)samples, sampleNum << 2);
    s32 position = mPosition + sampleNum;
    s32 capacity = mCapacity;
    mPosition = position;
    if (position >= capacity) mPosition = 0;
}

nn::snd::SoundThread* nn::snd::SoundThread::getInstance()
{
    if ((data_00716160 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00716160) != 0) {
        (s32&)sSndSoundThread = 0;
        data_007A1CA4 = 0;
        sSndSoundThread.mThread.mHandle = 0;
        sSndSoundThread.mThread.mIsJoined = true;
        sSndSoundThread.mAuxThread.mHandle = 0;
        sSndSoundThread.mAuxThread.mIsJoined = true;
        sSndSoundThread.mLock.mLock = 0;
        sSndSoundThread.mLock.mOwner = 0;
        sSndSoundThread.mLock.mLockCount = -1;
        sSndSoundThread.mAuxStartEvent.unk0 = 0;
        data_007A1CE4 = 0;
        sSndSoundThread.mAuxDoneEvent.unk0 = 0;
        data_007A1CEC = 0;
        sSndSoundThread.mIsCreated = false;
        sSndSoundThread.mIsAuxCreated = false;
        sSndSoundThread.mIsTickEnabled = false;
        sSndSoundThread.mCore = 0;
    }
    return &sSndSoundThread;
}

s32 nn::snd::SoundThread::create(s32 userCallback, s32 userCallbackArg, s32 stack, s32 stackSize, s32 priority, u8 core)
{
    s32 b38[4];
    s32 b28[2];
    s32 v2;
    s32 threadPriority = priority;
    if (mIsCreated) {
        v2 = 0x820ABF9;
    } else {
        bool v3 = nn::applet::isSystemApplet();
        if (v3 && core == 1) threadPriority = 0x5109D500;
        mLock.initialize();
        field<s32>(b38, 0x0) = 4;
        field<s32>(b38, 0x4) = (s32)&nn::os::copyThreadParam;
        field<s32>(b38, 0x8) = (s32)&nn::os::destroyThreadParam;
        field<s32>(b38, 0xC) = (s32)&nn::os::callThreadFunction;
        field<s32>(b28, 0x0) = 0;
        s32 threadResult = nn::os::startThread((s32)&mThread, (s32)b38, (s32)&nn::snd::SoundThread::threadFunction, (s32)b28, stack + stackSize, threadPriority, core, 0);
        if ((threadResult & 0x7E00000) != 0x600000 && (s32)((u32)threadResult >> 0x1F) != 0) nn::err::handleFailure(threadResult);
        if ((threadResult & (s32)0x80000000) < 0) {
            mLock.mLockCount = -1;
        } else {
            mFrameCallback = 0;
            mIsCreated = true;
            mFrameCallbackArg = 0;
            mUserCallback = userCallback;
            mUserCallbackArg = userCallbackArg;
            sDspInterface.mCallsAuxCallbacks = core == 0 ? 1 : 0;
            field<s32>(this, 0x0) = 0;
            field<s32>(this, 0x4) = 0;
            mCore = core;
        }
        v2 = threadResult;
    }
    return v2;
}
