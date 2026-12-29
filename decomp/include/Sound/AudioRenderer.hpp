#pragma once

#include "Library/LightSemaphore.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/OsConfigDsp.hpp"
#include "Library/SndOutputMode.hpp"
#include "Library/SndSequenceTrackParam.hpp"
#include "Library/SndVoicePlayPosition.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Resource/ResourceMgrCreate.hpp"
#include "Sound/HardwareManagerSoftwareEffects.hpp"
#include "Sound/SoundThreadProfile.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "Types.hpp"

struct S_001103B0_0;
struct S_001103B0_28;
struct S_003D2908;
struct S_003D29AC;
struct S_003D29F4;
struct S_003D2AEC;
struct S_003DCB24;
struct S_003DCB24_;
struct S_003DDBD0;
struct S_004082C8_14;
struct S_004083F8_0;
struct S_00412E2C;
struct S_00414348_1C;
struct S_00417DE4_0;
struct S_00417DE4_8;
struct S_00418648_10;
struct S_0041CE60_164;
struct S_0048F0B0_4;
struct S_0048F0B0_4_0;
struct S_00676328;
struct S_C_006F572C_0;
namespace nn { namespace applet { class SleepAcceptedCallback; } }
namespace nn { namespace snd { class AdpcmContext; } }
namespace nn { namespace snd { class DspInterface; } }
namespace nn { namespace snd { class DspMasterSettings; } }
namespace nn { namespace snd { class DspVoiceStatus; } }
namespace nn { namespace snd { class FxDelay; } }
namespace nn { namespace snd { class FxDelayConfig; } }
namespace nn { namespace snd { class FxDelayParam; } }
namespace nn { namespace snd { class FxReverb; } }
namespace nn { namespace snd { class FxReverbConfig; } }
namespace nn { namespace snd { class FxReverbParam; } }
namespace nn { namespace snd { class MasterSettings; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }
namespace nn { namespace snd { class SoundThread; } }
namespace nn { namespace snd { class ThreadParameter; } }
namespace nn { namespace snd { class VoiceManager; } }
namespace nw { namespace snd { class FxBase; } }
namespace nw { namespace snd { class SoundSystemParam; } }
namespace nw { namespace snd { namespace internal { class Command; } } }
namespace nw { namespace snd { namespace internal { class DriverCommandManager; } } }
namespace nw { namespace snd { namespace internal { class PoolImpl; } } }
namespace nw { namespace snd { namespace internal { class ThreadStack; } } }
namespace nw { namespace snd { namespace internal { namespace driver { class Channel; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class ChannelManager; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class HardwareManager; } } } }
namespace nw { namespace snd { namespace internal { namespace driver { class SoundThread; } } } }
namespace nw { namespace ut { class BinaryFileHeader; } }
namespace sead { class AudioFxObjectCtr; }
namespace sead { class AudioRenderer; }
namespace sead { class BlockingQueue; }
namespace sead { class Heap; }

// 0x4 bytes, as far as is known
struct S_003DCB24
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003DCB24_
{
    s32 unk0; // 0
};

// The thread that is woken by the DSP for every sound frame of about 5 ms.
// 0x50 bytes, as far as is known
class nn::snd::SoundThread
{
public:
    static nn::snd::SoundThread* getInstance(); // 003DCE04
    s32 start(nn::snd::ThreadParameter* parameter, s32 frameCallback, s32 frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, u8 core); // 003DCFD0
    void finalize(); // 003DD098
    static void threadFunction(nn::snd::SoundThread* thread); // 003DD17C
    void run(); // 003DD194
    s32 createAuxThread(s32 stack, s32 stackSize, s32 priority); // 003DD318
    void setTickEnabled(bool isEnabled); // 003DD428
    nn::snd::SoundThread* destruct(); // 003DD438
    static void auxThreadFunction(); // 003DE1B0
    s32 create(s32 userCallback, s32 userCallbackArg, s32 stack, s32 stackSize, s32 priority, u8 core); // 003DCEAC
    nn::os::Tick getTick(); // 003DD07C

    nn::os::Tick mTick; // 0
    bool mIsTickEnabled; // 8
    u8 unk9[0x3];
    bool mIsCreated; // C
    bool mIsRunning; // D
    bool mIsAuxCreated; // E
    bool mIsAuxRunning; // F
    nn::os::Thread mThread; // 10
    nn::os::Thread mAuxThread; // 18
    s32 mFrameCallback; // 20
    s32 mFrameCallbackArg; // 24
    s32 mUserCallback; // 28
    s32 mUserCallbackArg; // 2C
    u8 mCore; // 30
    u8 unk31[0x3];
    nn::os::CriticalSection mLock; // 34
    nn::os::LightEvent mAuxStartEvent; // 40
    nn::os::LightEvent mAuxDoneEvent; // 48
};

// 0x34 bytes, as far as is known
class nn::snd::FxReverbConfig
{
public:
    u16 mDirtyFlags; // 0
    u16 mIsEnabled; // 2
    u8 unk4[0x2];
    u16 mChannelNum; // 6
    s32 mBufferAddresses[5]; // 8
    u16 mEarlyReflectionFrames; // 1C
    u16 mPreDelayFrames; // 1E
    u16 mCombFilterFrames[2]; // 20
    u16 mAllPassFilterFrames; // 24
    u16 mEarlyGain; // 26
    u16 mFusedGain; // 28
    u16 mColoration; // 2A
    u16 mCombFilterGains[2]; // 2C
    u16 mDampingCoefs[2]; // 30
};

// 0x14 bytes, as far as is known
class nn::snd::FxDelayConfig
{
public:
    u16 mDirtyFlags; // 0
    u16 mIsEnabled; // 2
    u8 unk4[0x2];
    u16 mChannelNum; // 6
    s32 mBufferAddress; // 8
    u16 mDelayFrames; // C
    u16 mFeedbackGain; // E
    u16 mLowPassCoefs[2]; // 10
};

// 0x780 bytes, as far as is known
struct S_003DDBD0
{
    u8 unk0[0x780];
};

// 0xc bytes, as far as is known
struct S_004083F8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x24 bytes, as far as is known
class nw::snd::SoundSystemParam
{
public:
    s32 mSoundThreadPriority; // 0
    s32 mSoundThreadCore; // 4
    s32 mSoundThreadStackSize; // 8
    s32 mSoundThreadCommandSize; // C
    s32 mTaskThreadPriority; // 10
    s32 mTaskThreadStackSize; // 14
    s32 mTaskThreadCommandSize; // 18
    bool mCreatesSoundThread; // 1C
    bool mIsProfiling; // 1D
    bool mCreatesAuxThread; // 1E
    u8 unk1F[0x1];
    s32 mProfileNum; // 20
};

// The 3DS library's ring buffer between threads: whoever finds it full or empty can wait.
// 0x34 bytes, as far as is known
class sead::BlockingQueue
{
public:
    bool tryPush(s32 item); // 00676328
    void push(s32 item); // 0067660C
    bool tryPushFront(s32 item); // 00676478
    void pushFront(s32 item); // 006763A8
    s32 pop(); // 00676530
    bool tryPop(s32* out); // 0067629C
    void init(s32* buffer, s32 capacity); // 001103B0
    void finalize(); // 006766E8
    void destruct(); // 00676724

    s32* mBuffer; // 0
    nn::os::LightSemaphore mItemSemaphore; // 4
    nn::os::LightSemaphore mRoomSemaphore; // C
    nn::os::CriticalSection mLock; // 14
    s32 mCapacity; // 20
    s32 mFirst; // 24
    s32 mNum; // 28
    s32 mWaitingPopNum; // 2C
    s32 mWaitingPushNum; // 30
};

// The game's thread writes commands into a ring of memory; the sound thread carries them out and sends them back.
// 0x190 bytes, as far as is known
class nw::snd::internal::DriverCommandManager
{
public:
    DriverCommandManager(); // 00412FD4
    void processCommand(); // 00412D48
    static nw::snd::internal::DriverCommandManager* getInstanceForTaskThread(); // 00412F58
    void finalize(); // 00412FB4
    static void processCommandList(nw::snd::internal::Command* command); // 0040FAC4
    static nw::snd::internal::DriverCommandManager* getInstance(); // 00412BB4
    nw::snd::internal::Command* allocCommand(s32 wordCount); // 00412A3C
    void* tryAllocMemory(s32 wordCount); // 00412D94
    s32 pushCommand(nw::snd::internal::Command* command); // 00412C68
    s32 flushCommand(bool isForced); // 00412C8C
    void waitCommandReply(s32 tag); // 00412EF4
    void recvCommandReply(); // 00412E2C
    void initialize(void* memory, u32 size); // 004129E0
    nw::snd::internal::DriverCommandManager* destruct(); // 006766F4

    sead::BlockingQueue mSendQueue; // 0
    s32 mSendMessages[32]; // 34
    sead::BlockingQueue mReplyQueue; // B4
    s32 mReplyMessages[33]; // E8
    nw::snd::internal::Command* mCommandListBegin; // 16C
    nw::snd::internal::Command* mCommandListEnd; // 170
    s32 mCommandTag; // 174
    s32 mFinishedTag; // 178
    u32* mCommandMemory; // 17C
    u32 mCommandMemoryWordCount; // 180
    u32 mWriteIndex; // 184
    u32 mReadIndex; // 188
    bool mIsMemoryFull; // 18C
    bool mIsInitialized; // 18D
    u8 unk18E[0x2];
};

// 0x24 bytes, as far as is known
struct S_003D2908
{
    s32 unk0; // 0
    nw::ut::BinaryFileHeader* unk4; // 4
    s32 unk8; // 8
    u8 unkC[0x8];
    u16 unk14; // 14
    u8 unk16[0xa];
    u16 unk20; // 20
    u8 unk22[0x2];
};

// 0x4 bytes, as far as is known
class nw::snd::internal::PoolImpl
{
public:
    s32 createImpl(void* buffer, u32 size, u32 objectSize); // 0041D79C
    void destroyImpl(void* buffer, u32 size); // 0041D7FC
    void freeImpl(void* object); // 0041D830
    void* allocImpl(); // 0041D840
    s32 countImpl(); // 0056F134

    nw::snd::internal::PoolImpl* mNext; // 0
};

// The channels in use and the memory for all of them.
// 0x20 bytes, as far as is known
class nw::snd::internal::driver::ChannelManager
{
public:
    void initialize(s32 buffer, s32 size); // 00417DE4
    static nw::snd::internal::driver::ChannelManager* getInstance(); // 00417E24
    void updateAll(); // 00417E80
    s32 getRequiredMemorySize(s32 channelNum); // 00417EB8
    void free(nw::snd::internal::driver::Channel* channel); // 00417F50
    nw::snd::internal::driver::Channel* alloc(); // 00417F8C
    void finalize(); // 00417FC4

    nw::snd::internal::PoolImpl mFreePool; // 0
    nw::ut::internal::LinkListImpl mChannels; // 4
    bool mIsInitialized; // 10
    u8 unk11[0x3];
    s32 mChannelNum; // 14
    s32 mBuffer; // 18
    s32 mBufferSize; // 1C
};

// 0xc bytes, as far as is known
class nw::snd::FxBase
{
public:
    u8 unk0[0x4];
    nw::ut::internal::LinkListNode mLink; // 4
};

// 0x8 bytes, as far as is known
struct S_0041CE60_164
{
    u8 unk0[0x8];
};

// 0x44 bytes, as far as is known
struct S_C_006F572C_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
    s32 unk40; // 40
};

// 0x1c bytes, as far as is known
struct S_0048F0B0_4_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x4 bytes, as far as is known
struct S_001103B0_0
{
    S_00676328* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001103B0_28
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_004082C8_14
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_00412E2C
{
    S_00412E2C* unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x12 bytes, as far as is known
struct S_00414348_1C
{
    u8 unk0[0x11];
    u8 unk11; // 11
};

// 0x4 bytes, as far as is known
struct S_00417DE4_8
{
    S_00417DE4_8* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00418648_10
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00417DE4_0
{
    S_00417DE4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0048F0B0_4
{
    S_0048F0B0_4_0* unk0; // 0
};

// The 24 voices of the DSP and which of them are in use.
// 0x1640 bytes, as far as is known
class nn::snd::VoiceManager
{
public:
    void initialize(); // 0010DE90
    void finalize(); // 003DC828
    void free(nn::snd::Voice* voice); // 003DC834
    void changePriority(nn::snd::Voice* voice, s32 priority); // 003DC538
    nn::snd::Voice* alloc(s32 priority, s32 callback, s32 callbackArg); // 003DC3A8
    void sendParameter(); // 003DC614
    void resendParameter(); // 003DC648
    void distributeCycles(s32 cycleLimit, s32 frameCycles); // 003DC67C
    void sendWaveBuffers(); // 003DC7F4
    void updateStatus(s32 index, nn::snd::DspVoiceStatus* status); // 003E1068

    s32 mUsedMask; // 0
    nn::snd::Voice* mFirst; // 4
    nn::snd::Voice* mLast; // 8
    u16 mUsedCount; // C
    bool mSubtractsOverrun; // E
    u8 unkF[0x1];
    nn::os::CriticalSection mLock; // 10
    nn::snd::Voice mVoiceObjects[24]; // 1C
    nn::snd::VoiceImpl mVoiceImpls[24]; // A3C
    nn::snd::Voice* mVoices[24]; // 15DC
    u8 unk163C[0x4];
};

// The settings as the sound thread sends them to the DSP.
// 0x40 bytes, as far as is known
class nn::snd::DspMasterSettings
{
public:
    ~DspMasterSettings(); // 003DE10C
    void setSurroundDepth(f32 depth); // 003DDE34
    bool setSpeakerPosition(u8 position); // 003DE064
    void initialize(); // 003DDBA8
    void callAuxCallback(s32 bus, s32* samples); // 003DDBD0
    void reset(); // 003DDC50
    void setAuxReturnVolume(s32 bus, f32 volume); // 003DDF70
    void setOutputMode(SndOutputMode mode); // 003DDF94
    void setAuxCallback(s32 bus, s32 callback, s32 arg); // 003DDFC8
    void setOutputBufferNum(u16 num); // 003DE034
    void setHeadphoneConnected(bool isConnected); // 003DE058
    void finalize(); // 003DE0EC
    void setAuxEnabled(s32 bus, bool isEnabled); // 003DE088
    void setMasterVolume(f32 volume); // 003DDE0C
    void resendParameter(); // 003DDE84

    bool mIsInitialized; // 0
    u8 mClippingMode; // 1
    SndOutputMode mOutputMode; // 2
    u8 mSyncMode; // 3
    f32 mMasterVolume; // 4
    f32 mMasterVolumeScale; // 8
    f32 mAuxReturnVolumes[2]; // C
    s32 mAuxCallbacks[2]; // 14
    s32 mAuxCallbackArgs[2]; // 1C
    bool mIsAuxFrontBypass[2]; // 24
    u8 unk26[0x1];
    u8 mSpeakerPosition; // 27
    u16 mSurroundDepth; // 28
    u16 mRearRatio; // 2A
    s32 unk2C; // 2C
    bool mIsAuxEnabled[2]; // 30
    u16 mOutputBufferNum; // 32
    nn::os::CriticalSection mLock; // 34
};

// 0xc bytes, as far as is known
struct S_003D29AC
{
    u16 unk0; // 0
    u8 unk2[0x2];
    u16 unk4; // 4
    u8 unk6[0x2];
    u8 unk8; // 8
    u8 unk9[0x3];
};

// 0x10 bytes, as far as is known
struct S_003D29F4
{
    u16 unk0; // 0
    u8 unk2[0x2];
    S_003D29AC unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003D2AEC
{
    s32 unk0; // 0
};

// 0xc bytes, as far as is known
class nn::snd::ThreadParameter
{
public:
    s32 mStack; // 0
    s32 mStackSize; // 4
    s32 mPriority; // 8
};

// Output mode, master volume and the effects on the two auxiliary buses.
// 0x2b0 bytes, as far as is known
class nw::snd::internal::driver::HardwareManager
{
public:
    HardwareManager(); // 004188A4
    void initialize(); // 00418020
    void appendSoftwareDelay(s32 bus, nn::snd::SoftwareDelay* delay); // 00418320
    void appendSoftwareReverb(s32 bus, nn::snd::SoftwareReverb* reverb); // 00418384
    bool appendEffect(s32 bus, nw::snd::FxBase* effect); // 004183E8
    bool appendDelay(s32 bus, nn::snd::FxDelay* delay, nn::snd::FxDelayParam* param); // 00418180
    bool appendReverb(s32 bus, nn::snd::FxReverb* reverb, nn::snd::FxReverbParam* param); // 00418250
    void clearEffects(s32 bus, s32 fadeFrames); // 0041810C
    void finalizeEffects(s32 bus); // 00418498
    static void auxCallback(s32 samples, s32 sampleNum, s32 bus); // 00418588
    void update(); // 00418648
    void finalize(); // 0041884C
    bool isEffectListEmpty(s32 bus); // 0056D50C
    f32 getOutputVolume(); // 0056D4D0

    bool mIsInitialized; // 0
    u8 mOutputMode; // 1
    u8 mInterpolationType; // 2
    u8 unk3[0x1];
    nw::snd::internal::MoveValue mMasterVolume; // 4
    nw::snd::internal::MoveValue mAuxFadeVolumes[2]; // 14
    nw::snd::internal::MoveValue mAuxUserVolumes[2]; // 34
    nw::ut::internal::LinkListImpl mEffects[2]; // 54
    s32 mSavedAuxCallbacks[2]; // 6C
    s32 mBiquadFilterTable[128]; // 74
    s32 mSavedAuxCallbackArgs[2]; // 274
    u8 unk27C[0x4];
    s64 mEffectTicks[2]; // 280
    nw::snd::internal::driver::HardwareEffectSlot mHardwareEffects[4]; // 290
};

// 0x8 bytes, as far as is known
class nw::snd::internal::ThreadStack
{
public:
    void finalize(); // 0040F528
    nw::snd::internal::ThreadStack* destruct(); // 0040F538

    s32 mAddress; // 0
    s32 mSize; // 4
};

// Starts the DSP and the sound library and puts effects on its two buses.
// 0x8c bytes
class sead::AudioRenderer
{
public:
    AudioRenderer(); // 0010B6E0
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual ~AudioRenderer(); // 0048F260 v08
    virtual void initialize(); // 0048EF78 v10
    virtual void finalize(); // 0048F20C v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual void appendFx(s32 bus, sead::AudioFxObjectCtr* fx); // 0048F0B0 v24
    virtual void clearFx(s32 bus, s32 fadeFrames); // 0048F094 v28
    virtual bool isFxCleared(s32 bus); // 0048F1EC v2C
    virtual s32 vf30() { return 0; } // never called: not in the game, v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual s32 vf38() { return 0; } // never called: not in the game, v38
    virtual void initializeSdk(); // 003DE268 v3C
    virtual void finalizeSdk(); // 003D2F98 v40
    void setThreadPriorities(s32 soundThreadPriority, s32 taskThreadPriority); // 0010B6D4

    s32 unk4; // 4
    s32 mSoundThreadPriority; // 8
    s32 mTaskThreadPriority; // C
    s32 mSoundThreadStackSize; // 10
    s32 mTaskThreadStackSize; // 14
    sead::Heap* mHeap; // 18
    void* mWork; // 1C
    s32 mWorkSize; // 20
    u8 mSoundThreadCore; // 24
    bool mCreatesSoundThread; // 25
    bool mIsProfiling; // 26
    u8 unk27[0x1];
    s32 mProfileNum; // 28
    bool mCreatesAuxThread; // 2C
    u8 unk2D[0x3];
    nw::snd::SoundSystemParam mParam; // 30
    bool mIsInitialized; // 54
    u8 unk55[0x3];
    void* mCommandWork; // 58
    bool mIsOnlyCommandsInitialized; // 5C
    bool mIsSoundSystemInitialized; // 5D
    u8 unk5E[0x2];
    s32 unk60; // 60
    s32 unk64; // 64
    s32 unk68; // 68
    s32 unk6C; // 6C
    sead::CriticalSection unk70; // 70
    u8 unk84[0x8];
};

extern u8 data_006F5778[];
inline sead::AudioRenderer::~AudioRenderer()
{
    unk4 = (s32)data_006F5778;
}

namespace nn { namespace dsp { s32 initialize(); } } // 003D2810
namespace nn { namespace dsp { s32 setSemaphore(u16 mask); } } // 003D28DC
namespace nn { namespace dsp { void flushBuffer(S_003D2908* address, s32 size); } } // 003D2908
namespace nn { namespace dsp { s32 flushDataCache(s32 address, s32 size); } } // 003D290C
namespace nn { namespace dsp { s32 isRecvDataReady(u16 index, u8* isReady); } } // 003D2948
namespace nn { namespace dsp { s32 unloadComponent(); } } // 003D297C
namespace nn { namespace dsp { s32 writePipe(s32 pipe, void* data, s32 size); } } // 003D29AC
namespace nn { namespace dsp { s32 readPipe(s32 pipe, void* buffer, s32 size, u16* readSize); } } // 003D29F4
namespace nn { namespace dsp { s32 loadDefaultComponent(); } } // 003D2A48
namespace nn { namespace dsp { s32 setSemaphoreMask(u16 mask); } } // 003D2AC0
namespace nn { namespace dsp { s32 getSemaphoreEvent(s32* event); } } // 003D2AEC
namespace nn { namespace dsp { s32 registerInterruptEvent(s32 event, s32 interrupt, s32 pipe); } } // 003D2B18
namespace nn { namespace dsp { bool unregisterSleepCallbacks(s32 sleep); } } // 003D2BB0
namespace nn { namespace dsp { bool registerSleepCallbacks(s32 sleep, s32 wakeUp, s32 orderToWaitForFinalize); } } // 003D2C00
namespace nn { namespace dsp { s32 convertAddressFromDsp(s32 dspAddress, s32* address); } } // 003D2C58
namespace nn { namespace dsp { void sleep_003D2C98(); } } // 003D2C98
namespace nn { namespace dsp { s32 cmdSetSemaphore(s32* session, u16 mask); } } // 003D2D08
namespace nn { namespace dsp { s32 cmdFlushDataCache(s32* session, s32 process, s32 address, s32 size); } } // 003D2D40
namespace nn { namespace dsp { s32 cmdRecvDataIsReady(s32* session, u16 index, u8* isReady); } } // 003D2D7C
namespace nn { namespace dsp { s32 cmdSetSemaphoreMask(s32* session, u16 mask); } } // 003D2DC0
namespace nn { namespace dsp { s32 cmdWriteProcessPipe(s32* session, s32 pipe, s32 data, s32 size); } } // 003D2DF8
namespace nn { namespace dsp { s32 cmdReadPipeIfPossible(s32* session, s32 pipe, s32 peer, s32 buffer, s32 size, s32 readSize); } } // 003D2E40
namespace nn { namespace dsp { s32 cmdGetSemaphoreEventHandle(s32* session, s32* event); } } // 003D2EA8
namespace nn { namespace dsp { s32 cmdRegisterInterruptEvents(s32* session, s32 event, s32 interrupt, s32 pipe); } } // 003D2EDC
namespace nn { namespace dsp { s32 cmdConvertProcessAddressFromDspDram(s32* session, s32 dspAddress, s32* address); } } // 003D2F18
namespace nn { namespace dsp { s32 cmdRecvData(s32* session, u16 index, u16* data); } } // 003D2F54
namespace nn { namespace snd { s32 initialize(); } } // 003DBB7C
namespace nn { namespace snd { void clearAuxEffects(s32 bus); } } // 003DBC38
void func_003DC8EC(); // 003DC8EC
namespace nn { namespace snd { void finalizeSoundThread(); } } // 003DD088
namespace nn { namespace snd { nn::snd::SoundThread* enableSoundThreadTickCounter(bool isEnabled); } } // 003DD410
namespace nn { namespace snd { void getAuxCallback(s32 bus, s32* outCallback, s32* outArg); } } // 003DD48C
namespace nn { namespace snd { void waitForDspSync(nn::os::Tick* outTicks); } } // 003DD4A4
namespace nn { namespace snd { void waitForDspSync(); } } // 003DD5A0
namespace nn { namespace snd { void decodeAdpcm(s32 data, s32 outSamples, s32 coefs, nn::snd::AdpcmContext* context, s32 sampleNum); } } // 003DD64C
namespace nn { namespace snd { void setMasterVolume(f32 volume); } } // 003DD770
namespace nn { namespace snd { void clearAuxCallback(s32 bus); } } // 003DD77C
namespace nn { namespace snd { void initializeFxConfigs(s32 configs); } } // 003DD7D0
namespace nn { namespace snd { s32 getFxConfigs(); } } // 003DD93C
namespace nn { namespace snd { void sendFxConfigs(s32 configs); } } // 003DD948
namespace nn { namespace snd { s32 finalizeFxConfigs(); } } // 003DDB48
namespace nn { namespace snd { s32 startSoundThread(nn::snd::ThreadParameter* parameter, s32 frameCallback, nw::snd::internal::driver::SoundThread* frameCallbackArg, nn::snd::ThreadParameter* auxParameter, s32 userCallback, s32 userCallbackArg, u8 coreNo); } } // 003DDB68
namespace nn { namespace snd { bool isHeadphoneConnected(); } } // 003DE110
namespace nn { namespace snd { SndOutputMode getOutputMode(); } } // 003DE120
namespace nn { namespace snd { void sendParameterToDsp(); } } // 003DE12C
namespace nn { namespace snd { void registerAuxCallback(s32 bus, s32 callback, s32 arg); } } // 003DE198
namespace nn { namespace snd { s32 finalize(); } } // 003E0144
namespace nn { namespace applet { void addSleepAcceptedCallback(nn::applet::SleepAcceptedCallback* callback); } } // 003E45D0
namespace nw { namespace snd { void initializeSoundSystem(nw::snd::SoundSystemParam* param, u8* work); } } // 00408030
namespace nw { namespace snd { bool appendDelay(u8 bus, nn::snd::FxDelay* delay, nn::snd::FxDelayParam* param); } } // 00408254
namespace nw { namespace snd { bool appendReverb(u8 bus, nn::snd::FxReverb* reverb, nn::snd::FxReverbParam* param); } } // 004082C8
namespace nw { namespace snd { bool appendSoftwareDelay(u8 bus, s32 delay); } } // 00408368
namespace nw { namespace snd { bool appendSoftwareReverb(u8 bus, s32 reverb); } } // 004083B0
namespace nw { namespace snd { bool appendEffect(u8 bus, nw::snd::FxBase* effect); } } // 004083F8
namespace nw { namespace snd { bool isSoundSystemInitialized(); } } // 00408458
namespace nw { namespace snd { s32 getSoundSystemMemorySize(nw::snd::SoundSystemParam* param); } } // 00408468
namespace nw { namespace snd { void initializeDriverCommands(nw::snd::SoundSystemParam* param, u8* work); } } // 004084F8
namespace nw { namespace snd { s32 getDriverCommandMemorySize(nw::snd::SoundSystemParam* param); } } // 0040854C
namespace nw { namespace snd { void finalizeSoundSystem(); } } // 0040855C
namespace nw { namespace snd { void clearEffects(u8 bus, s32 fadeFrames); } } // 00412E98
namespace nw { namespace snd { namespace internal { namespace driver { void initializeSequenceVariables(); } } } } // 0041BD4C
namespace nw { namespace snd { namespace internal { namespace driver { void initializeLfoCurves(); } } } } // 0041D614

extern bool sIsSndInitialized;
extern bool sIsSndSleeping;
extern bool sIsSndSleepRequested;
extern bool sIsSndWaitingForFinalize;
extern s8 sIsSndHeadphoneConnected;
extern nn::os::LightEvent sSndWakeUpEvent;
extern s32 sMaxVoiceNum;
extern nw::snd::internal::ThreadStack sTaskThreadStack;
extern bool sIsDspWakeUpPending;
extern bool sIsDspComponentLoaded;
extern bool sIsDspSleeping;
extern u16 sDspProgramMask;
extern u16 sDspDataMask;
extern s32 sDspSession;
extern s32 sDspComponent;
extern s32 sDspComponentSize;
extern s32 sDspSleepCallbacks;
extern s32 sDspWakeUpCallbacks;
extern s32 sDspFinalizeCallbacks;
extern nn::snd::MasterSettings sMasterSettings;
extern nn::snd::DspInterface sDspInterface;
extern nw::snd::internal::driver::HardwareManager sHardwareManager;
extern nn::snd::DspMasterSettings sDspMasterSettings;
