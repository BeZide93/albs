#include "Sound/AudioRenderer.hpp"

#include "Heap/DeleteArray.hpp"
#include "Heap/Heap.hpp"
#include "Library/Applet.hpp"
#include "Library/AppletSleep.hpp"
#include "Library/DspSession.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ServiceManager.hpp"
#include "Library/SndAuxReturnVolume.hpp"
#include "Library/SndDspInterface.hpp"
#include "Library/SndDspInterfaceVoice.hpp"
#include "Library/SndFxDelay.hpp"
#include "Library/SndFxReverb.hpp"
#include "Library/SndMasterSettingsAuxEffects.hpp"
#include "Library/SndOutputMode.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Library/SndSleepCallbacks.hpp"
#include "Library/SndSoftwareDelay.hpp"
#include "Library/SndSoftwareReverbConstructor.hpp"
#include "Library/SndVoiceImpl.hpp"
#include "Library/SndVoiceManager.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/SndVoiceState.hpp"
#include "Library/SndWaveBufferStatus.hpp"
#include "Library/Sound/DspConfig.hpp"
#include "Library/Sound/FxReverbFilterSize.hpp"
#include "Library/ThreadParam.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/ThreadSync.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/AudioFxDspDelay.hpp"
#include "Sound/AudioFxDspReverb.hpp"
#include "Sound/AudioFxKind.hpp"
#include "Sound/AudioFxObjectCtr.hpp"
#include "Sound/BasicSoundPlayer.hpp"
#include "Sound/BiquadFilterBpf2048.hpp"
#include "Sound/Channel.hpp"
#include "Sound/CurveLfoValue.hpp"
#include "Sound/DriverCommandId.hpp"
#include "Sound/EnvStatus.hpp"
#include "Sound/LfoTarget.hpp"
#include "Sound/MultiVoiceManagerAlloc.hpp"
#include "Sound/MultiVoicePlaying.hpp"
#include "Sound/MultiVoiceWaveBuffer.hpp"
#include "Sound/S_007A3B1C.hpp"
#include "Sound/SequenceSoundPlayer.hpp"
#include "Sound/SequenceSoundPlayerTracks.hpp"
#include "Sound/SequenceSoundPlayerUpdate.hpp"
#include "Sound/SequenceTrack.hpp"
#include "Sound/SoundArchiveFileReader.hpp"
#include "Sound/SoundPlayer.hpp"
#include "Sound/SoundThreadCallbacks.hpp"
#include "Sound/SoundThreadProfile.hpp"
#include "Sound/SoundUtil.hpp"
#include "Sound/StreamBufferPool.hpp"
#include "Sound/StreamDataLoadTask.hpp"
#include "Sound/StreamHeaderLoadTask.hpp"
#include "Sound/StreamSoundPlayer.hpp"
#include "Sound/StreamTrackData.hpp"
#include "Sound/TaskManager.hpp"
#include "Sound/TaskThread.hpp"
#include "Sound/WaveArchiveFileReader.hpp"
#include "Sound/WaveSoundLoadInfo.hpp"
#include "Sound/WaveSoundPlayer.hpp"
#include "Sound/WaveSoundPlayerUpdate.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

void func_003DBC34();
void func_0040E860();
void func_0041D754();
extern s32 data_006B4788;
extern u8 data_006F0900[];
extern u8 data_006F5778[];
extern bool sIsSndParameterSent;
extern bool sIsSoundThreadCreated;
extern bool sIsSoundSystemInitialized;
extern bool sIsDriverCommandInitialized;
extern s32 sDspInterruptMask;
extern u8 data_007158F8[];
extern s32 data_00716498;
extern s32 data_007164A0;
extern s32 data_007164BC;
extern s32 data_007164C4;
extern s32 data_007164D4;
extern u8 data_0071679C[];
extern s32 data_007A3558;
extern s32 data_007A355C;
extern s32 data_007A3560;
extern s32 data_007A3564;
extern u8 data_007A3568;
extern s32 data_007A356C;
extern nw::snd::internal::DriverCommandManager sTaskDriverCommandManager;
extern S_007A3B1C* data_007A3B1C;
extern u8 data_007A3D3C[];
extern u8 data_007A3D44[];
extern u8 data_007A3DA0;
extern s32 data_007A3DA8;
extern s32 data_007A3DAC;
extern s32 data_007A3DB0;
extern s32 data_007A3DB4;
extern s32 data_007A3DB8;
extern nw::snd::internal::driver::SoundThread sSoundThread;
extern s32 data_007A80EC;
extern u8 data_007A80F0;
extern s32 data_007A80F4;
extern s32 data_007A80F8;
extern s32 data_007A80FC;
extern u8 data_007A8100;
extern u8 data_007A8101;
extern u8 data_007A8708[];

sead::AudioRenderer::AudioRenderer()
{
    mSoundThreadPriority = 4;
    mTaskThreadPriority = 3;
    mSoundThreadStackSize = 0x4000;
    mHeap = NULL;
    mTaskThreadStackSize = 0x4000;
    mWork = NULL;
    mWorkSize = 0;
    unk4 = (s32)data_006F5778;
    mSoundThreadCore = 0;
    mCreatesSoundThread = true;
    mIsProfiling = false;
    mProfileNum = -1;
    mCreatesAuxThread = true;
    mParam.mSoundThreadPriority = 4;
    mParam.mSoundThreadCommandSize = 0x20000;
    mParam.mSoundThreadCore = 0;
    mParam.mSoundThreadStackSize = 0x4000;
    mParam.mTaskThreadCommandSize = 0x2000;
    mParam.mTaskThreadPriority = 3;
    mParam.mTaskThreadStackSize = 0x4000;
    mParam.mCreatesSoundThread = true;
    mParam.mIsProfiling = false;
    mParam.mCreatesAuxThread = true;
    mParam.mProfileNum = -1;
    mIsInitialized = false;
    mCommandWork = NULL;
    mIsOnlyCommandsInitialized = false;
    mIsSoundSystemInitialized = false;
    unk64 = (s32)&unk60;
    unk68 = 0;
    unk60 = (s32)&unk60;
    unk6C = -1;
    unk6C = 4;
}

void nn::snd::VoiceManager::initialize()
{
    mFirst = NULL;
    mLast = NULL;
    mUsedMask = 0;
    mUsedCount = 0;
    mSubtractsOverrun = false;
    mLock.initialize();
}

void nn::os::CriticalSection::initialize()
{
    nn::os::initializeSimpleLock(&mLock);
    mOwner = 0;
    mLockCount = 0;
}

void nw::snd::internal::TaskManager::initialize()
{
    mLock.initialize();
    mQueue.init((s32*)((u8*)this + 0x6C), 32);
}

void sead::BlockingQueue::init(s32* buffer, s32 capacity)
{
    s32 v4;
    s32 v6;
    s32 v8;
    s32 v10;
    s32 v12;
    s32 v2;
    mBuffer = buffer;
    mCapacity = capacity;
    mFirst = 0;
    mNum = 0;
    do {
        s32 v = ldrex((s32)&mWaitingPopNum);
        v2 = strex(0, (s32)&mWaitingPopNum);
    } while (v2 != 0);
    do {
        s32 v3 = ldrex((s32)&mWaitingPushNum);
        v4 = strex(0, (s32)&mWaitingPushNum);
    } while (v4 != 0);
    do {
        s32 v5 = ldrex((s32)&mItemSemaphore);
        v6 = strex(0, (s32)&mItemSemaphore);
    } while (v6 != 0);
    do {
        s32 v7 = ldrexh((s32)&mItemSemaphore.mWaitingNum);
        v8 = strexh((s16)0, (s32)&mItemSemaphore.mWaitingNum);
    } while (v8 != 0);
    mItemSemaphore.mMaxCount = 0x7FFF;
    do {
        s32 v9 = ldrex((s32)&mRoomSemaphore);
        v10 = strex(0, (s32)&mRoomSemaphore);
    } while (v10 != 0);
    do {
        s32 v11 = ldrexh((s32)&mRoomSemaphore.mWaitingNum);
        v12 = strexh((s16)0, (s32)&mRoomSemaphore.mWaitingNum);
    } while (v12 != 0);
    mRoomSemaphore.mMaxCount = 0x7FFF;
    mLock.initialize();
}

s32 nn::dsp::initialize()
{
    s32 v;
    if (sDspSession != 0) {
        v = 0;
    } else {
        v = nn::srv::initialize();
        if ((s32)((u32)v >> 0x1F) == 0) {
            v = nn::srv::getServiceHandle(&sDspServiceHandle, "dsp::DSP", getStringLength("dsp::DSP"), 0);
            if ((s32)((u32)v >> 0x1F) == 0) {
                sDspSession = (s32)data_007158F8;
                (s32&)data_007158F8 = sDspServiceHandle;
                s32 i = 0;
                s32 j = 8;
                s32 v4 = i;
                do {
                    ((s32*)&sDspFinalizeCallbacks)[i] = v4;
                    ((s32*)&sDspWakeUpCallbacks)[i] = v4;
                    ((s32*)&sDspSleepCallbacks)[i] = v4;
                    j--;
                    i++;
                } while (j != 0);
                sIsDspComponentLoaded = v4;
                sDspComponent = v4;
                sDspComponentSize = v4;
                sDspProgramMask = v4;
                sDspDataMask = v4;
                sIsDspSleeping = v4;
                nn::applet::addSleepAcceptedCallback(&sDspSleepAcceptedCallback);
                v = v4;
            }
        }
    }
    return v;
}

s32 nn::dsp::setSemaphore(u16 mask)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdSetSemaphore((s32*)sDspSession2, mask);
}

void nn::dsp::flushBuffer(S_003D2908* address, s32 size)
{
    nn::dsp::flushDataCache((s32)address, size);
}

s32 nn::dsp::flushDataCache(s32 address, s32 size)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdFlushDataCache((s32*)sDspSession2, data_006B4788, address, size);
}

s32 nn::dsp::isRecvDataReady(u16 index, u8* isReady)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdRecvDataIsReady((s32*)sDspSession2, index, isReady);
}

s32 nn::dsp::unloadComponent()
{
    s32 v = 0;
    if (sIsDspComponentLoaded) {
        v = nn::dsp::cmdUnloadComponent((s32*)sDspSession);
        sIsDspComponentLoaded = false;
    }
    return v;
}

s32 nn::dsp::writePipe(s32 pipe, void* data, s32 size)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdWriteProcessPipe((s32*)sDspSession2, pipe, (s32)data, size);
}

s32 nn::dsp::readPipe(s32 pipe, void* buffer, s32 size, u16* readSize)
{
    s32 v = (s32)(s32)0xC8A0A7F8;
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) {
        *readSize = 0;
    } else {
        v = nn::dsp::cmdReadPipeIfPossible((s32*)sDspSession2, pipe, 0, (s32)buffer, size, (s32)readSize);
    }
    return v;
}

s32 nn::dsp::loadDefaultComponent()
{
    sDspComponent = (s32)data_0071679C;
    sDspComponentSize = 0xC288;
    sDspProgramMask = 0xFF;
    sDspDataMask = 0xFF;
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 != 0 && !sIsDspComponentLoaded) return nn::dsp::cmdLoadComponent((s32*)sDspSession2, (void*)data_0071679C, 0xC288, 0xFF, 0xFF, &sIsDspComponentLoaded);
    return (s32)(s32)0xC8A0A7FC;
}

s32 nn::dsp::setSemaphoreMask(u16 mask)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdSetSemaphoreMask((s32*)sDspSession2, mask);
}

s32 nn::dsp::getSemaphoreEvent(s32* event)
{
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 == 0) return (s32)(s32)0xC8A0A7F8;
    return nn::dsp::cmdGetSemaphoreEventHandle((s32*)sDspSession2, event);
}

s32 nn::dsp::registerInterruptEvent(s32 event, s32 interrupt, s32 pipe)
{
    s32 v5;
    s32 v = (s32)(s32)0xC8A0A7F8;
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 != 0) {
        s32 v2 = lsl(1, interrupt + pipe);
        s32 v3 = sDspInterruptMask & v2;
        if (event == 0) {
            if (v3 == 0) return v;
            v = nn::dsp::cmdRegisterInterruptEvents((s32*)sDspSession2, event, interrupt, pipe);
            v5 = sDspInterruptMask & ~v2;
        } else {
            if (v3 != 0) return v;
            v = nn::dsp::cmdRegisterInterruptEvents((s32*)sDspSession2, event, interrupt, pipe);
            v5 = sDspInterruptMask | v2;
        }
        sDspInterruptMask = v5;
    }
    return v;
}

bool nn::dsp::unregisterSleepCallbacks(s32 sleep)
{
    s32 i = 0;
    while (((s32*)&sDspSleepCallbacks)[i] != sleep) {
        i++;
        if (i >= 8) return false;
    }
    ((s32*)&sDspSleepCallbacks)[i] = 0;
    ((s32*)&sDspWakeUpCallbacks)[i] = 0;
    ((s32*)&sDspFinalizeCallbacks)[i] = 0;
    return true;
}

bool nn::dsp::registerSleepCallbacks(s32 sleep, s32 wakeUp, s32 orderToWaitForFinalize)
{
    for (s32 i = 0; i < 8; i++) {
        if (((s32*)&sDspSleepCallbacks)[i] == 0) {
            ((s32*)&sDspSleepCallbacks)[i] = sleep;
            ((s32*)&sDspWakeUpCallbacks)[i] = wakeUp;
            ((s32*)&sDspFinalizeCallbacks)[i] = orderToWaitForFinalize;
            return true;
        }
    }
    return false;
}

s32 nn::dsp::convertAddressFromDsp(s32 dspAddress, s32* address)
{
    *address = -1;
    s32 sDspSession2 = sDspSession;
    if (sDspSession2 != 0) nn::dsp::cmdConvertProcessAddressFromDspDram((s32*)sDspSession2, dspAddress, address);
    return (s32)(s32)0xC8A0A7F8;
}

void nn::dsp::sleep_003D2C98()
{
    s32 v = sIsDspComponentLoaded & ~sIsDspSleeping;
    if (v != 0) {
        for (s32 i = 0; i < 8; i++) {
            s32 v2 = ((s32*)&sDspSleepCallbacks)[i];
            if (v2 != 0) ((void (*)())v2)();
        }
        if (sIsDspComponentLoaded) {
            nn::dsp::cmdUnloadComponent((s32*)sDspSession);
            sIsDspComponentLoaded = false;
        }
        v = 1;
        sIsDspSleeping = true;
    }
    sIsDspWakeUpPending = v;
}

s32 nn::dsp::cmdSetSemaphore(s32* session, u16 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x70040;
    field<u16>(tls(), 0x84) = mask;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::dsp::cmdFlushDataCache(s32* session, s32 process, s32 address, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x130082;
    field<s32>(tls(), 0x90) = process;
    field<s32>(tls(), 0x84) = address;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::dsp::cmdRecvDataIsReady(s32* session, u16 index, u8* isReady)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x20040;
    field<u16>(tls(), 0x84) = index;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        *isReady = field<u8>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::dsp::cmdSetSemaphoreMask(s32* session, u16 mask)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x170040;
    field<u16>(tls(), 0x84) = mask;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::dsp::cmdWriteProcessPipe(s32* session, s32 pipe, s32 data, s32 size)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xD0082;
    field<s32>(tls(), 0x84) = pipe;
    field<s32>(tls(), 0x88) = size;
    field<s32>(tls(), 0x8C) = 0x400 | size << 0xE | 2;
    field<s32>(tls(), 0x90) = data;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::dsp::cmdReadPipeIfPossible(s32* session, s32 pipe, s32 peer, s32 buffer, s32 size, s32 readSize)
{
    s32 args[] = { size, readSize };
    s32 v6;
    s32 v = field<s32>(args, 0x4);
    field<s32>(tls(), 0x80) = 0x1000C0;
    field<s32>(tls(), 0x84) = pipe;
    field<s32>(tls(), 0x88) = peer;
    u16 v2 = field<u16>(args, 0x0);
    field<u16>(tls(), 0x8C) = v2;
    s32 v3 = field<s32>(tls(), 0x180);
    s32 v4 = field<s32>(tls(), 0x184);
    field<s32>(tls(), 0x180) = 0 | v2 << 0xE | 2;
    field<s32>(tls(), 0x184) = buffer;
    s32 v5 = ::svc<0x32, 0x1>(v6, *session);
    field<s32>(tls(), 0x180) = v3;
    field<s32>(tls(), 0x184) = v4;
    if ((v5 & (s32)0x80000000) >= 0) {
        field<u16>(v, 0x0) = field<u16>(tls(), 0x88);
        v5 = field<s32>(tls(), 0x84);
    }
    return v5;
}

s32 nn::dsp::cmdGetSemaphoreEventHandle(s32* session, s32* event)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x160000;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        *event = field<s32>(tls(), 0x8C);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::dsp::cmdRegisterInterruptEvents(s32* session, s32 event, s32 interrupt, s32 pipe)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x150082;
    field<s32>(tls(), 0x90) = event;
    field<s32>(tls(), 0x84) = interrupt;
    field<s32>(tls(), 0x88) = pipe;
    field<s32>(tls(), 0x8C) = 0;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) v = field<s32>(tls(), 0x84);
    return v;
}

s32 nn::dsp::cmdConvertProcessAddressFromDspDram(s32* session, s32 dspAddress, s32* address)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0xC0040;
    field<s32>(tls(), 0x84) = dspAddress;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        *address = field<s32>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

s32 nn::dsp::cmdRecvData(s32* session, u16 index, u16* data)
{
    s32 v2;
    field<s32>(tls(), 0x80) = 0x10040;
    field<u16>(tls(), 0x84) = index;
    s32 v = ::svc<0x32, 0x1>(v2, *session);
    if ((v & (s32)0x80000000) >= 0) {
        *data = field<u16>(tls(), 0x88);
        v = field<s32>(tls(), 0x84);
    }
    return v;
}

void sead::AudioRenderer::finalizeSdk()
{
    nn::snd::finalize();
    nn::dsp::unloadComponent();
    nn::dsp::finalize();
}

void nn::snd::FxDelay::detach()
{
    nn::snd::FxDelayConfig fxDelayConfig;
    if (mIsBufferAssigned) {
        s8 bus = mBus;
        if (bus == 0 || bus == 1) {
            s32 v = bus;
            s32 v2 = 0;
            if (v != v2) {
                v = bus;
                v2 = 1;
            }
            if (v == v2 && mBuffer != 0 && mBufferSize != 0) {
                fxDelayConfig.mIsEnabled = 0;
                fxDelayConfig.mDirtyFlags = 1;
                s8 bus2 = mBus;
                if ((0 & ~nn::snd::FxManager::getInstance()->setDelay(bus2, &fxDelayConfig)) == 0) mIsEnabled = false;
                if (!mIsEnabled) mDisableFrame = sDspInterface.mFrameCount;
            }
            s8 bus3 = mBus;
            nn::snd::FxManager::getInstance()->release(0, bus3);
            mBus = 0xFF;
        }
        mBuffer = 0;
        mPhysicalAddress = 0;
        mBufferSize = 0;
        mIsBufferAssigned = false;
    }
}

s32 nn::snd::initialize()
{
    s32 v;
    if (sIsSndInitialized) {
        v = 0x820ABF9;
    } else {
        v = nn::srv::initialize();
        if ((s32)((u32)v >> 0x1F) == 0) {
            v = sDspInterface.initialize(false);
            if ((s32)((u32)v >> 0x1F) == 0) {
                s8 v4 = (*(s8*)0x1FF810C0);
                sIsSndHeadphoneConnected = v4;
                sMasterSettings.setHeadphoneConnected(v4);
                sVoiceManager.initialize();
                sMasterSettings.initialize();
                nn::snd::FxManager::getInstance()->initialize();
                nn::dsp::registerSleepCallbacks((s32)&nn::snd::sleep, (s32)&nn::snd::wakeUp, (s32)&nn::snd::orderToWaitForFinalize);
                v = 0;
                sIsSndSleeping = v;
                sIsSndSleepRequested = v;
                sIsSndWaitingForFinalize = v;
                sIsSndParameterSent = true;
                sIsSndInitialized = true;
            }
        }
    }
    return v;
}

void nn::snd::clearAuxEffects(s32 bus)
{
    sMasterSettings.clearAuxEffects(bus);
}

void nn::snd::FxReverb::detach()
{
    nn::snd::FxReverbConfig fxReverbConfig;
    if (mIsBufferAssigned) {
        s8 bus = mBus;
        if (bus == 0 || bus == 1) {
            s32 v = bus;
            s32 v2 = 0;
            if (v != v2) {
                v = bus;
                v2 = 1;
            }
            if (v == v2 && mBuffer != 0 && mBufferSize != 0) {
                fxReverbConfig.mIsEnabled = 0;
                fxReverbConfig.mDirtyFlags = 1;
                s8 bus2 = mBus;
                if ((0 & ~nn::snd::FxManager::getInstance()->setReverb(bus2, &fxReverbConfig)) == 0) mIsEnabled = false;
                if (!mIsEnabled) mDisableFrame = sDspInterface.mFrameCount;
            }
            s8 bus3 = mBus;
            nn::snd::FxManager::getInstance()->release(1, bus3);
            mBus = 0xFF;
        }
        mBuffer = 0;
        mPhysicalAddress = 0;
        mBufferSize = 0;
        mIsBufferAssigned = false;
    }
}

void nn::snd::VoiceManager::finalize()
{
    mLock.mLockCount = -1;
}

void nn::snd::VoiceManager::free(nn::snd::Voice* voice)
{
    if ((mUsedMask & lsl(1, voice->mId)) == 0) return;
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

void func_003DC8EC()
{

}

void nn::snd::MasterSettings::initialize()
{
    s32 b18[1];
    if (!mIsInitialized) {
        mIsInitialized = true;
        sDspMasterSettings.initialize();
        mClippingMode = 1;
        mMasterVolume = 1.0f;
        mMasterVolumeScale = 1.0f;
        mAuxReturnVolumes[0] = 1.0f;
        mAuxReturnVolumes[1] = 1.0f;
        mAuxCallbacks[0] = 0;
        mAuxCallbacks[1] = 0;
        mAuxCallbackArgs[0] = 0;
        mAuxCallbackArgs[1] = 0;
        mIsAuxFrontBypass[0] = false;
        mIsAuxFrontBypass[1] = false;
        mRearRatio = 1.0f;
        mSurroundDepth = 1.0f;
        sDspMasterSettings.reset();
        nn::cfg::initialize();
        s32 v7 = nn::cfg::getConfig(b18, 1, 0x70001);
        nn::cfg::finalize(v7);
        s32 v11 = 1;
        if ((v7 & (s32)0x80000000) >= 0) {
            u8 v12 = field<u8>(b18, 0x0);
            if (v12 == 0) {
                v11 = 0;
            } else if (v12 != 1 && v12 == 2) {
                v11 = 2;
            }
        }
        mOutputMode = (SndOutputMode)v11;
        sDspMasterSettings.setOutputMode((SndOutputMode)v11);
        mDroppedFrameCount = 0;
        mAuxEffects[0].mDelay = NULL;
        mAuxEffects[0].mReverb = NULL;
        mAuxEffects[1].mDelay = NULL;
        mAuxEffects[1].mReverb = NULL;
        mLock.initialize();
    }
}

void nn::snd::MasterSettings::getAuxCallback(s32 bus, s32* outCallback, s32* outArg)
{
    s32 v = (s32)((u8*)this + bus * 4);
    *outCallback = field<s32>(v, 0x14);
    *outArg = field<s32>(v, 0x1C);
}

void nn::snd::MasterSettings::setMasterVolume(f32 volume)
{
    if (!mIsInitialized) return;
    mMasterVolume = volume;
    sDspMasterSettings.setMasterVolume(volume);
}

void nn::snd::MasterSettings::registerAuxCallback(s32 bus, s32 callback, s32 arg)
{
    s32 v = (s32)((u8*)this + bus * 4);
    field<s32>(v, 0x14) = callback;
    field<s32>(v, 0x1C) = arg;
    sDspMasterSettings.setAuxCallback(bus, callback, arg);
}

void nn::snd::MasterSettings::setOutputBufferNum(u16 num)
{
    sDspMasterSettings.setOutputBufferNum(num);
}

void nn::snd::MasterSettings::setHeadphoneConnected(bool isConnected)
{
    mIsHeadphoneConnected = isConnected;
    sDspMasterSettings.setHeadphoneConnected(isConnected);
}

void nn::snd::MasterSettings::finalize()
{
    if (mIsInitialized) {
        sDspMasterSettings.finalize();
        mLock.mLockCount = -1;
        mIsInitialized = false;
    }
}

// The second thread, if it is wanted, runs the effects' callbacks.
s32 nn::snd::SoundThread::start(nn::snd::ThreadParameter* parameter, s32 frameCallback, s32 frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, u8 core)
{
    s32 v = create(userCallback, userCallbackArg, parameter->mStack, parameter->mStackSize, parameter->mPriority, core);
    if ((s32)((u32)v >> 0x1F) == 0) {
        mFrameCallback = frameCallback;
        mFrameCallbackArg = frameCallbackArg;
        if (auxParameter) {
            s32 v3 = createAuxThread(auxParameter->mStack, auxParameter->mStackSize, auxParameter->mPriority);
            if ((v3 & (s32)0x80000000) < 0) {
                finalize();
                v = v3;
                return v;
            }
        }
        return 0;
    }
    return v;
}

void nn::snd::finalizeSoundThread()
{
    nn::snd::SoundThread::getInstance()->finalize();
}

void nn::snd::SoundThread::finalize()
{
    s32 v8;
    s32 v12;
    s32 v18;
    s32 v2;
    if (mIsAuxCreated) {
        mIsAuxRunning = false;
        s32 v = ::svc<0x24, 0xd>(v2, mAuxThread.mHandle, -1, -1);
        if ((s32)((u32)v >> 0x1F) != 0) nn::err::handleFailure(v);
        mAuxThread.mIsJoined = true;
        mAuxThread.join();
        s32 handle = mAuxThread.mHandle;
        if (handle != 0) {
            s32 v7 = ::svc<0x23, 0x1>(v8, handle);
            mAuxThread.mHandle = 0;
        }
        mIsAuxCreated = false;
        set_cp15<7, 10, 0, 4>(0);
        mAuxDoneEvent.signal();
    }
    if (mIsCreated) {
        mIsRunning = false;
        s32 v11 = ::svc<0x24, 0xd>(v12, mThread.mHandle, -1, -1);
        if ((s32)((u32)v11 >> 0x1F) != 0) nn::err::handleFailure(v11);
        mThread.mIsJoined = true;
        mThread.join();
        s32 handle2 = mThread.mHandle;
        if (handle2 != 0) {
            s32 v17 = ::svc<0x23, 0x1>(v18, handle2);
            mThread.mHandle = 0;
        }
        mFrameCallback = 0;
        mUserCallback = 0;
        mCore = 0;
        mLock.mLockCount = -1;
        sDspInterface.mCallsAuxCallbacks = true;
        mIsCreated = false;
    }
}

void nn::snd::SoundThread::threadFunction(nn::snd::SoundThread* thread)
{
    nn::snd::SoundThread::getInstance()->run();
}

void nn::snd::SoundThread::run()
{
    s32 b38;
    s32 b34;
    nn::os::Tick tick;
    s32 b28;
    s32 b24[2];
    s32 v8;
    s32 v10;
    s32 v31;
    mIsRunning = true;
    do {
        s32 v = 0;
        s32 v2 = 0;
        field<s32>(&tick, 0x0) = 0;
        field<s32>(&tick, 0x4) = 0;
        if (!mIsTickEnabled) {
            nn::snd::waitForDspSync();
        } else {
            nn::snd::waitForDspSync(&tick);
            s32 v7 = ::svc<0x28, 0x0>(v8);
            v = v7;
            v2 = v8;
        }
        bool isAuxCreated = mIsAuxCreated;
        s32 v9 = mUserCallback != 0 ? 1 : 0;
        if (!isAuxCreated) {
            v10 = isAuxCreated & (0 | v9);
            if (v10 == 0) goto L33;
        } else {
            sMasterSettings.getAuxCallback(0, &b38, &b28);
            sMasterSettings.getAuxCallback(1, &b34, (s32*)b24);
            s32 v11 = b38 | b34;
            if (v11 != 0) {
                v10 = isAuxCreated & (1 | v9);
                if (v10 == 0) goto L33;
            } else {
                v10 = isAuxCreated & (v11 | v9);
                if (v10 == 0) goto L33;
            }
        }
        set_cp15<7, 10, 0, 4>(0);
        mAuxStartEvent.signal();
    L33:;
        if (mCore == 0) {
            s32 userCallback = mUserCallback;
            if (userCallback != 0) ((void (*)(s32))userCallback)(mUserCallbackArg);
        }
        if (mFrameCallback != 0) {
            mLock.enter();
            ((void (*)(s32))mFrameCallback)(mFrameCallbackArg);
            mLock.leave();
        }
        if (v10 != 0) mAuxDoneEvent.wait();
        mLock.enter();
        nn::snd::sendParameterToDsp();
        mLock.leave();
        if (mIsTickEnabled) {
            s32 v30 = ::svc<0x28, 0x0>(v31);
            s32 v32 = field<s32>(&tick, 0x0);
            field<s32>(this, 0x4) = field<s32>(&tick, 0x4) + (v31 - v2 - (((u32)v30 >= (u32)v) ^ 1)) + ((u32)(v32 + (v30 - v)) < (u32)(v30 - v));
            field<s32>(this, 0x0) = v32 + (v30 - v);
        }
    } while (mIsRunning);
}

s32 nn::snd::SoundThread::createAuxThread(s32 stack, s32 stackSize, s32 priority)
{
    s32 b28[4];
    s32 b18;
    s32 v = (s32)(s32)0xE0E0ABEE;
    if (mIsCreated) {
        if (mIsAuxCreated) {
            v = 0x820ABF9;
        } else if (mCore == 1) {
            mAuxDoneEvent.initialize(false);
            mAuxStartEvent.initialize(false);
            field<s32>(b28, 0x0) = 4;
            b18 = 0;
            field<s32>(b28, 0x4) = (s32)&nn::os::copyThreadParam;
            field<s32>(b28, 0x8) = (s32)&nn::os::destroyThreadParam;
            field<s32>(b28, 0xC) = (s32)&nn::os::callThreadFunction;
            s32 v6 = nn::os::startThread((s32)&mAuxThread, (s32)b28, (s32)&nn::snd::SoundThread::auxThreadFunction, (s32)&b18, stack + stackSize, priority, 0, 0);
            if ((v6 & 0x7E00000) != 0x600000 && (s32)((u32)v6 >> 0x1F) != 0) nn::err::handleFailure(v6);
            v = v6;
            mIsAuxCreated = (u32)v6 >> 0x1F ^ 1;
        }
    }
    return v;
}

nn::snd::SoundThread* nn::snd::enableSoundThreadTickCounter(bool isEnabled)
{
    nn::snd::SoundThread* instance = nn::snd::SoundThread::getInstance();
    instance->setTickEnabled(isEnabled);
    return instance;
}

void nn::snd::SoundThread::setTickEnabled(bool isEnabled)
{
    if (mCore == 0) mIsTickEnabled = isEnabled;
}

nn::snd::SoundThread* nn::snd::SoundThread::destruct()
{
    s32 v8;
    s32 v4;
    mAuxThread.join();
    s32 handle = mAuxThread.mHandle;
    if (handle != 0) {
        s32 v3 = ::svc<0x23, 0x1>(v4, handle);
        mAuxThread.mHandle = 0;
    }
    mThread.join();
    s32 handle2 = mThread.mHandle;
    if (handle2 != 0) {
        s32 v7 = ::svc<0x23, 0x1>(v8, handle2);
        mThread.mHandle = 0;
    }
    return this;
}

void nn::snd::getAuxCallback(s32 bus, s32* outCallback, s32* outArg)
{
    sMasterSettings.getAuxCallback(bus, outCallback, outArg);
}

void nn::snd::waitForDspSync(nn::os::Tick* outTicks)
{
    s32 r1;
    s32 v17;
    s32 v21;
    s32 v9;
    s32 v13;
    if (sIsSndSleepRequested) {
        if (sDspInterface.waitForSync(r1, 0x952B80, 0)) {
            s32 v16 = ::svc<0x28, 0x0>(v17);
            sDspInterface.updateStatus();
            sIsSndParameterSent = false;
            s32 v20 = ::svc<0x28, 0x0>(v21);
            field<s32>(outTicks, 0x4) = v21 - v17 - (((u32)v20 >= (u32)v16) ^ 1);
            field<s32>(outTicks, 0x0) = v20 - v16;
            return;
        }
        sIsSndSleeping = true;
    }
    if (sIsSndSleeping) {
        sSndWakeUpEvent.wait();
        sSndWakeUpEvent.clearSignal();
    }
    if (sIsSndWaitingForFinalize) {
        nn::os::sleepThread(0x4A95C0, 0);
        return;
    }
    sDspInterface.waitForSync();
    s32 v8 = ::svc<0x28, 0x0>(v9);
    sDspInterface.updateStatus();
    sIsSndParameterSent = false;
    s32 v12 = ::svc<0x28, 0x0>(v13);
    field<s32>(outTicks, 0x0) = v12 - v8;
    field<s32>(outTicks, 0x4) = v13 - v9 - (((u32)v12 >= (u32)v8) ^ 1);
}

void nn::snd::waitForDspSync()
{
    s32 r1;
    if (sIsSndSleepRequested) {
        if (sDspInterface.waitForSync(r1, 0x952B80, 0)) goto LE;
        sIsSndSleeping = true;
    }
    if (sIsSndSleeping) {
        sSndWakeUpEvent.wait();
        sSndWakeUpEvent.clearSignal();
    }
    if (sIsSndWaitingForFinalize) {
        nn::os::sleepThread(0x4A95C0, 0);
        return;
    }
    sDspInterface.waitForSync();
LE:;
    sDspInterface.updateStatus();
    sIsSndParameterSent = false;
}

void nn::snd::decodeAdpcm(s32 data, s32 outSamples, s32 coefs, nn::snd::AdpcmContext* context, s32 sampleNum)
{
    s32 b68[13];
    u8 r7;
    s32 out = outSamples;
    s32 samplesLeft = sampleNum;
    s32 previousSample = context->mPreviousSample;
    s32 secondPreviousSample = context->mSecondPreviousSample;
    while (samplesLeft > 0) {
        r7 = field<u8>(data, 0x0);
        s32 codes = data + 1;
        s32 scale = r7 & 0xF;
        s32 v5 = (s32)b68;
        s32 v6 = coefs + (r7 >> 4 << 2);
        s32 i = 7;
        s16 coef1 = field<s16>(v6, 0x0);
        s16 coef2 = field<s16>(v6, 0x2);
        s32 v9 = codes;
        do {
            i--;
            u8 v10 = field<u8>(v9, 0x0);
            v9++;
            field<u16>(v5, 0x0) = v10 >> 4;
            field<u16>(v5, 0x2) = v10 & 0xF;
            v5 += 4;
        } while (i != 0);
        data = codes + 7;
        s32 blockSampleNum = 0xE;
        if (samplesLeft >= 0xE) {
            samplesLeft -= 0xE;
        } else {
            blockSampleNum = samplesLeft;
            s32 v12 = samplesLeft;
            samplesLeft = 0;
            if (v12 <= 0) break;
        }
        s32 v13 = out;
        s32 v14 = (s32)b68;
        s32 v15 = blockSampleNum;
        do {
            u16 v16 = field<u16>(v14, 0x0);
            v14 += 2;
            s32 sample = (s16)secondPreviousSample * (s16)coef2 + (s16)previousSample * (s16)coef1 + asr(v16 << 0x1C, 0x11 - scale) + 0x400 >> 0xB;
            if (sample < -0x8000) {
                sample = -0x8000;
            } else if (sample >= 0x8000) {
                sample = 0x7FFF;
            }
            secondPreviousSample = previousSample;
            v15--;
            field<u16>(v13, 0x0) = sample;
            v13 += 2;
            previousSample = (s16)sample;
        } while (v15 != 0);
        out = out + (blockSampleNum << 1);
    }
    context->mPredictorScale = r7;
    context->mPreviousSample = previousSample;
    context->mSecondPreviousSample = secondPreviousSample;
}

void nn::snd::setMasterVolume(f32 volume)
{
    sMasterSettings.setMasterVolume(volume);
}

void nn::snd::clearAuxCallback(s32 bus)
{
    sMasterSettings.clearAuxCallback(bus);
}

void nn::snd::FxManager::initialize()
{
    mIsDelayUsed[0] = false;
    mIsDelayEnabled[0] = false;
    unk8 = 0;
    mIsReverbUsed[0] = false;
    mIsReverbEnabled[0] = false;
    unkA = 0;
    mIsDelayUsed[1] = false;
    mIsDelayEnabled[1] = false;
    unk9 = 0;
    mIsReverbUsed[1] = false;
    mIsReverbEnabled[1] = false;
    unkB = 0;
    nn::snd::initializeFxConfigs(nn::snd::getFxConfigs());
}

void nn::snd::initializeFxConfigs(s32 configs)
{
    s32 b204c[1];
    s32 b2044[1];
    s32 b2040[1];
    s32 b2034[1];
    s32 b2030[1];
    s32 b202c[1];
    s32 b2028[1];
    s32 b2024[1];
    s32 b2020[1];
    s32 b104c[1];
    u16 b1044;
    u16 b1040;
    u16 b1034;
    u16 b1030;
    u16 b102c;
    u16 b1028;
    u16 b1024;
    u16 b1020;
    nn::snd::FxReverbConfig fxReverbConfig;
    s32 v;
    s32 v2;
    s32 v3;
    s32 v4;
    s32 v5;
    s32 v6;
    s32 i = 0;
    s32 v7 = i;
    do {
        s32 v8 = (s8)i;
        fxReverbConfig.mIsEnabled = v7;
        fxReverbConfig.mDirtyFlags = 1;
        s32 v9 = configs + v8 * 0x14;
        field<u16>(v9, 0x2) = v7;
        if ((fxReverbConfig.mDirtyFlags & 4) != 0) {
            field<u16>(v9, 0x6) = field<u16>(b104c, 0x2);
            field<u16>(v9, 0xC) = b1044;
            field<u16>(v9, 0xE) = field<u16>(b2044, 0x2);
            field<u16>(v9, 0x10) = b1040;
            field<u16>(v9, 0x12) = field<u16>(b2040, 0x2);
        }
        if ((fxReverbConfig.mDirtyFlags & 2) != 0) field<s32>(v9, 0x8) = v;
        sDspInterface.setDelay(v8, (nn::snd::FxDelayConfig*)&fxReverbConfig);
        fxReverbConfig.mIsEnabled = v7;
        fxReverbConfig.mDirtyFlags = 1;
        s32 v12 = configs + v8 * 0x34;
        field<u16>(v12, 0x2A) = v7;
        if ((fxReverbConfig.mDirtyFlags & 4) != 0) {
            field<u16>(v12, 0x2E) = field<u16>(b204c, 0x2);
            field<u16>(v12, 0x44) = b1034;
            field<u16>(v12, 0x46) = field<u16>(b2034, 0x2);
            field<u16>(v12, 0x48) = b1030;
            field<u16>(v12, 0x4A) = field<u16>(b2030, 0x2);
            field<u16>(v12, 0x4C) = b102c;
            field<u16>(v12, 0x4E) = field<u16>(b202c, 0x2);
            field<u16>(v12, 0x50) = b1028;
            field<u16>(v12, 0x52) = field<u16>(b2028, 0x2);
            field<u16>(v12, 0x54) = b1024;
            field<u16>(v12, 0x56) = field<u16>(b2024, 0x2);
            field<u16>(v12, 0x58) = b1020;
            field<u16>(v12, 0x5A) = field<u16>(b2020, 0x2);
        }
        if ((fxReverbConfig.mDirtyFlags & 2) != 0) {
            field<s32>(v12, 0x30) = v2;
            field<s32>(v12, 0x34) = v3;
            field<s32>(v12, 0x38) = v4;
            field<s32>(v12, 0x3C) = v5;
            field<s32>(v12, 0x40) = v6;
        }
        sDspInterface.setReverb(v8, &fxReverbConfig);
        i++;
    } while (i < 2);
}

s32 nn::snd::getFxConfigs()
{
    return (s32)data_007A8708;
}

void nn::snd::sendFxConfigs(s32 configs)
{
    for (s32 i = 0; i < 2; i++) {
        nn::snd::FxDelayConfig* fxDelayConfig = (nn::snd::FxDelayConfig*)(configs + (s8)i * 0x14);
        fxDelayConfig->mDirtyFlags = 0xFFFF;
        sDspInterface.setDelay((s8)i, fxDelayConfig);
        s32 v3 = configs + (s8)i * 0x34;
        field<u16>(v3, 0x28) = 0xFFFF;
        sDspInterface.setReverb((s8)i, (nn::snd::FxReverbConfig*)(v3 + 0x28));
    }
}

bool nn::snd::FxManager::setDelay(s32 bus, nn::snd::FxDelayConfig* config)
{
    s32 isEnabled = config->mIsEnabled;
    if (isEnabled != 0) isEnabled = 1;
    mIsDelayEnabled[bus] = isEnabled;
    s32 v = nn::snd::getFxConfigs() + bus * 0x14;
    if ((config->mDirtyFlags & 1) != 0) field<u16>(v, 0x2) = config->mIsEnabled;
    if ((config->mDirtyFlags & 4) != 0) {
        field<u16>(v, 0x6) = config->mChannelNum;
        field<u16>(v, 0xC) = config->mDelayFrames;
        field<u16>(v, 0xE) = config->mFeedbackGain;
        field<u16>(v, 0x10) = config->mLowPassCoefs[0];
        field<u16>(v, 0x12) = config->mLowPassCoefs[1];
    }
    if ((config->mDirtyFlags & 2) != 0) field<s32>(v, 0x8) = config->mBufferAddress;
    return sDspInterface.setDelay(bus, config);
}

bool nn::snd::FxManager::setReverb(s32 bus, nn::snd::FxReverbConfig* config)
{
    s32 isEnabled = config->mIsEnabled;
    if (isEnabled != 0) isEnabled = 1;
    mIsReverbEnabled[bus] = isEnabled;
    s32 v = nn::snd::getFxConfigs() + bus * 0x34;
    if ((config->mDirtyFlags & 1) != 0) field<u16>(v, 0x2A) = config->mIsEnabled;
    if ((config->mDirtyFlags & 4) != 0) {
        field<u16>(v, 0x2E) = config->mChannelNum;
        field<u16>(v, 0x44) = config->mEarlyReflectionFrames;
        field<u16>(v, 0x46) = config->mPreDelayFrames;
        field<u16>(v, 0x48) = config->mCombFilterFrames[0];
        field<u16>(v, 0x4A) = config->mCombFilterFrames[1];
        field<u16>(v, 0x4C) = config->mAllPassFilterFrames;
        field<u16>(v, 0x4E) = config->mEarlyGain;
        field<u16>(v, 0x50) = config->mFusedGain;
        field<u16>(v, 0x52) = config->mColoration;
        field<u16>(v, 0x54) = config->mCombFilterGains[0];
        field<u16>(v, 0x56) = config->mCombFilterGains[1];
        field<u16>(v, 0x58) = config->mDampingCoefs[0];
        field<u16>(v, 0x5A) = config->mDampingCoefs[1];
    }
    if ((config->mDirtyFlags & 2) != 0) {
        field<s32>(v, 0x30) = config->mBufferAddresses[0];
        field<s32>(v, 0x34) = config->mBufferAddresses[1];
        field<s32>(v, 0x38) = config->mBufferAddresses[2];
        field<s32>(v, 0x3C) = config->mBufferAddresses[3];
        field<s32>(v, 0x40) = config->mBufferAddresses[4];
    }
    return sDspInterface.setReverb(bus, config);
}

s32 nn::snd::finalizeFxConfigs()
{
    s32 v = nn::snd::getFxConfigs();
    ((nn::snd::FxManager*)v)->finalize();
    return v;
}

// The user's callback, its argument and the core come on the stack.
s32 nn::snd::startSoundThread(nn::snd::ThreadParameter* parameter, s32 frameCallback, nw::snd::internal::driver::SoundThread* frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, u8 coreNo)
{
    return nn::snd::SoundThread::getInstance()->start(parameter, frameCallback, (s32)frameCallbackArg, auxParameter, userCallback, userCallbackArg, coreNo);
}

void nn::snd::DspMasterSettings::initialize()
{
    if (!mIsInitialized) {
        mLock.initialize();
        mIsInitialized = true;
    }
}

void nn::snd::DspMasterSettings::callAuxCallback(s32 bus, s32* samples)
{
    s32 samplePointers[5];
    if (!mIsInitialized) return;
    mLock.enter();
    s32 v3 = (s32)((u8*)this + bus * 4);
    if (field<s32>(v3, 0x14) != 0) {
        field<s32>(samplePointers, 0x0) = (s32)samples;
        field<s32>(samplePointers, 0x4) = (s32)&samples[160];
        field<s32>(samplePointers, 0x8) = (s32)&samples[320];
        field<s32>(samplePointers, 0xC) = (s32)&samples[480];
        ((void (*)(s32, s32, s32))field<s32>(v3, 0x14))((s32)samplePointers, 0xA0, field<s32>(v3, 0x1C));
    }
    mLock.leave();
}

void nn::snd::DspMasterSettings::reset()
{
    if (mIsInitialized) {
        mMasterVolume = 1.0f;
        sDspInterface.setMasterVolume(1.0f * mMasterVolumeScale);
    }
    if (mIsInitialized) {
        mMasterVolumeScale = 1.0f;
        sDspInterface.setMasterVolume(mMasterVolume * 1.0f);
    }
    if (mIsInitialized) {
        mAuxReturnVolumes[0] = 1.0f;
        sDspInterface.setAuxReturnVolume(0, 1.0f);
    }
    if (mIsInitialized) {
        mAuxReturnVolumes[1] = 1.0f;
        sDspInterface.setAuxReturnVolume(1, 1.0f);
    }
    mLock.enter();
    mAuxCallbacks[0] = 0;
    mAuxCallbackArgs[0] = 0;
    sDspInterface.setAuxEnabled(0, mIsAuxEnabled[0]);
    mLock.leave();
    mLock.enter();
    mAuxCallbacks[1] = 0;
    mAuxCallbackArgs[1] = 0;
    sDspInterface.setAuxEnabled(1, mIsAuxEnabled[1]);
    mLock.leave();
    mIsAuxFrontBypass[0] = false;
    sDspInterface.setAuxFrontBypass(0, false);
    mIsAuxFrontBypass[1] = false;
    sDspInterface.setAuxFrontBypass(1, false);
    mRearRatio = 0x8000;
    sDspInterface.setRearRatio(0x8000);
    mSurroundDepth = 1 * 0x7FFF;
    sDspInterface.setSurroundDepth(1 * 0x7FFF);
    if (nn::dsp::isComponentLoaded()) {
        mClippingMode = 1;
        sDspInterface.setClippingMode(1);
    }
    mIsAuxEnabled[0] = false;
    mIsAuxEnabled[1] = false;
    mOutputBufferNum = 2;
    sDspInterface.setOutputBufferNum(2);
    mSyncMode = 0;
    sDspInterface.setSyncMode(0);
}

void nn::snd::DspMasterSettings::setOutputMode(SndOutputMode mode)
{
    if (!nn::dsp::isComponentLoaded()) return;
    mOutputMode = mode;
    sDspInterface.setOutputMode(mode);
}

void nn::snd::DspMasterSettings::setAuxCallback(s32 bus, s32 callback, s32 arg)
{
    mLock.enter();
    s32 v3 = (s32)((u8*)this + bus * 4);
    field<s32>(v3, 0x14) = callback;
    field<s32>(v3, 0x1C) = arg;
    if (callback == 0) {
        sDspInterface.setAuxEnabled(bus, mIsAuxEnabled[bus]);
    } else {
        sDspInterface.setAuxEnabled(bus, true);
    }
    mLock.leave();
}

void nn::snd::DspMasterSettings::setOutputBufferNum(u16 num)
{
    if (num < 2) {
        num = 2;
    } else if (num > 3) {
        num = 3;
    }
    mOutputBufferNum = num;
    sDspInterface.setOutputBufferNum(num);
}

void nn::snd::DspMasterSettings::setHeadphoneConnected(bool isConnected)
{
    sDspInterface.setHeadphoneConnected(isConnected);
}

void nn::snd::DspMasterSettings::finalize()
{
    if (mIsInitialized) {
        mLock.mLockCount = -1;
        mIsInitialized = false;
    }
}

bool nn::snd::isHeadphoneConnected()
{
    return sIsSndHeadphoneConnected;
}

SndOutputMode nn::snd::getOutputMode()
{
    return (SndOutputMode)sMasterSettings.getOutputMode();
}

void nn::snd::sendParameterToDsp()
{
    if (sIsSndSleeping || sIsSndWaitingForFinalize) return;
    if (sIsSndParameterSent) nn::snd::waitForDspSync();
    bool isHeadphoneConnected = *(const bool*)0x1FF810C0; // where the system writes it for every program
    sIsSndHeadphoneConnected = isHeadphoneConnected;
    sMasterSettings.setHeadphoneConnected(isHeadphoneConnected);
    sDspInterface.sendParameter();
    sIsSndParameterSent = true;
}

void nn::snd::registerAuxCallback(s32 bus, s32 callback, s32 arg)
{
    sMasterSettings.registerAuxCallback(bus, callback, arg);
}

void nn::snd::SoundThread::auxThreadFunction()
{
    nn::snd::SoundThread* soundThread = nn::snd::SoundThread::getInstance();
    soundThread->mIsAuxRunning = true;
    do {
        soundThread->mAuxStartEvent.wait();
        s32 userCallback = soundThread->mUserCallback;
        if (userCallback != 0) ((void (*)(s32))userCallback)(soundThread->mUserCallbackArg);
        sMasterSettings.callAuxCallback(0, sDspInterface.mMixBuffers[sDspInterface.mReadSide * 2]);
        sMasterSettings.callAuxCallback(1, sDspInterface.mMixBuffers[sDspInterface.mReadSide * 2 + 1]);
        set_cp15<7, 10, 0, 4>(0);
        soundThread->mAuxDoneEvent.signal();
    } while (soundThread->mIsAuxRunning);
}

void nn::snd::WaveBuffer::initialize()
{
    mData = 0;
    mSampleNum = 0;
    mAdpcmContext = NULL;
    mUserParam = 0;
    field<s32>(this, 0x10) = 0;
    mNext = NULL;
    mStatus = cSndWaveBufferStatus_Free;
}

void sead::AudioRenderer::initializeSdk()
{
    nn::dsp::initialize();
    nn::dsp::loadDefaultComponent();
    nn::snd::initialize();
    sMasterSettings.setOutputBufferNum(3);
}

bool nn::snd::DspInterface::setHeadphoneConnected(bool isConnected)
{
    bool v = nn::dsp::isComponentLoaded();
    if (v) {
        nn::snd::DspConfig* configs = mConfigs[mWriteSide];
        configs->mIsHeadphoneConnected = isConnected;
        configs->mDirtyFlags |= 0x10000000;
        v = true;
    }
    return v;
}

s32 nn::snd::finalize()
{
    bool sIsSndInitialized2 = sIsSndInitialized;
    if (sIsSndInitialized2) {
        sIsSndInitialized = false;
        nn::dsp::unregisterSleepCallbacks((s32)&nn::snd::sleep);
        nn::snd::FxManager::getInstance();
        nn::snd::finalizeFxConfigs();
        sMasterSettings.finalize();
        sVoiceManager.finalize();
        if (!sIsSndWaitingForFinalize) sDspInterface.finalize(false);
        sIsSndInitialized2 = false;
    }
    return sIsSndInitialized2;
}

// The list is sorted by priority.
void nn::applet::addSleepAcceptedCallback(nn::applet::SleepAcceptedCallback* callback)
{
    sSleepAcceptedCallbackLock.enter();
    if (!callback->mPrev && !callback->mNext) {
        nn::applet::SleepAcceptedCallback* sFirstSleepAcceptedCallback2 = sFirstSleepAcceptedCallback;
        if (sFirstSleepAcceptedCallback2 != callback) {
            if (!sFirstSleepAcceptedCallback2) {
                sFirstSleepAcceptedCallback = callback;
                sLastSleepAcceptedCallback = callback;
                callback->mPrev = NULL;
                sSleepAcceptedCallbackLock.leave();
                return;
            }
            s32 v3 = callback->unk10;
            while (sFirstSleepAcceptedCallback2->unk10 <= v3) {
                sFirstSleepAcceptedCallback2 = sFirstSleepAcceptedCallback2->mNext;
                if (!sFirstSleepAcceptedCallback2) {
                    nn::applet::SleepAcceptedCallback* sLastSleepAcceptedCallback2 = sLastSleepAcceptedCallback;
                    sLastSleepAcceptedCallback2->mNext = callback;
                    callback->mPrev = sLastSleepAcceptedCallback2;
                    callback->mNext = NULL;
                    sLastSleepAcceptedCallback = callback;
                    sSleepAcceptedCallbackLock.leave();
                    return;
                }
            }
            nn::applet::SleepAcceptedCallback* prev = sFirstSleepAcceptedCallback2->mPrev;
            callback->mNext = sFirstSleepAcceptedCallback2;
            callback->mPrev = prev;
            nn::applet::SleepAcceptedCallback* prev2 = sFirstSleepAcceptedCallback2->mPrev;
            if (!prev2) {
                sFirstSleepAcceptedCallback = callback;
            } else {
                prev2->mNext = callback;
            }
            sFirstSleepAcceptedCallback2->mPrev = callback;
            sSleepAcceptedCallbackLock.leave();
            return;
        }
    }
    sSleepAcceptedCallbackLock.leave();
}

void nw::snd::initializeSoundSystem(nw::snd::SoundSystemParam* param, u8* work)
{
    u8* memory = work;
    if (!sIsSoundSystemInitialized) {
        sHardwareManager.initialize();
        if (!sIsDriverCommandInitialized) {
            s32 soundThreadCommandSize = param->mSoundThreadCommandSize;
            s32 commandMemorySize = soundThreadCommandSize + param->mTaskThreadCommandSize;
            nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
            instance->initialize(memory, param->mSoundThreadCommandSize);
            nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
            instanceForTaskThread->initialize(&memory[soundThreadCommandSize], param->mTaskThreadCommandSize);
            memory = &memory[commandMemorySize];
            sIsDriverCommandInitialized = true;
        }
        u8* soundThreadStack = NULL;
        u8* auxThreadStack = soundThreadStack;
        if (param->mCreatesSoundThread) {
            s32 soundThreadStackSize = param->mSoundThreadStackSize;
            soundThreadStack = memory;
            memory = &soundThreadStack[soundThreadStackSize];
            if (param->mSoundThreadCore == 1 && param->mCreatesAuxThread) {
                auxThreadStack = memory;
                memory = &auxThreadStack[soundThreadStackSize];
            }
        }
        nw::snd::internal::driver::SoundThread::getInstance()->initialize();
        u8* voiceMemory = &memory[param->mTaskThreadStackSize];
        nw::snd::internal::TaskManager::getInstance()->initialize();
        s32 taskThreadStackSize = param->mTaskThreadStackSize;
        sTaskThreadStack.mAddress = (s32)memory;
        sTaskThreadStack.mSize = taskThreadStackSize;
        u8* channelMemory = &voiceMemory[nw::snd::internal::driver::MultiVoiceManager::getInstance()->getRequiredMemorySize(sMaxVoiceNum)];
        s32 voiceMemorySize = nw::snd::internal::driver::MultiVoiceManager::getInstance()->getRequiredMemorySize(sMaxVoiceNum);
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->initialize((nw::snd::internal::driver::MultiVoice*)voiceMemory, voiceMemorySize);
        u8* profileMemory = &channelMemory[nw::snd::internal::driver::ChannelManager::getInstance()->getRequiredMemorySize(sMaxVoiceNum)];
        s32 channelMemorySize = nw::snd::internal::driver::ChannelManager::getInstance()->getRequiredMemorySize(sMaxVoiceNum);
        nw::snd::internal::driver::ChannelManager::getInstance()->initialize((s32)channelMemory, channelMemorySize);
        nw::snd::internal::driver::initializeSequenceVariables();
        nw::snd::internal::TaskThread* instance47 = nw::snd::internal::TaskThread::getInstance();
        instance47->create(param->mTaskThreadPriority, &sTaskThreadStack);
        if (param->mCreatesSoundThread) {
            nw::snd::internal::driver::SoundThread* instance53 = nw::snd::internal::driver::SoundThread::getInstance();
            s32 soundThreadPriority = param->mSoundThreadPriority;
            s32 soundThreadStackSize2 = param->mSoundThreadStackSize;
            instance53->create((s32)soundThreadStack, soundThreadStackSize2, soundThreadPriority, (s32)auxThreadStack, soundThreadStackSize2, soundThreadPriority, param->mSoundThreadCore, param->mIsProfiling);
        }
        if (param->mIsProfiling && param->mProfileNum > 0) {
            nw::snd::internal::driver::SoundThread* instance59 = nw::snd::internal::driver::SoundThread::getInstance();
            instance59->setProfileBuffer((s32)profileMemory, param->mProfileNum);
        }
        nw::snd::internal::driver::initializeLfoCurves();
        sIsSoundThreadCreated = param->mCreatesSoundThread;
        sIsSoundSystemInitialized = true;
    }
}

bool nw::snd::appendDelay(u8 bus, nn::snd::FxDelay* delay, nn::snd::FxDelayParam* param)
{
    s32 v;
    if (data_007A3D3C[bus * 16] != 0) {
        v = 0;
    } else {
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        nw::snd::internal::Command* command = instance->allocCommand(0xA);
        command->mEndIndex = instance->mWriteIndex;
        command->mId = cDriverCommandId_AppendDelay;
        command->unk10 = bus;
        command->unk14 = (s32)delay;
        copy<4>(&command->unk18, param);
        instance->pushCommand(command);
        v = 1;
    }
    return v;
}

bool nw::snd::appendReverb(u8 bus, nn::snd::FxReverb* reverb, nn::snd::FxReverbParam* param)
{
    s32 v;
    if (data_007A3D44[bus * 16] != 0) {
        v = 0;
    } else {
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        nw::snd::internal::Command* command = instance->allocCommand(0x12);
        command->mEndIndex = instance->mWriteIndex;
        command->mId = cDriverCommandId_AppendReverb;
        command->unk10 = bus;
        command->unk14 = (s32)reverb;
        f32 fusedTime = flt(param->mFusedTime);
        f32 preDelayTime = flt(param->mPreDelayTime);
        f32 coloration = param->mColoration;
        f32 damping = param->mDamping;
        f32 filterSize = flt((s32)param->mFilterSize);
        f32 earlyGain = param->mEarlyGain;
        f32 fusedGain = param->mFusedGain;
        command->unk18 = flt(param->mEarlyReflectionTime);
        command->unk1C = fusedTime;
        command->unk20 = preDelayTime;
        command->unk24 = coloration;
        command->unk28 = damping;
        command->unk2C = filterSize;
        command->unk30 = earlyGain;
        command->unk34 = fusedGain;
        command->unk38 = field<s32>(param, 0x20);
        nn::snd::FxReverbFilterSize* filterSize2 = param->mFilterSize;
        if (filterSize2) {
            s32 combLengths = filterSize2->mCombLengths[0];
            s32 combLengths2 = filterSize2->mCombLengths[1];
            command->unk44 = filterSize2->mAllPassLength;
            command->unk2C = flt((s32)&command->unk3C);
            command->unk3C = combLengths;
            command->unk40 = combLengths2;
        }
        instance->pushCommand(command);
        v = 1;
    }
    return v;
}

bool nw::snd::appendSoftwareDelay(u8 bus, s32 delay)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_AppendSoftwareDelay;
    command->unk10 = bus;
    command->unk14 = delay;
    instance->pushCommand(command);
    return true;
}

bool nw::snd::appendSoftwareReverb(u8 bus, s32 reverb)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(6);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_AppendSoftwareReverb;
    command->unk10 = bus;
    command->unk14 = reverb;
    instance->pushCommand(command);
    return true;
}

bool nw::snd::appendEffect(u8 bus, nw::snd::FxBase* effect)
{
    s32 v = vcall<s32>(effect, 0x8);
    if (v != 0) {
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        nw::snd::internal::Command* command = instance->allocCommand(7);
        command->mEndIndex = instance->mWriteIndex;
        command->mId = cDriverCommandId_AppendEffect;
        command->unk10 = bus;
        command->unk14 = (s32)effect;
        instance->pushCommand(command);
        v = 1;
    }
    return v;
}

bool nw::snd::isSoundSystemInitialized()
{
    return sIsSoundSystemInitialized;
}

s32 nw::snd::getSoundSystemMemorySize(nw::snd::SoundSystemParam* param)
{
    s32 v = param->mSoundThreadCommandSize + param->mTaskThreadCommandSize + param->mTaskThreadStackSize;
    s32 v2 = nw::snd::internal::driver::MultiVoiceManager::getInstance()->getRequiredMemorySize(sMaxVoiceNum);
    s32 size = nw::snd::internal::driver::ChannelManager::getInstance()->getRequiredMemorySize(sMaxVoiceNum) + v2 + v;
    if (param->mCreatesSoundThread == 1) size += param->mSoundThreadStackSize;
    if (param->mSoundThreadCore == 1 && param->mCreatesAuxThread) size += param->mSoundThreadStackSize;
    if (param->mIsProfiling) {
        s32 profileNum = param->mProfileNum;
        if (profileNum > 0) size = size + (profileNum << 3);
    }
    return size;
}

void nw::snd::initializeDriverCommands(nw::snd::SoundSystemParam* param, u8* work)
{
    if (!sIsDriverCommandInitialized) {
        u8* p = &work[param->mSoundThreadCommandSize];
        nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
        instance->initialize(work, param->mSoundThreadCommandSize);
        nw::snd::internal::DriverCommandManager* instanceForTaskThread = nw::snd::internal::DriverCommandManager::getInstanceForTaskThread();
        instanceForTaskThread->initialize(p, param->mTaskThreadCommandSize);
        sIsDriverCommandInitialized = true;
    }
}

s32 nw::snd::getDriverCommandMemorySize(nw::snd::SoundSystemParam* param)
{
    return param->mTaskThreadCommandSize + param->mSoundThreadCommandSize;
}

void nw::snd::finalizeSoundSystem()
{
    if (sIsSoundSystemInitialized) {
        nw::snd::internal::TaskManager::getInstance();
        nw::snd::internal::TaskThread::getInstance()->destroy();
        nw::snd::internal::TaskManager::getInstance()->finalize();
        nw::snd::internal::driver::SoundThread::getInstance()->destroy();
        nw::snd::internal::driver::SoundThread::getInstance()->clearProfileBuffer();
        nw::snd::internal::driver::ChannelManager::getInstance()->finalize();
        nw::snd::internal::driver::MultiVoiceManager::getInstance()->finalize();
        sHardwareManager.finalize();
        sTaskThreadStack.finalize();
        nw::snd::internal::driver::SoundThread::getInstance()->finalize();
        nw::snd::internal::DriverCommandManager::getInstance()->finalize();
        nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()->finalize();
        sIsDriverCommandInitialized = false;
        sIsSoundSystemInitialized = false;
    }
}

nw::snd::internal::TaskThread* nw::snd::internal::TaskThread::getInstance()
{
    if ((data_007164D4 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007164D4) != 0) {
        data_007A80EC = 0;
        data_007A80F0 = 1;
        data_007A80F4 = 0;
        data_007A80F8 = 0;
        data_007A80FC = -1;
        data_007A8100 = 0;
        data_007A8101 = 0;
    }
    return (nw::snd::internal::TaskThread*)&data_007A80EC;
}

void nw::snd::internal::TaskThread::create(s32 priority, nw::snd::internal::ThreadStack* stack)
{
    nw::snd::internal::TaskThread* b2c;
    s32 b28[5];
    if (mIsCreated) destroy();
    mIsFinishing = false;
    mLock.initialize();
    b2c = this;
    field<s32>(b28, 0x0) = 4;
    field<s32>(b28, 0x4) = (s32)&nn::os::copyThreadParamPointer;
    field<s32>(b28, 0x8) = (s32)&nn::os::destroyThreadParam;
    field<s32>(b28, 0xC) = (s32)&nn::os::callThreadFunction;
    s32 v5 = nn::os::startThread((s32)this, (s32)b28, (s32)&func_0040E860, (s32)&b2c, stack->mAddress + stack->mSize, priority, -2, 0);
    if ((v5 & 0x7E00000) == 0x600000) {
        if ((s32)((u32)v5 >> 0x1F ^ 1) == 0) return;
    } else {
        s32 v7 = (u32)v5 >> 0x1E & 1;
        if ((s32)((u32)v5 >> 0x1F) != 0) {
            nn::err::handleFailure(v5);
            if ((s32)((u32)v5 >> 0x1F ^ 1) == 0) return;
        } else if ((s32)((u32)v5 >> 0x1F ^ 1) == 0) {
            return;
        }
    }
    mIsCreated = true;
}

void nw::snd::internal::TaskThread::destroy()
{
    s32 v10;
    s32 v4;
    if (mIsCreated) {
        mIsFinishing = true;
        nw::snd::internal::TaskManager::getInstance()->cancelWait();
        s32 v3 = svc<0x24, 0xd>(v4, mThread.mHandle, -1, -1);
        if ((s32)((u32)v3 >> 0x1F) != 0) nn::err::handleFailure(v3);
        mThread.mIsJoined = true;
        ((nn::os::Thread*)this)->join();
        s32 handle = mThread.mHandle;
        if (handle != 0) {
            s32 v9 = svc<0x23, 0x1>(v10, handle);
            mThread.mHandle = 0;
        }
        mLock.mLockCount = -1;
        mIsCreated = false;
    }
}

// Runs every command of a list in the sound thread.
// What the commands hold, by what they are for
struct DriverCommand
{
    nw::snd::internal::Command* mNext; // 0
    DriverCommandId mId; // 4
    s32 mTag; // 8
    u32 mEndIndex; // C
};

struct ReplyCommand : DriverCommand
{
    bool* mIsReplied; // 10
};

struct PlayerCommand : DriverCommand
{
    nw::snd::internal::driver::BasicSoundPlayer* mPlayer; // 10
};

struct PlayerInitializeCommand : PlayerCommand
{
    bool* mIsAvailable; // 14
};

struct PlayerFlagCommand : PlayerCommand
{
    bool mFlag; // 14
};

struct PlayerParamCommand : PlayerCommand
{
    f32 mVolume; // 14
    f32 mPitch; // 18
    f32 mPan; // 1C
    f32 mSurroundPan; // 20
    f32 mLowPassFreq; // 24
    s32 mBiquadFilterType; // 28
    f32 mBiquadFilterValue; // 2C
    f32 mMainSend; // 30
    f32 mFxSend[2]; // 34
};

struct PlayerPanCommand : PlayerCommand
{
    u8 mPanMode; // 14
    u8 mPanCurve; // 15
};

struct SequenceCommand : DriverCommand
{
    nw::snd::internal::driver::SequenceSoundPlayer* mPlayer; // 10
};

struct SequenceSetupCommand : SequenceCommand
{
    nw::snd::internal::driver::SequenceSoundSetupArg mSetupArg; // 14
    u8 mChannelPriority; // 20
    bool mIsReleasePriorityFix; // 21
    void* mUserProcCallback; // 24
    void* mUserProcCallbackArg; // 28
};

struct SequenceLoadCommand : SequenceCommand
{
    nw::snd::internal::driver::SequenceSoundStartInfo mStartInfo; // 14
    nw::snd::internal::driver::SequenceSoundLoadInfo mLoadInfo; // 20
};

struct SequencePrepareCommand : SequenceCommand
{
    nw::snd::internal::driver::SequenceSoundFileSet mFileSet; // 14
};

struct SequenceSkipCommand : SequenceCommand
{
    s32 mOffsetType; // 14
    s32 mOffset; // 18
};

struct SequenceTempoRatioCommand : SequenceCommand
{
    f32 mTempoRatio; // 14
};

struct SequencePriorityCommand : SequenceCommand
{
    u8 mPriority; // 14
};

struct SequenceVariableCommand : SequenceCommand
{
    s32 mTrackNo; // 14
    s32 mIndex; // 18
    s32 mValue; // 1C
};

struct SequenceTrackCommand : SequenceCommand
{
    u32 mTrackFlags; // 14
};

struct SequenceTrackMuteCommand : SequenceTrackCommand
{
    s32 mMute; // 18
};

struct SequenceTrackSilenceCommand : SequenceTrackCommand
{
    bool mIsSilent; // 18
    s32 mFadeTime; // 1C
};

struct SequenceTrackParamCommand : SequenceTrackCommand
{
    f32 mValue; // 18
};

struct SequenceTrackBiquadFilterCommand : SequenceTrackCommand
{
    s32 mType; // 18
    f32 mValue; // 1C
};

struct SequenceTrackBankIndexCommand : SequenceTrackCommand
{
    s32 mBankIndex; // 18
};

struct SequenceTrackTransposeCommand : SequenceTrackCommand
{
    s8 mTranspose; // 18
};

struct SequenceTrackVelocityRangeCommand : SequenceTrackCommand
{
    u8 mRange; // 18
};

struct WaveSoundCommand : DriverCommand
{
    nw::snd::internal::driver::WaveSoundPlayer* mPlayer; // 10
};

struct WaveSoundPrepareCommand : WaveSoundCommand
{
    nw::snd::internal::driver::WaveSoundStartInfo mStartInfo; // 14
    nw::snd::internal::driver::WaveSoundFileSet mFileSet; // 20
};

struct WaveSoundLoadCommand : WaveSoundCommand
{
    nw::snd::internal::driver::WaveSoundStartInfo mStartInfo; // 14
    nw::snd::internal::driver::WaveSoundLoadInfo mLoadInfo; // 20
};

struct WaveSoundPriorityCommand : WaveSoundCommand
{
    u8 mPriority; // 14
};

struct StreamCommand : DriverCommand
{
    nw::snd::internal::driver::StreamSoundPlayer* mPlayer; // 10
};

struct StreamSetupCommand : StreamCommand
{
    nw::snd::internal::driver::StreamBufferPool* mBufferPool; // 14
    u32 mChannelCount; // 18
    u16 mTrackFlags; // 1C
    nw::snd::internal::driver::StreamTrackParam mTrackParams[4]; // 1E
    u8 mStreamType; // 52
    bool mIsLoop; // 53
    s32 mLoopStart; // 54
    s32 mLoopEnd; // 58
    f32 mPitch; // 5C
    u8 mMainSend; // 60
    u8 mFxSends[2]; // 61
};

struct StreamPrepareCommand : StreamCommand
{
    nw::snd::internal::driver::StreamSoundLoader* mLoader; // 14
    s32 mStartOffsetType; // 18
    s32 mStartOffset; // 1C
};

struct StreamTrackParamCommand : StreamCommand
{
    u32 mTrackFlags; // 14
    f32 mValue; // 18
};

struct StreamTrackInitialVolumeCommand : StreamCommand
{
    u32 mTrackFlags; // 14
    s32 mVolume; // 18
};

struct DisposeCommand : DriverCommand
{
    void* mStart; // 10
    u32 mSize; // 14
};

struct DisposeCallbackCommand : DriverCommand
{
    nw::snd::internal::driver::DisposeCallback* mCallback; // 10
};

template <class Effect, class Param>
struct EffectCommand : DriverCommand
{
    u8 mBus; // 10
    Effect* mEffect; // 14
    Param mParam; // 18
};

struct SyncVoicesCommand : DriverCommand
{
    s32 mFlags; // 10
};

void nw::snd::internal::DriverCommandManager::processCommandList(nw::snd::internal::Command* command)
{
    // cDriverCommandId_WaveSoundChannelPriority comes, too, but the game does nothing with it.
    for (; command; command = command->mNext) {
        switch (command->mId) {
        case cDriverCommandId_Reply:
            *((ReplyCommand*)command)->mIsReplied = true;
            break;
        case cDriverCommandId_PlayerInitialize: {
            PlayerInitializeCommand* c = (PlayerInitializeCommand*)command;
            c->mPlayer->initialize();
            *c->mIsAvailable = true;
            break;
        }
        case cDriverCommandId_PlayerFinalize:
            ((PlayerCommand*)command)->mPlayer->finalize();
            break;
        case cDriverCommandId_PlayerStart:
            ((PlayerCommand*)command)->mPlayer->start();
            break;
        case cDriverCommandId_PlayerStop: {
            PlayerFlagCommand* c = (PlayerFlagCommand*)command;
            if (c->mFlag) c->mPlayer->mVolume = 0.0f;
            c->mPlayer->stop();
            break;
        }
        case cDriverCommandId_PlayerPause: {
            PlayerFlagCommand* c = (PlayerFlagCommand*)command;
            c->mPlayer->pause(c->mFlag);
            break;
        }
        case cDriverCommandId_PlayerParam: {
            PlayerParamCommand* c = (PlayerParamCommand*)command;
            c->mPlayer->mVolume = c->mVolume;
            c->mPlayer->mPitch = c->mPitch;
            c->mPlayer->mPan = c->mPan;
            c->mPlayer->mSurroundPan = c->mSurroundPan;
            c->mPlayer->mLowPassFreq = c->mLowPassFreq;
            c->mPlayer->setBiquadFilter(c->mBiquadFilterType, c->mBiquadFilterValue);
            c->mPlayer->mMainSend = c->mMainSend;
            for (s32 i = 0; i < 2; i++) c->mPlayer->setFxSend(i, c->mFxSend[i]);
            break;
        }
        case cDriverCommandId_PlayerPanMode: {
            PlayerPanCommand* c = (PlayerPanCommand*)command;
            c->mPlayer->mPanMode = c->mPanMode;
            break;
        }
        case cDriverCommandId_PlayerPanCurve: {
            PlayerPanCommand* c = (PlayerPanCommand*)command;
            c->mPlayer->mPanCurve = c->mPanCurve;
            break;
        }
        case cDriverCommandId_PlayerFrontBypass: {
            PlayerFlagCommand* c = (PlayerFlagCommand*)command;
            c->mPlayer->mIsFrontBypass = c->mFlag;
            break;
        }
        case cDriverCommandId_PlayerClearResourceFlag:
            ((PlayerCommand*)command)->mPlayer->unk10 = 0;
            break;

        case cDriverCommandId_SequenceSetup: {
            SequenceSetupCommand* c = (SequenceSetupCommand*)command;
            c->mPlayer->setup(&c->mSetupArg);
            c->mPlayer->mPriority = c->mChannelPriority;
            c->mPlayer->mIsReleasePriorityFix = c->mIsReleasePriorityFix;
            c->mPlayer->setUserProcCallback(c->mUserProcCallback, c->mUserProcCallbackArg);
            break;
        }
        case cDriverCommandId_SequenceLoad: {
            SequenceLoadCommand* c = (SequenceLoadCommand*)command;
            c->mPlayer->requestLoad(&c->mStartInfo, &c->mLoadInfo);
            break;
        }
        case cDriverCommandId_SequencePrepare: {
            SequencePrepareCommand* c = (SequencePrepareCommand*)command;
            c->mPlayer->prepare(&c->mFileSet);
            break;
        }
        case cDriverCommandId_SequenceSkip: {
            SequenceSkipCommand* c = (SequenceSkipCommand*)command;
            c->mPlayer->skip((u8)c->mOffsetType, c->mOffset);
            break;
        }
        case cDriverCommandId_SequenceTempoRatio: {
            SequenceTempoRatioCommand* c = (SequenceTempoRatioCommand*)command;
            c->mPlayer->mTempoRatio = c->mTempoRatio;
            break;
        }
        case cDriverCommandId_SequenceChannelPriority: {
            SequencePriorityCommand* c = (SequencePriorityCommand*)command;
            c->mPlayer->mPriority = c->mPriority;
            break;
        }
        case cDriverCommandId_SequenceLocalVariable: {
            SequenceVariableCommand* c = (SequenceVariableCommand*)command;
            c->mPlayer->setLocalVariable(c->mIndex, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceGlobalVariable: {
            SequenceVariableCommand* c = (SequenceVariableCommand*)command;
            nw::snd::internal::driver::setGlobalSequenceVariable(c->mIndex, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackVariable: {
            SequenceVariableCommand* c = (SequenceVariableCommand*)command;
            nw::snd::internal::driver::SequenceTrack* track = c->mPlayer->getPlayerTrack(c->mTrackNo);
            if (track) track->setTrackVariable(c->mIndex, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackMute: {
            SequenceTrackMuteCommand* c = (SequenceTrackMuteCommand*)command;
            c->mPlayer->setTrackMute(c->mTrackFlags, (u8)c->mMute);
            break;
        }
        case cDriverCommandId_SequenceTrackSilence: {
            SequenceTrackSilenceCommand* c = (SequenceTrackSilenceCommand*)command;
            c->mPlayer->setTrackSilence(c->mTrackFlags, c->mIsSilent, c->mFadeTime);
            break;
        }
        case cDriverCommandId_SequenceTrackVolume: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackVolume(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackPitch: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackPitch(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackPan: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackPan(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackSurroundPan: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackSurroundPan(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackLowPassFreq: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackLowPassFreq(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackPanRange: {
            SequenceTrackParamCommand* c = (SequenceTrackParamCommand*)command;
            c->mPlayer->setTrackPanRange(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackBiquadFilter: {
            SequenceTrackBiquadFilterCommand* c = (SequenceTrackBiquadFilterCommand*)command;
            c->mPlayer->setTrackBiquadFilter(c->mTrackFlags, c->mType, c->mValue);
            break;
        }
        case cDriverCommandId_SequenceTrackBankIndex: {
            SequenceTrackBankIndexCommand* c = (SequenceTrackBankIndexCommand*)command;
            c->mPlayer->setTrackBankIndex(c->mTrackFlags, c->mBankIndex);
            break;
        }
        case cDriverCommandId_SequenceTrackTranspose: {
            SequenceTrackTransposeCommand* c = (SequenceTrackTransposeCommand*)command;
            c->mPlayer->setTrackTranspose(c->mTrackFlags, c->mTranspose);
            break;
        }
        case cDriverCommandId_SequenceTrackVelocityRange: {
            SequenceTrackVelocityRangeCommand* c = (SequenceTrackVelocityRangeCommand*)command;
            c->mPlayer->setTrackVelocityRange(c->mTrackFlags, c->mRange);
            break;
        }

        case cDriverCommandId_WaveSoundPrepare: {
            WaveSoundPrepareCommand* c = (WaveSoundPrepareCommand*)command;
            c->mPlayer->prepare(&c->mStartInfo, &c->mFileSet);
            break;
        }
        case cDriverCommandId_WaveSoundLoad: {
            WaveSoundLoadCommand* c = (WaveSoundLoadCommand*)command;
            c->mPlayer->requestLoad(&c->mStartInfo, &c->mLoadInfo);
            break;
        }
        case cDriverCommandId_WaveSoundPriority: {
            WaveSoundPriorityCommand* c = (WaveSoundPriorityCommand*)command;
            c->mPlayer->mPriority = c->mPriority;
            break;
        }

        case cDriverCommandId_StreamSetup: {
            StreamSetupCommand* c = (StreamSetupCommand*)command;
            c->mPlayer->setup(c->mBufferPool, c->mChannelCount, c->mTrackFlags, c->mPitch, c->mTrackParams, c->mStreamType, c->mIsLoop, c->mLoopStart, c->mLoopEnd, c->mMainSend, c->mFxSends);
            break;
        }
        case cDriverCommandId_StreamPrepare: {
            StreamPrepareCommand* c = (StreamPrepareCommand*)command;
            c->mPlayer->prepare(c->mLoader, c->mStartOffsetType, c->mStartOffset);
            break;
        }
        case cDriverCommandId_StreamHeaderLoaded: {
            nw::snd::internal::driver::StreamHeaderLoadedCommand* c = (nw::snd::internal::driver::StreamHeaderLoadedCommand*)command;
            c->mPlayer->loadHeader(c->mIsSucceeded, (nn::snd::AdpcmParam**)c->mAdpcmInfos, c->mAssignNumber);
            break;
        }
        case cDriverCommandId_StreamDataLoaded: {
            nw::snd::internal::driver::StreamDataLoadedCommand* c = (nw::snd::internal::driver::StreamDataLoadedCommand*)command;
            c->mPlayer->loadStreamData(c->mIsSucceeded, c->mBlockIndex, c->mSampleCount, c->mStartSample, c->mStartOffset, c->mAdpcmContexts, c->mLoopCount, c->mIsLastBlock);
            break;
        }
        case cDriverCommandId_StreamTrackVolume: {
            StreamTrackParamCommand* c = (StreamTrackParamCommand*)command;
            c->mPlayer->setTrackVolume(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_StreamTrackInitialVolume: {
            StreamTrackInitialVolumeCommand* c = (StreamTrackInitialVolumeCommand*)command;
            c->mPlayer->setTrackInitialVolume(c->mTrackFlags, c->mVolume);
            break;
        }
        case cDriverCommandId_StreamTrackPan: {
            StreamTrackParamCommand* c = (StreamTrackParamCommand*)command;
            c->mPlayer->setTrackPan(c->mTrackFlags, c->mValue);
            break;
        }
        case cDriverCommandId_StreamTrackSurroundPan: {
            StreamTrackParamCommand* c = (StreamTrackParamCommand*)command;
            c->mPlayer->setTrackSurroundPan(c->mTrackFlags, c->mValue);
            break;
        }

        case cDriverCommandId_Dispose: {
            DisposeCommand* c = (DisposeCommand*)command;
            nw::snd::internal::driver::DisposeCallbackManager::getInstance()->dispose(c->mStart, c->mSize);
            break;
        }
        case cDriverCommandId_RegisterDisposeCallback:
            nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback(((DisposeCallbackCommand*)command)->mCallback);
            break;
        case cDriverCommandId_UnregisterDisposeCallback:
            nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback(((DisposeCallbackCommand*)command)->mCallback);
            break;

        case cDriverCommandId_AppendEffect: {
            EffectCommand<nw::snd::FxBase, s32>* c = (EffectCommand<nw::snd::FxBase, s32>*)command;
            sHardwareManager.appendEffect(c->mBus, c->mEffect);
            break;
        }
        case cDriverCommandId_AppendSoftwareDelay: {
            EffectCommand<nn::snd::SoftwareDelay, s32>* c = (EffectCommand<nn::snd::SoftwareDelay, s32>*)command;
            sHardwareManager.appendSoftwareDelay(c->mBus, c->mEffect);
            break;
        }
        case cDriverCommandId_AppendSoftwareReverb: {
            EffectCommand<nn::snd::SoftwareReverb, s32>* c = (EffectCommand<nn::snd::SoftwareReverb, s32>*)command;
            sHardwareManager.appendSoftwareReverb(c->mBus, c->mEffect);
            break;
        }
        case cDriverCommandId_AppendDelay: {
            EffectCommand<nn::snd::FxDelay, nn::snd::FxDelayParam>* c = (EffectCommand<nn::snd::FxDelay, nn::snd::FxDelayParam>*)command;
            sHardwareManager.appendDelay(c->mBus, c->mEffect, &c->mParam);
            break;
        }
        case cDriverCommandId_AppendReverb: {
            EffectCommand<nn::snd::FxReverb, nn::snd::FxReverbParam>* c = (EffectCommand<nn::snd::FxReverb, nn::snd::FxReverbParam>*)command;
            sHardwareManager.appendReverb(c->mBus, c->mEffect, &c->mParam);
            break;
        }
        case cDriverCommandId_ClearEffects: {
            EffectCommand<void, s32>* c = (EffectCommand<void, s32>*)command; // the parameter is the time to fade
            sHardwareManager.clearEffects(c->mBus, c->mParam);
            break;
        }

        case cDriverCommandId_SyncVoices:
            nw::snd::internal::driver::MultiVoiceManager::getInstance()->requestSync(((SyncVoicesCommand*)command)->mFlags);
            break;
        }
    }
}

void nw::snd::internal::DriverCommandManager::initialize(void* memory, u32 size)
{
    mCommandListBegin = NULL;
    mCommandListEnd = NULL;
    mCommandTag = 0;
    mWriteIndex = 0;
    mReadIndex = 0;
    mIsMemoryFull = false;
    mCommandMemory = (u32*)memory;
    mCommandMemoryWordCount = size >> 2;
    ((sead::BlockingQueue*)this)->init(&mSendMessages[0], 32);
    mReplyQueue.init(&mReplyMessages[0], 0x21);
    mIsInitialized = true;
}

s32 nw::snd::internal::DriverCommandManager::flushCommand(bool isForced)
{
    s32 v;
    if (!mCommandListBegin) {
        if (!isForced) {
            v = 0;
            return v;
        }
        nw::snd::internal::Command* command = allocCommand(4);
        command->mEndIndex = mWriteIndex;
        command->mId = (DriverCommandId)0;
        nw::snd::internal::Command* commandListEnd = mCommandListEnd;
        if (!commandListEnd) {
            mCommandListBegin = command;
        } else {
            commandListEnd->mNext = command;
        }
        mCommandListEnd = command;
        command->mNext = NULL;
    }
    nw::snd::internal::Command* commandListBegin = mCommandListBegin;
    s32 commandTag = mCommandTag;
    set_cp15<7, 10, 0, 5>(0);
    if (!isForced) {
        v = ((sead::BlockingQueue*)this)->tryPush((s32)commandListBegin);
        if (v == 0) return v;
    } else {
        ((sead::BlockingQueue*)this)->push((s32)commandListBegin);
    }
    mCommandListBegin->mTag = commandTag;
    mCommandTag++;
    mCommandListBegin = NULL;
    v = commandTag;
    mCommandListEnd = NULL;
    return v;
}

void nw::snd::internal::DriverCommandManager::processCommand()
{
    s32 b10;
    while (((sead::BlockingQueue*)this)->tryPop(&b10)) {
        nw::snd::internal::DriverCommandManager::processCommandList((nw::snd::internal::Command*)b10);
        set_cp15<7, 10, 0, 5>(0);
        mReplyQueue.push(b10);
    }
}

void nw::snd::internal::DriverCommandManager::recvCommandReply()
{
    s32 b10;
    while (mReplyQueue.tryPop(&b10)) {
        s32 v2 = b10;
        mFinishedTag = field<s32>(v2, 0x8);
        if (v2 != 0) {
            for (;;) {
                s32 v3 = field<s32>(v2, 0x0);
                if (v3 == 0) break;
                v2 = v3;
            }
            s32 v4 = field<s32>(v2, 0xC);
            mReadIndex = v4;
            mIsMemoryFull = false;
            if ((s32)mWriteIndex == v4) {
                mReadIndex = 0;
                mWriteIndex = 0;
            }
        }
    }
}

// Waits until the sound thread has taken the order.
void nw::snd::clearEffects(u8 bus, s32 fadeFrames)
{
    nw::snd::internal::DriverCommandManager* instance = nw::snd::internal::DriverCommandManager::getInstance();
    nw::snd::internal::Command* command = instance->allocCommand(7);
    command->mEndIndex = instance->mWriteIndex;
    command->mId = cDriverCommandId_ClearEffects;
    command->unk10 = bus;
    command->unk18 = flt(fadeFrames);
    instance->pushCommand(command);
    instance->waitCommandReply(instance->flushCommand(true));
}

void nw::snd::internal::DriverCommandManager::waitCommandReply(s32 tag)
{
    s32 v3;
    do {
        s32 v = mReplyQueue.pop();
        v3 = v;
        mFinishedTag = field<s32>(v, 0x8);
        if (v3 != 0) {
            for (;;) {
                s32 v4 = field<s32>(v, 0x0);
                if (v4 == 0) break;
                v = v4;
            }
            s32 v5 = field<s32>(v, 0xC);
            mReadIndex = v5;
            mIsMemoryFull = false;
            if ((s32)mWriteIndex == v5) {
                mReadIndex = 0;
                mWriteIndex = 0;
            }
        }
    } while (field<s32>(v3, 0x8) != tag);
}

nw::snd::internal::DriverCommandManager* nw::snd::internal::DriverCommandManager::getInstanceForTaskThread()
{
    if ((data_007164A0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_007164A0) != 0) new ((void*)&sTaskDriverCommandManager) nw::snd::internal::DriverCommandManager();
    return &sTaskDriverCommandManager;
}

void nw::snd::internal::DriverCommandManager::finalize()
{
    ((sead::BlockingQueue*)this)->finalize();
    mReplyQueue.finalize();
    mIsInitialized = false;
}

nw::snd::internal::DriverCommandManager::DriverCommandManager()
{
    mSendQueue.mItemSemaphore.mCount = 0;
    mSendQueue.mItemSemaphore.mWaitingNum = 0;
    mSendQueue.mRoomSemaphore.mCount = 0;
    mSendQueue.mRoomSemaphore.mWaitingNum = 0;
    mSendQueue.mLock.mLock = 0;
    mSendQueue.mLock.mOwner = 0;
    mSendQueue.mLock.mLockCount = -1;
    mSendQueue.mWaitingPopNum = 0;
    mSendQueue.mWaitingPushNum = 0;
    mReplyQueue.mItemSemaphore.mCount = 0;
    mReplyQueue.mItemSemaphore.mWaitingNum = 0;
    mReplyQueue.mRoomSemaphore.mCount = 0;
    mReplyQueue.mRoomSemaphore.mWaitingNum = 0;
    mReplyQueue.mLock.mLock = 0;
    mReplyQueue.mLock.mOwner = 0;
    mReplyQueue.mLock.mLockCount = -1;
    mReplyQueue.mWaitingPopNum = 0;
    mReplyQueue.mWaitingPushNum = 0;
    mIsInitialized = false;
}

// Tells the callback when the last wave buffer has been played.
void nw::snd::internal::driver::MultiVoice::updateStatus()
{
    if (mIsActive && mIsStarted && mVoices[0]) {
        nn::snd::WaveBuffer* lastWaveBuffer = mLastWaveBuffer;
        if (lastWaveBuffer) {
            SndWaveBufferStatus status = lastWaveBuffer->mStatus;
            if (status != cSndWaveBufferStatus_Wait && status != cSndWaveBufferStatus_Play) {
                s32 callback = mCallback;
                if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)this, 0, mCallbackArg);
                mIsStarted = false;
                mIsStarting = false;
            }
        }
    }
}

void nw::snd::internal::driver::MultiVoice::updateVoicePriority()
{
    if (mPriority != 1) {
        for (s32 i = 0; mVoiceNum > i; i++) {
            nn::snd::Voice* voices = mVoices[i];
            if (voices) voices->setPriority(mPriority);
        }
    }
}

void nw::snd::internal::driver::MultiVoice::calc()
{
    nn::snd::BiquadFilterCoefs biquadFilterCoefs;
    f32 volume;
    f32 x3;
    if (mIsStarting) {
        if ((mSyncFlags & 4) == 0) {
            if ((mSyncFlags & 64) == 0) {
                if ((mSyncFlags & 8) == 0) goto L3C;
                goto L37;
            }
        } else {
            f32 pitch = mPitch;
            s32 i = 0;
            s32 voiceNum = mVoiceNum;
            if (pitch > 255.0f) pitch = 255.0f;
            if (voiceNum > 0) {
                do {
                    nn::snd::Voice* voices = mVoices[i];
                    if (voices) voices->setPitch(pitch);
                    i++;
                } while (mVoiceNum > i);
            }
            mSyncFlags &= ~4;
            if ((mSyncFlags & 64) == 0) {
                if ((mSyncFlags & 8) == 0) goto L3C;
                goto L37;
            }
        }
        volume = mVolume;
        x3 = sHardwareManager.getOutputVolume() * volume;
        for (s32 j = 0; mVoiceNum > j; j++) {
            nn::snd::Voice* voices2 = mVoices[j];
            if (voices2) voices2->setVolume(x3);
        }
        mSyncFlags &= ~64;
        if ((mSyncFlags & 8) == 0) goto L3C;
    L37:;
        updateMix();
        mSyncFlags &= ~8;
    L3C:;
        if ((mSyncFlags & 16) == 0) {
            if ((mSyncFlags & 32) == 0) return;
        } else {
            s32 v8 = nw::snd::internal::Util::calcLowPassFreq(mLowPassFreq);
            for (s32 k = 0; mVoiceNum > k; k++) {
                nn::snd::Voice* voices3 = mVoices[k];
                if (voices3) {
                    if ((u32)v8 < 0x3E80) {
                        voices3->enableLowPassFilter(true);
                        voices3->setLowPassFreq(v8);
                    } else {
                        voices3->enableLowPassFilter(false);
                    }
                }
            }
            mSyncFlags &= ~16;
            if ((mSyncFlags & 32) == 0) return;
        }
        for (s32 m = 0; mVoiceNum > m; m++) {
            nn::snd::Voice* voices4 = mVoices[m];
            if (voices4) {
                s32 v15 = ((s32*)&data_007A3B1C)[mBiquadFilterType];
                if (v15 != 0 && !(mBiquadFilterValue <= 0.0f)) {
                    voices4->enableBiquadFilter(true);
                    vcall<void>(v15, 0x8, mBiquadFilterType, (s32)&biquadFilterCoefs, mBiquadFilterValue);
                    voices4->setBiquadFilterCoefs(&biquadFilterCoefs);
                } else {
                    voices4->enableBiquadFilter(false);
                }
            }
        }
        mSyncFlags &= ~32;
    }
}

void nw::snd::internal::driver::MultiVoice::update()
{
    bool isStarted;
    u16 syncFlags2;
    if (mIsActive) {
        s32 v = 0;
        s32 v2 = mSyncFlags & 1;
        if (v2 != 0) {
            isStarted = mIsStarted;
            if (mIsStarting) goto LE;
        } else {
            isStarted = mIsStarted;
            if (v2 != 0) goto LE;
        }
        if (!isStarted) goto L49;
        goto L3B;
    LE:;
        if (!isStarted) {
            f32 pitch = mPitch;
            s32 i = 0;
            s32 voiceNum = mVoiceNum;
            if (pitch > 255.0f) pitch = 255.0f;
            if (voiceNum > 0) {
                do {
                    nn::snd::Voice* voices = mVoices[i];
                    if (voices) voices->setPitch(pitch);
                    i++;
                } while (mVoiceNum > i);
            }
            updateMix();
            f32 volume = mVolume;
            f32 x7 = sHardwareManager.getOutputVolume() * volume;
            for (s32 j = 0; mVoiceNum > j; j++) {
                nn::snd::Voice* voices2 = mVoices[j];
                if (voices2) voices2->setVolume(x7);
            }
            u16 syncFlags = mSyncFlags;
            mIsStarted = true;
            v = 1;
            mSyncFlags = syncFlags & ~0xD;
        }
    L3B:;
        syncFlags2 = mSyncFlags;
        if ((syncFlags2 & 2) != 0 && mIsStarting) {
            if (!mIsPaused) {
                mIsPausing = false;
                v = 1;
            } else {
                mIsPausing = true;
                v = 3;
            }
            mSyncFlags = syncFlags2 & ~2;
        }
    L49:;
        if (v == 1) {
            for (s32 k = 0; mVoiceNum > k; k++) {
                nn::snd::Voice* voices3 = mVoices[k];
                if (voices3) voices3->setState(cSndVoiceState_Play);
            }
        } else if (v == 2) {
            for (s32 m = 0; mVoiceNum > m; m++) {
                nn::snd::Voice* voices4 = mVoices[m];
                if (voices4) voices4->setState(cSndVoiceState_Stop);
            }
        } else if (v == 3) {
            for (s32 n = 0; mVoiceNum > n; n++) {
                nn::snd::Voice* voices5 = mVoices[n];
                if (voices5) voices5->setState(cSndVoiceState_Pause);
            }
        }
    }
}

void nw::snd::internal::driver::MultiVoice::construct()
{
    mCallback = 0;
    mIsActive = false;
    mIsStarting = false;
    mIsStarted = false;
    mIsPaused = false;
    mSyncFlags = 0;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    mVoices[0] = NULL;
    mVoices[1] = NULL;
}

nw::snd::internal::driver::MultiVoice* nw::snd::internal::driver::MultiVoice::destruct()
{
    for (s32 i = 0; i < 2; i++) {
        nn::snd::Voice* voices = mVoices[i];
        if (voices) nn::snd::freeVoice(voices);
    }
    return this;
}

void nw::snd::internal::driver::SoundThread::initialize()
{
    mLock.initialize();
}

nw::snd::internal::driver::SoundThread* nw::snd::internal::driver::SoundThread::getInstance()
{
    if ((data_007164C4 & 1) == 0 && __cxa_guard_acquire(&data_007164C4) != 0) sSoundThread.construct();
    return &sSoundThread;
}

void nw::snd::internal::driver::SoundThread::setProfileBuffer(s32 buffer, s32 num)
{
    mLock.enter();
    if (!mIsProfiling || buffer == 0) {
        mLock.leave();
        return;
    }
    mProfileCount = 0;
    mProfileBuffer = buffer;
    mProfileCapacity = num;
    mLock.leave();
}

bool nw::snd::internal::driver::SoundThread::create(s32 stack, s32 stackSize, s32 priority, s32 auxStack, s32 auxStackSize, s32 auxPriority, s32 core, bool isProfiling)
{
    nn::snd::ThreadParameter threadParameter;
    s32 b30[4];
    nw::snd::internal::driver::SoundThread* soundThread;
    s32 v4;
    if (!mIsCreated) {
        mIsCreated = true;
        mIsProfiling = isProfiling;
        mIsFinishing = false;
    }
    mCore = core;
    field<s32>(b30, 0x8) = auxPriority;
    threadParameter.mStack = stack;
    threadParameter.mStackSize = stackSize;
    threadParameter.mPriority = priority;
    field<s32>(b30, 0x0) = auxStack;
    field<s32>(b30, 0x4) = auxStackSize;
    if ((data_007164C4 & 1) != 0) {
        soundThread = &sSoundThread;
        if ((data_007164C4 & 1) != 0) goto L35;
    } else {
        s32 v = __cxa_guard_acquire(&data_007164C4);
        if (v == 0) {
            soundThread = &sSoundThread;
            if ((data_007164C4 & 1) != 0) goto L35;
        } else {
            sSoundThread.construct();
            soundThread = &sSoundThread;
            if ((data_007164C4 & 1) != 0) goto L35;
        }
    }
    v4 = __cxa_guard_acquire(&data_007164C4);
    if (v4 != 0) soundThread->construct();
L35:;
    s32 v8 = nn::snd::startSoundThread(&threadParameter, (s32)&nw::snd::internal::driver::SoundThread::frameCallback, &sSoundThread, core == 1 && auxStack != 0 ? (nn::snd::ThreadParameter*)b30 : NULL, (s32)&nw::snd::internal::driver::SoundThread::userCallback, (s32)soundThread, core);
    nn::snd::enableSoundThreadTickCounter(isProfiling);
    return (v8 >> 0x1F) + 1;
}

void nw::snd::internal::driver::SoundThread::clearProfileBuffer()
{
    mLock.enter();
    mProfileBuffer = 0;
    mProfileCapacity = 0;
    mProfileCount = 0;
    mLock.leave();
}

void nw::snd::internal::driver::SoundThread::destroy()
{
    if (mIsCreated) {
        mIsFinishing = true;
        nn::snd::finalizeSoundThread();
        mIsCreated = false;
    }
}

void nw::snd::internal::driver::SoundThread::finalize()
{
    if (mIsCreated) {
        mIsFinishing = true;
        nn::snd::finalizeSoundThread();
        mIsCreated = false;
    }
    nw::ut::internal::LinkListNode* next = mUpdateCallbacks.mNode.mNext;
    while (next != &mUpdateCallbacks.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        s32 v3 = field<s32>(next, -0x4);
        next = next->mNext;
        ((void (*)(s32))field<s32>(v3, 0x10))((s32)((u8*)linkListNode + -0x4));
    }
    mLock.mLockCount = -1;
}

nw::snd::internal::driver::SoundThread* nw::snd::internal::driver::SoundThread::construct()
{
    field<s32>(this, 0x0) = 0;
    field<s32>(this, 0x4) = 0;
    mProfiledFrameCount = 0;
    mTotalDspCycles = 0;
    mTotalLoad = 0.0f;
    mMaxLoad = 0.0f;
    mInvalidLoadCount = 0;
    mLoadSampleCount = 0;
    __aeabi_memclr((void*)mLoadHistogram, 0x194);
    mIsLoadMeasured = false;
    mLock.mLock = 0;
    mLock.mLockCount = -1;
    mLock.mOwner = 0;
    mPlayerCallbackList.mNode.mNext = &mPlayerCallbackList.mNode;
    mPlayerCallbackList.mCount = 0;
    mPlayerCallbackList.mNode.mPrev = &mPlayerCallbackList.mNode;
    mUpdateCallbacks.mNode.mNext = &mUpdateCallbacks.mNode;
    mUpdateCallbacks.mCount = 0;
    mUpdateCallbacks.mNode.mPrev = &mUpdateCallbacks.mNode;
    mCore = 0;
    mIsCreated = false;
    field<u8>(this, 0x1F5) = 0;
    mIsProfiling = false;
    mIsFinishing = false;
    mLoadRecords = NULL;
    field<s32>(this, 0x1FC) = 0;
    mLoadRecordCapacity = 0;
    mLoadRecordCount = 0;
    return this;
}

void nw::snd::internal::driver::ChannelManager::initialize(s32 buffer, s32 size)
{
    if (!mIsInitialized) {
        mChannelNum = ((nw::snd::internal::PoolImpl*)this)->createImpl((void*)buffer, size, 0x1B0);
        mBuffer = buffer;
        mIsInitialized = true;
        mBufferSize = size;
    }
}

nw::snd::internal::driver::ChannelManager* nw::snd::internal::driver::ChannelManager::getInstance()
{
    if ((data_00716498 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00716498) != 0) {
        data_007A3558 = 0;
        data_007A355C = 0;
        data_007A3560 = (s32)&data_007A3560;
        data_007A3564 = (s32)&data_007A3560;
        data_007A3568 = 0;
        data_007A356C = 0;
    }
    return (nw::snd::internal::driver::ChannelManager*)&data_007A3558;
}

void nw::snd::internal::driver::ChannelManager::updateAll()
{
    nw::ut::internal::LinkListNode* next = mChannels.mNode.mNext;
    while (next != &mChannels.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        next = next->mNext;
        ((nw::snd::internal::driver::Channel*)((u8*)linkListNode + -0x1A8))->update(true);
    }
}

s32 nw::snd::internal::driver::ChannelManager::getRequiredMemorySize(s32 channelNum)
{
    return (channelNum + 1) * 0x1B0;
}

void nw::snd::internal::driver::Channel::voiceCallback(nw::snd::internal::driver::MultiVoice* voice, s32 status, nw::snd::internal::driver::Channel* channel)
{
    s32 v = 2;
    if (status == 0) {
        voice->free();
    } else if (status == 1) {
        v = 3;
        voice->free();
    } else if (status == 2 || status == 3) {
        v = 1;
    }
    s32 callback = channel->mCallback;
    if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)channel, v, channel->mCallbackArg);
    channel->mVoice = NULL;
    channel->mIsPaused = false;
    channel->mIsActive = false;
    channel->mIsAllocated = false;
    nw::snd::internal::driver::ChannelManager::getInstance()->free(channel);
}

void nw::snd::internal::driver::ChannelManager::free(nw::snd::internal::driver::Channel* channel)
{
    mChannels.erase(&channel->mLink);
    if (!channel) return;
    channel->destruct();
    ((nw::snd::internal::PoolImpl*)this)->freeImpl(channel);
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::ChannelManager::alloc()
{
    void* p2;
    void* p = ((nw::snd::internal::PoolImpl*)this)->allocImpl();
    if (!p) {
        p2 = NULL;
    } else {
        ((nw::snd::internal::driver::Channel*)p)->construct();
        p2 = p;
    }
    mChannels.insert(&mChannels.mNode, (nw::ut::internal::LinkListNode*)((u8*)p2 + 0x1A8));
    return (nw::snd::internal::driver::Channel*)p2;
}

void nw::snd::internal::driver::ChannelManager::finalize()
{
    if (mIsInitialized) {
        nw::ut::internal::LinkListNode* next = mChannels.mNode.mNext;
        while (next != &mChannels.mNode) {
            nw::ut::internal::LinkListNode* linkListNode = next;
            next = next->mNext;
            ((nw::snd::internal::driver::Channel*)((u8*)linkListNode + -0x1A8))->stop();
        }
        ((nw::snd::internal::PoolImpl*)this)->destroyImpl((void*)mBuffer, mBufferSize);
        mIsInitialized = false;
    }
}

void nw::snd::internal::driver::HardwareManager::initialize()
{
    if (!mIsInitialized) {
        for (s32 i = 0; i < 2; i++) {
            s32 v = (s32)((u8*)this + i * 4);
            nn::snd::getAuxCallback((s8)i, (s32*)(v + 0x6C), (s32*)(v + 0x274));
            nn::snd::registerAuxCallback((s8)i, 0, 0);
        }
        s32 v6 = 0;
        s32 v7 = v6;
        s32 v8 = v6;
        do {
            v7 += 2;
            s32 v9 = (s32)((u8*)this + v6 * 4 + 0x4);
            mBiquadFilterTable[v6] = v8;
            v6 += 2;
            field<s32>(v9, 0x74) = v8;
        } while (v7 < 128);
        mBiquadFilterTable[1] = (s32)&sBiquadFilterLpf;
        mBiquadFilterTable[2] = (s32)&sBiquadFilterHpf;
        mBiquadFilterTable[3] = (s32)&sBiquadFilterBpf512;
        mBiquadFilterTable[4] = (s32)&sBiquadFilterBpf1024;
        mBiquadFilterTable[5] = (s32)&sBiquadFilterBpf2048;
        nn::snd::setMasterVolume(1.0f);
        SndOutputMode v12 = nn::snd::getOutputMode();
        if (v12 == cSndOutputMode_Mono) {
            mOutputMode = v8;
        } else if (v12 == cSndOutputMode_Stereo) {
            mOutputMode = 1;
        } else if (v12 == cSndOutputMode_Surround) {
            mOutputMode = v12;
        }
        mIsInitialized = true;
    }
}

void nw::snd::internal::driver::HardwareManager::appendSoftwareDelay(s32 bus, nn::snd::SoftwareDelay* delay)
{
    s32 v = (s32)((u8*)this + bus * 16);
    if (field<s32>(v, 0x20) < field<s32>(v, 0x1C)) finalizeEffects(bus);
    ((nw::snd::internal::MoveValue*)(v + 0x14))->setTarget(0, 1.0f);
    nn::snd::setAuxReturnVolume((s8)bus, 1.0f);
    nn::snd::setAuxDelay((s8)bus, delay);
}

void nw::snd::internal::driver::HardwareManager::finalizeEffects(s32 bus)
{
    nn::snd::clearAuxEffects((s8)bus);
    s32 i = 0;
    for (;;) {
        s32 v3 = (s32)((u8*)this + bus * 16 + i * 8);
        if (field<u8>(v3, 0x294) == 1) {
            if (i == 0) {
                ((nn::snd::FxDelay*)field<s32>(v3, 0x290))->detach();
                i = 1;
                field<u8>(v3, 0x294) = 2;
                continue;
            }
            if (i == 1) {
                ((nn::snd::FxReverb*)field<s32>(v3, 0x290))->detach();
                field<u8>(v3, 0x294) = 2;
            }
        }
        i++;
        if (i >= 2) break;
    }
    s32 v8 = (s32)((u8*)this + bus * 12);
    if (field<s32>(v8, 0x54) == 0) return;
    nn::snd::clearAuxCallback((s8)bus);
    s64* p = &mEffectTicks[bus];
    field<s32>(p, 0x0) = 0;
    field<s32>(p, 0x4) = 0;
    s32 v11 = field<s32>(v8, 0x58);
    while (v11 != v8 + 0x58) {
        vcall<void>((v11 - 4), 0xC);
        v11 = field<s32>(v11, 0x0);
    }
    ((nw::ut::internal::LinkListImpl*)(v8 + 0x54))->eraseRange((nw::ut::internal::LinkListNode*)field<s32>(v8, 0x58), (nw::ut::internal::LinkListNode*)(v8 + 0x58));
}

void nw::snd::internal::driver::HardwareManager::auxCallback(s32 samples, s32 sampleNum, s32 bus)
{
    s32 v2;
    s32 v8;
    s32 v = svc<0x28, 0x0>(v2);
    u8 outputMode = sHardwareManager.mOutputMode;
    s32 v3 = (u8)bus * 0xC + (s32)&sHardwareManager;
    s32 v4 = field<s32>(v3, 0x58);
    while (v4 != v3 + 0x58) {
        vcall<void>((v4 - 4), 0x10, outputMode != 2 ? 2 : 4, samples, sampleNum, 32728.0f, 2, outputMode);
        v4 = field<s32>(v4, 0x0);
    }
    s32 v7 = svc<0x28, 0x0>(v8);
    s32 v9 = ((u8)bus << 3) + (s32)&sHardwareManager;
    field<s32>(v9, 0x280) = v7 - v;
    field<s32>(v9, 0x284) = v8 - v2 - (((u32)v7 >= (u32)v) ^ 1);
}

void nw::snd::internal::driver::HardwareManager::update()
{
    bool v15;
    s32 v8;
    s32 v9;
    f32 x5;
    s32 v10;
    s32 v11;
    f32 x7;
    f32 x8;
    s32 i = 0;
    s32 v = i;
    do {
        s32 v2 = (s32)((u8*)this + i * 16);
        s32 v3 = 0;
        s32 v4 = field<s32>(v2, 0x40);
        if (v4 < field<s32>(v2, 0x3C)) {
            v3 = 1;
            field<s32>(v2, 0x40) = v4 + 1;
        }
        s32 v5 = field<s32>(v2, 0x20);
        if (v5 < field<s32>(v2, 0x1C)) {
            field<s32>(v2, 0x20) = v5 + 1;
            if (v5 + 1 >= field<s32>(v2, 0x1C)) finalizeEffects((u8)i);
        } else if (v3 == 0) {
            goto L55;
        }
        v8 = field<s32>(v2, 0x3C);
        v9 = field<s32>(v2, 0x40);
        if (v9 >= v8) {
            x5 = field<f32>(v2, 0x38);
        } else {
            f32 x6 = field<f32>(v2, 0x34);
            x5 = (field<f32>(v2, 0x38) - x6) * (f32)v9 / (f32)v8 + x6;
        }
        if (x5 > 1.0f) {
            x5 = 1.0f;
        } else if (x5 < 0.0f) {
            x5 = 0.0f;
        }
        v10 = field<s32>(v2, 0x20);
        v11 = field<s32>(v2, 0x1C);
        x7 = x5 * 1.0f;
        if (v10 >= v11) {
            x8 = field<f32>(v2, 0x18);
        } else {
            f32 x9 = field<f32>(v2, 0x14);
            x8 = (field<f32>(v2, 0x18) - x9) * (f32)v10 / (f32)v11 + x9;
        }
        if (x8 > 1.0f) {
            x8 = 1.0f;
        } else if (x8 < 0.0f) {
            x8 = 0.0f;
        }
        nn::snd::setAuxReturnVolume((s8)i, x8 * x7);
    L55:;
        for (s32 j = 0; j < 2; j++) {
            s32 v14 = v2 + (j << 3);
            nn::snd::FxDelay* fxDelay = (nn::snd::FxDelay*)field<s32>(v14, 0x290);
            if (fxDelay && field<u8>(v14, 0x294) == 2) {
                if (j == 0) {
                    v15 = fxDelay->isInUse();
                } else {
                    if (j != 1) goto L6C;
                    v15 = ((nn::snd::FxReverb*)fxDelay)->isInUse();
                }
                if (!v15) {
                    field<s32>(v14, 0x290) = v;
                    field<u8>(v14, 0x294) = v;
                }
            }
        L6C:;
        }
        i++;
    } while (i < 2);
    s32 counter = mMasterVolume.mCounter;
    if (mMasterVolume.mFrames <= counter) return;
    mMasterVolume.mCounter = counter + 1;
    nw::snd::internal::driver::MultiVoiceManager::getInstance()->requestSync(64);
}

void nw::snd::internal::driver::HardwareManager::finalize()
{
    if (mIsInitialized) {
        s32 i = 0;
        s32 v = i;
        do {
            finalizeEffects((u8)i);
            s32 v4 = (s32)((u8*)this + i * 4);
            nn::snd::registerAuxCallback((s8)i, field<s32>(v4, 0x6C), field<s32>(v4, 0x274));
            i++;
            field<s32>(v4, 0x6C) = v;
            field<s32>(v4, 0x274) = v;
        } while (i < 2);
        mIsInitialized = v;
    }
}

void nw::snd::internal::driver::MultiVoiceManager::initialize(nw::snd::internal::driver::MultiVoice* voices, s32 size)
{
    if (!mIsInitialized) {
        nw::snd::internal::driver::MultiVoice* multiVoice = voices;
        s32 i = 0;
        s32 voiceNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)size)) >> 32) >> 6;
        s32 v2 = voiceNum;
        s32 v3 = 0;
        if (v2 > v3) {
            do {
                nw::snd::internal::driver::MultiVoice* multiVoice2 = multiVoice;
                if (!multiVoice2) {
                    multiVoice2 = NULL;
                } else {
                    multiVoice2->construct();
                }
                mFreeList.insert(&mFreeList.mNode, &multiVoice2->mLink);
                i++;
                v2 = i;
                v3 = voiceNum;
                multiVoice = (nw::snd::internal::driver::MultiVoice*)((u8*)multiVoice + 0x60);
            } while (v2 < v3);
        }
        mVoiceLimit = voiceNum;
        mIsInitialized = true;
        mVoiceNum = voiceNum;
    }
}

nw::snd::internal::driver::MultiVoiceManager* nw::snd::internal::driver::MultiVoiceManager::getInstance()
{
    if ((data_007164BC & 1) == 0 && __cxa_guard_acquire((s32*)&data_007164BC) != 0) {
        data_007A3DA0 = 0;
        data_007A3DA4 = 0;
        data_007A3DA8 = (s32)&data_007A3DA8;
        data_007A3DAC = (s32)&data_007A3DA8;
        data_007A3DB0 = 0;
        data_007A3DB4 = (s32)&data_007A3DB4;
        data_007A3DB8 = (s32)&data_007A3DB4;
    }
    return (nw::snd::internal::driver::MultiVoiceManager*)&data_007A3DA0;
}

void nw::snd::internal::driver::MultiVoiceManager::insertByPriority(nw::snd::internal::driver::MultiVoice* voice)
{
    nw::ut::internal::LinkListNode* prev;
    mFreeList.erase(&voice->mLink);
    nw::ut::internal::LinkListNode* linkListNode = &mPriorityList.mNode;
    if (linkListNode != mPriorityList.mNode.mNext) {
        do {
            prev = linkListNode->mPrev;
            if (field<s32>(prev, -0x18) <= voice->mPriority) break;
            linkListNode = prev;
        } while (prev != mPriorityList.mNode.mNext);
    }
    mPriorityList.insert(linkListNode, &voice->mLink);
}

void nw::snd::internal::driver::MultiVoiceManager::updateAll()
{
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    while (next != &mPriorityList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode = next;
        next = next->mNext;
        ((nw::snd::internal::driver::MultiVoice*)((u8*)linkListNode + -0x58))->updateStatus();
    }
    nw::ut::internal::LinkListNode* next2 = mPriorityList.mNode.mNext;
    while (next2 != &mPriorityList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode2 = next2;
        next2 = next2->mNext;
        ((nw::snd::internal::driver::MultiVoice*)((u8*)linkListNode2 + -0x58))->calc();
    }
    nw::ut::internal::LinkListNode* next3 = mPriorityList.mNode.mNext;
    while (next3 != &mPriorityList.mNode) {
        nw::ut::internal::LinkListNode* linkListNode3 = next3;
        next3 = next3->mNext;
        ((nw::snd::internal::driver::MultiVoice*)((u8*)linkListNode3 + -0x58))->update();
    }
}

s32 nw::snd::internal::driver::MultiVoiceManager::getRequiredMemorySize(s32 voiceNum)
{
    return voiceNum * 0x60;
}

void nw::snd::internal::driver::MultiVoiceManager::changePriority(nw::snd::internal::driver::MultiVoice* voice)
{
    mPriorityList.erase(&voice->mLink);
    mFreeList.insert(&mFreeList.mNode, &voice->mLink);
    insertByPriority(voice);
    nw::ut::internal::LinkListNode* next = &voice->mLink;
    while (next != &mPriorityList.mNode) {
        s32 v6 = field<s32>(next, -0x18);
        if (v6 <= 1) break;
        if (v6 != 0x7FFF) ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->updateVoicePriority();
        next = next->mNext;
    }
}

void nw::snd::internal::driver::MultiVoiceManager::requestSync(s32 flags)
{
    nw::ut::internal::LinkListNode* linkListNode2;
    nw::ut::internal::LinkListNode* next = mPriorityList.mNode.mNext;
    if (next == &mPriorityList.mNode) return;
    do {
        u8 v = field<u8>(next, -0x44);
        nw::ut::internal::LinkListNode* linkListNode = next;
        next = next->mNext;
        linkListNode2 = next;
        if (v != 0) field<u16>(linkListNode, -0x38) |= flags;
    } while (linkListNode2 != &mPriorityList.mNode);
}

// Returns how many DSP voices got free that way.
s32 nw::snd::internal::driver::MultiVoiceManager::dropLowestPriorityVoice(s32 priority)
{
    if ((s32)mPriorityList.mCount != 0) {
        nw::ut::internal::LinkListNode* lowest = mPriorityList.mNode.mNext;
        if (field<s32>(lowest, -0x18) <= priority) {
            s32 voiceNum = field<s32>(lowest, -0x50);
            s32 callback = field<s32>(lowest, -0x4C);
            s32 callbackArg = field<s32>(lowest, -0x48);
            ((nw::snd::internal::driver::MultiVoice*)((u8*)lowest + -0x58))->stop();
            ((nw::snd::internal::driver::MultiVoice*)((u8*)lowest + -0x58))->free();
            if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)((u8*)lowest + -0x58), 2, callbackArg);
            return voiceNum;
        }
    }
    return 0;
}

void nw::snd::internal::driver::MultiVoiceManager::finalize()
{
    if (mIsInitialized) {
        while ((s32)mPriorityList.mCount != 0) {
            nw::snd::internal::driver::MultiVoice* multiVoice2 = (nw::snd::internal::driver::MultiVoice*)((u8*)mPriorityList.mNode.mNext + -0x58);
            multiVoice2->stop();
            s32 callback = multiVoice2->mCallback;
            if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)multiVoice2, 1, multiVoice2->mCallbackArg);
            multiVoice2->free();
        }
        while ((s32)mFreeList.mCount != 0) {
            nw::ut::internal::LinkListNode* next = mFreeList.mNode.mNext;
            mFreeList.eraseNode(next);
            ((nw::snd::internal::driver::MultiVoice*)((u8*)next + -0x58))->destruct();
        }
        mIsInitialized = false;
    }
}

void nw::snd::internal::driver::initializeSequenceVariables()
{
    s32 v = 0;
    do {
        s16* p = &sGlobalSequenceVariables[v];
        v += 2;
        *p = -1;
        p[1] = -1;
    } while (v < 16);
}

void nw::snd::internal::driver::Channel::update(bool isPeriodic)
{
    f32 centPitch;
    s32 silenceVolumeTo;
    s32 v = isPeriodic;
    nw::snd::internal::driver::MultiVoice* isActive = (nw::snd::internal::driver::MultiVoice*)mIsActive;
    if (isActive) {
        if (mIsPaused) v = 0;
        s32 silenceCounter = mSilenceCounter;
        if ((u32)silenceCounter < mSilenceFrames) {
            silenceCounter++;
            mSilenceCounter = silenceCounter;
        }
        s32 v2 = (u16)silenceCounter;
        u16 silenceFrames = mSilenceFrames;
        if ((u32)v2 >= silenceFrames) {
            silenceVolumeTo = mSilenceVolumeTo;
        } else {
            u8 silenceVolumeFrom = mSilenceVolumeFrom;
            silenceVolumeTo = (u8)((mSilenceVolumeTo - silenceVolumeFrom) * v2 / silenceFrames + silenceVolumeFrom);
        }
        f32 volume = (f32)(u32)silenceVolumeTo * 0.003921569f * (mInitVolume * mUserVolume);
        if (mEnvelope.mStatus != cEnvStatus_Release || mEnvelope.getValue() >= -90.4f) {
            f32 sweep = 0.0f;
            f32 sweepPitch = mSweepPitch;
            if (sweepPitch != sweep) {
                s32 sweepLength = mSweepLength;
                s32 sweepCounter = mSweepCounter;
                if (sweepLength > sweepCounter) sweep = (f32)(sweepLength - sweepCounter) * sweepPitch / (f32)sweepLength;
            }
            f32 cent = sweep + (f32)(mKey - mOriginalKey) + mUserPitch;
            for (s32 i = 0; i < 4; i++) {
                if (mLfoTargets[i] == cLfoTarget_Pitch) cent = mLfos[i].getValue() + cent;
            }
            if (mCent == cent) {
                centPitch = mCentPitch;
            } else {
                centPitch = nw::snd::internal::Util::calcPitchRatio(toInt(cent * 256.0f));
                mCent = cent;
                mCentPitch = centPitch;
            }
            f32 pan = mInitPan + mUserPan;
            f32 pitch = mTune * mUserPitchRatio * centPitch;
            for (s32 j = 0; j < 4; j++) {
                if (mLfoTargets[j] == cLfoTarget_Pan) pan = mLfos[j].getValue() + pan;
            }
            f32 surroundPan = mInitSurroundPan + mUserSurroundPan;
            if (v != 0) {
                if (mIsAutoSweep) {
                    s32 sweepLength2 = mSweepLength;
                    s32 v5 = mSweepCounter + 5;
                    if (v5 <= sweepLength2) sweepLength2 = v5;
                    mSweepCounter = v5;
                    mSweepCounter = sweepLength2;
                }
                for (s32 k = 0; k < 4; k++) {
                    mLfos[k].update(5);
                }
                mEnvelope.update(5);
            }
            f32 lowPassFreq = mUserLowPassFreq + 1.0f;
            f32 outVolume = nw::snd::internal::Util::calcVolumeRatio(mEnvelope.getValue()) * volume;
            for (s32 m = 0; m < 4; m++) {
                if (mLfoTargets[m] == cLfoTarget_Volume) outVolume = nw::snd::internal::Util::calcVolumeRatio(mLfos[m].getValue() * 6.0f) * outVolume;
            }
            isActive = mVoice;
            if (isActive) {
                isActive->setVolume(outVolume);
                mVoice->setPitch(pitch);
                mVoice->setPan(pan);
                mVoice->setSurroundPan(surroundPan);
                mVoice->setLowPassFreq(lowPassFreq);
                mVoice->setBiquadFilter(mBiquadFilterType, mBiquadFilterValue);
                mVoice->setMainSend(mUserMainSend);
                for (s32 n = 0; n < 2; n++) {
                    isActive = mVoice;
                    isActive->setFxSend((u8)n, mUserFxSends[n]);
                }
            }
        } else {
            isActive = mVoice;
            if (isActive) {
                isActive->stop();
                mVoice->free();
                s32 callback = mCallback;
                mVoice = NULL;
                mIsPaused = false;
                mIsActive = false;
                if (callback != 0) ((void (*)(s32, s32, s32))callback)((s32)this, 0, mCallbackArg);
                isActive = (nw::snd::internal::driver::MultiVoice*)mIsAllocated;
                if (isActive) {
                    mIsAllocated = false;
                    nw::snd::internal::driver::ChannelManager::getInstance()->free(this);
                }
            }
        }
    }
}

s32 nw::snd::internal::driver::Channel::construct()
{
    __aeabi_vec_ctor_nocookie_nodtor(this, (void*)&func_003DBC34, 0x18, 4);
    mDisposer.mDisposeLink.mNext = NULL;
    mDisposer.mDisposeLink.mPrev = NULL;
    field<s32>(this, 0x80) = (s32)data_006F0900;
    mDisposer.mChannel = this;
    mEnvelope.construct();
    __aeabi_vec_ctor_nocookie_nodtor((void*)mLfos, (void*)&func_0041D754, 32, 4);
    mIsPaused = false;
    mIsActive = false;
    mIsAllocated = false;
    mSilenceVolumeFrom = 0;
    mSilenceVolumeTo = 0;
    mSilenceFrames = 0;
    mSilenceCounter = 0;
    mVoice = NULL;
    mLink.mNext = NULL;
    mLink.mPrev = NULL;
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->registerDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&mDisposer);
    return (s32)this;
}

nw::snd::internal::driver::Channel* nw::snd::internal::driver::Channel::destruct()
{
    nw::snd::internal::driver::DisposeCallbackManager::getInstance()->unregisterDisposeCallback((nw::snd::internal::driver::DisposeCallback*)&mDisposer);
    return this;
}

// Sine, triangle, saw, square and random.
void nw::snd::internal::driver::initializeLfoCurves()
{
    __aeabi_memclr((void*)sLfoCurves, 0x200);
    sLfoCurves[0] = (void*)&nw::snd::internal::driver::getSineLfo;
    sLfoCurves[1] = (void*)&nw::snd::internal::driver::getTriangleLfo;
    sLfoCurves[2] = (void*)&nw::snd::internal::driver::getSawLfo;
    sLfoCurves[3] = (void*)&nw::snd::internal::driver::getSquareLfo;
    sLfoCurves[4] = (void*)&nw::snd::internal::driver::getRandomLfo;
}

// Without the sound thread's rest only the command buffers are made, and the memory for the rest is put aside.
void sead::AudioRenderer::initialize()
{
    nw::snd::SoundSystemParam soundSystemParam;
    u8 soundThreadCore = mSoundThreadCore;
    bool isProfiling = mIsProfiling;
    bool createsAuxThread = mCreatesAuxThread;
    f32 soundThreadPriority = flt(mSoundThreadPriority);
    f32 taskThreadPriority = flt(mTaskThreadPriority);
    f32 soundThreadStackSize = flt(mSoundThreadStackSize);
    f32 taskThreadStackSize = flt(mTaskThreadStackSize);
    bool createsSoundThread = mCreatesSoundThread;
    f32 profileNum = flt(mProfileNum);
    mIsInitialized = true;
    (f32&)mParam.mSoundThreadPriority = soundThreadPriority;
    (f32&)mParam.mSoundThreadStackSize = soundThreadStackSize;
    (f32&)mParam.mTaskThreadPriority = taskThreadPriority;
    (f32&)mParam.mTaskThreadStackSize = taskThreadStackSize;
    mParam.mSoundThreadCore = soundThreadCore;
    mParam.mCreatesSoundThread = createsSoundThread;
    mParam.mIsProfiling = isProfiling;
    (f32&)mParam.mProfileNum = profileNum;
    mParam.mCreatesAuxThread = createsAuxThread;
    if (!mIsOnlyCommandsInitialized) {
        initializeSdk();
        s32 v3 = nw::snd::getSoundSystemMemorySize(&mParam);
        mWorkSize = v3;
        void* p = operator new[](v3, mHeap, 32);
        mWork = p;
        nw::snd::initializeSoundSystem(&mParam, (u8*)p);
        mIsSoundSystemInitialized = true;
        return;
    }
    sead::Heap* heap = mHeap;
    void* p2 = operator new[](nw::snd::getDriverCommandMemorySize(&mParam), heap, 32);
    mCommandWork = p2;
    nw::snd::initializeDriverCommands(&mParam, (u8*)p2);
    f32 soundThreadCore2 = flt(mParam.mSoundThreadCore);
    f32 soundThreadStackSize2 = flt(mParam.mSoundThreadStackSize);
    f32 soundThreadCommandSize = flt(mParam.mSoundThreadCommandSize);
    f32 taskThreadPriority2 = flt(mParam.mTaskThreadPriority);
    f32 taskThreadStackSize2 = flt(mParam.mTaskThreadStackSize);
    f32 taskThreadCommandSize = flt(mParam.mTaskThreadCommandSize);
    f32 x25 = field<f32>(this, 0x4C);
    (f32&)soundSystemParam.mSoundThreadPriority = flt(mParam.mSoundThreadPriority);
    (f32&)soundSystemParam.mSoundThreadCore = soundThreadCore2;
    (f32&)soundSystemParam.mSoundThreadStackSize = soundThreadStackSize2;
    (f32&)soundSystemParam.mSoundThreadCommandSize = soundThreadCommandSize;
    (f32&)soundSystemParam.mTaskThreadPriority = taskThreadPriority2;
    (f32&)soundSystemParam.mTaskThreadStackSize = taskThreadStackSize2;
    (f32&)soundSystemParam.mTaskThreadCommandSize = taskThreadCommandSize;
    field<f32>(&soundSystemParam, 0x1C) = x25;
    s32 profileNum2 = mParam.mProfileNum;
    soundSystemParam.mSoundThreadCommandSize = 0;
    soundSystemParam.mTaskThreadCommandSize = 0;
    soundSystemParam.mProfileNum = profileNum2;
    s32 v12 = nw::snd::getSoundSystemMemorySize(&soundSystemParam);
    mWorkSize = v12;
    mWork = operator new[](v12, mHeap, 32);
}

void sead::AudioRenderer::clearFx(s32 bus, s32 fadeFrames)
{
    nw::snd::clearEffects(bus != 0 && bus == 1 ? 1 : 0, fadeFrames);
}

void sead::AudioRenderer::appendFx(s32 bus, sead::AudioFxObjectCtr* fx)
{
    s32 auxBus = bus != 0 && bus == 1 ? 1 : 0;
    sead::AudioFxObjectCtr* audioFxObjectCtr = sead::DynamicCast<sead::AudioFxObjectCtr>(fx);
    AudioFxKind kind = (audioFxObjectCtr ? audioFxObjectCtr : audioFxObjectCtr)->mKind;
    void* fx2 = fx->mFx;
    nn::snd::FxReverb* effect = (nn::snd::FxReverb*)vcall<s32>(fx2, 0x18);
    if (kind == cAudioFxKind_SoftwareReverb) {
        nw::snd::appendSoftwareReverb(auxBus, (s32)effect);
        return;
    }
    if (kind == cAudioFxKind_SoftwareDelay) {
        nw::snd::appendSoftwareDelay(auxBus, (s32)effect);
        return;
    }
    if (kind == cAudioFxKind_DspReverb) {
        void* fx3 = fx->mFx;
        nw::snd::appendReverb(auxBus, effect, (nn::snd::FxReverbParam*)vcall<s32>(fx3, 0x1C));
        return;
    }
    if (kind != cAudioFxKind_DspDelay) {
        nw::snd::appendEffect(auxBus, (nw::snd::FxBase*)effect);
        return;
    }
    void* fx4 = fx->mFx;
    nw::snd::appendDelay(auxBus, (nn::snd::FxDelay*)effect, (nn::snd::FxDelayParam*)vcall<s32>(fx4, 0x1C));
}

bool sead::AudioRenderer::isFxCleared(s32 bus)
{
    return sHardwareManager.isEffectListEmpty(bus != 0 && bus == 1 ? 1 : 0);
}

void sead::AudioRenderer::finalize()
{
    nw::snd::finalizeSoundSystem();
    finalizeSdk();
    void* work = mWork;
    if (work) {
        deleteArray(work);
        mWork = NULL;
    }
    void* commandWork = mCommandWork;
    if (commandWork) {
        deleteArray(commandWork);
        mCommandWork = NULL;
    }
    mIsInitialized = false;
    mIsSoundSystemInitialized = false;
}

bool nw::snd::internal::driver::HardwareManager::isEffectListEmpty(s32 bus)
{
    s32 v2;
    if ((s32)mEffects[bus].mCount == 0) {
        s32 v = (s32)((u8*)this + bus * 16);
        if (field<u8>(v, 0x294) == 0 && field<u8>(v, 0x29C) == 0) {
            v2 = 1;
            return v2;
        }
    }
    v2 = 0;
    return v2;
}

void nw::snd::internal::TaskManager::cancelWait()
{
    mIsWaitCanceled = true;
    mQueue.push(0);
}

sead::BlockingQueue* nw::snd::internal::TaskManager::finalize()
{
    mLock.mLockCount = -1;
    mQueue.finalize();
    return &mQueue;
}

void sead::BlockingQueue::finalize()
{
    mLock.mLockCount = -1;
}
