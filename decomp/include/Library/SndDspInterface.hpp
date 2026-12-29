#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Library/SndOutputMode.hpp"
#include "Library/Sound/DspDebugInfo.hpp"
#include "Library/Sound/DspSavedStatus.hpp"
#include "Types.hpp"

struct S_003DE544_12F0;
struct S_003DE544_12F8;
namespace nn { namespace snd { class DspConfig; } }
namespace nn { namespace snd { class DspInterface; } }
namespace nn { namespace snd { class DspStatus; } }
namespace nn { namespace snd { class DspVoiceConfig; } }
namespace nn { namespace snd { class DspVoiceStatus; } }
namespace nn { namespace snd { class FxDelayConfig; } }
namespace nn { namespace snd { class FxReverbConfig; } }
namespace nn { namespace snd { class MixParam; } }
namespace nn { namespace snd { class OutputCapture; } }
namespace nn { namespace snd { class VoiceManager; } }
namespace nn { namespace snd { class WaveBuffer; } }

// The memory shared with the DSP; there are two sets of it that take turns.
// 0x15b0 bytes, as far as is known
class nn::snd::DspInterface
{
public:
    ~DspInterface(); // 003DFC88
    bool setHeadphoneConnected(bool isConnected); // 003DF474
    bool setDelay(s32 bus, nn::snd::FxDelayConfig* config); // 003DECE8
    bool setReverb(s32 bus, nn::snd::FxReverbConfig* config); // 003DEE98
    void setMasterVolume(f32 volume); // 003DEBDC
    void setAuxReturnVolume(s32 bus, f32 volume); // 003DEDCC
    void setAuxEnabled(s32 bus, bool isEnabled); // 003DE70C
    void setAuxFrontBypass(s32 bus, bool isBypassed); // 003DEC7C
    void setRearRatio(s32 ratio); // 003DE778
    void setSurroundDepth(s32 depth); // 003DEC28
    void setClippingMode(u16 mode); // 003DEB94
    void setOutputBufferNum(u16 num); // 003DF430
    void setSyncMode(u16 mode); // 003DE6C8
    void setOutputMode(SndOutputMode mode); // 003DEFE4
    s32 initialize(bool isWakeUp); // 003DE544
    void sendParameter(); // 003DE7C8
    void waitForSync(); // 003DFA68
    bool setVoiceMix(s32 voice, nn::snd::MixParam* mix); // 003DE900
    bool setVoiceInterpolation(s32 voice, u8 type, u8 polyphaseFilter); // 003DE9C4
    void updateStatus(); // 003DEA2C
    bool setVoiceRate(s32 voice, f32 rate); // 003DEB34
    void stopVoice(s32 voice); // 003DEE3C
    void setUpSharedMemory(bool isWakeUp); // 003DF02C
    void startVoice(s32 voice); // 003DF2D8
    bool setVoiceSyncCount(s32 voice, s32 count); // 003DF32C
    s32 getDroppedFrameNum(); // 003DF384
    bool setVoiceAdpcmCoefs(s32 voice, s16* coefs); // 003DF3BC
    bool clearVoiceQueue(s32 voice); // 003DF4BC
    bool queueVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, s32 slot); // 003DF50C
    bool setVoiceFilterFlags(s32 voice, u16 flags); // 003DF674
    bool updateVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer); // 003DF6CC
    bool setSurroundSpeakerPosition(u16 position); // 003DF844
    void resetVoice(s32 voice); // 003DF89C
    void finalize(bool isSleep); // 003DF8EC
    bool setVoiceBuffer(s32 voice, nn::snd::WaveBuffer* buffer, u16 format); // 003DFAC8
    bool setVoiceLowPass(s32 voice, u16 b0, u16 a1); // 003DF770
    bool setVoiceBiquad(s32 voice, s32 b0, u16 b1, u16 b2, u16 a1, u16 a2); // 003DF7D0
    bool waitForSync(s32 unused, s32 timeoutLow, s32 timeoutHigh); // 003DF9E0

    s32 mInterruptEvent; // 0
    s32 mSemaphoreEvent; // 4
    nn::os::CriticalSection mLock; // 8
    nn::snd::OutputCapture* mOutputCapture; // 14
    nn::snd::DspSavedStatus mSavedStatus; // 18
    u16* mFrameCounters[2]; // 1098
    nn::snd::DspConfig* mConfigs[2]; // 10A0
    nn::snd::DspStatus* mStatuses[2]; // 10A8
    nn::snd::DspVoiceConfig* mVoiceConfigs[2][24]; // 10B0
    nn::snd::DspVoiceStatus* mVoiceStatuses[2][24]; // 1170
    s16* mAdpcmCoefs[2][24]; // 1230
    s32* mMixBuffers[4]; // 12F0
    s32 mFinalSamples[2]; // 1300
    s32 mCompressorTables[2]; // 1308
    nn::snd::DspDebugInfo* mDebugInfos[2]; // 1310
    bool mIsInitialized; // 1318
    u8 mFrameCount; // 1319
    u16 mFrameId; // 131A
    u16 mReadSide; // 131C
    u16 mWriteSide; // 131E
    s32 mCycleLimit; // 1320
    nn::snd::DspDebugInfo mDebugInfo; // 1324
    u8 unk1584[0x28];
    bool mCallsAuxCallbacks; // 15AC
    u8 unk15AD[0x3];
};

// 0xa00 bytes, as far as is known
struct S_003DE544_12F0
{
    u8 unk0[0xa00];
};

// 0xa00 bytes, as far as is known
struct S_003DE544_12F8
{
    u8 unk0[0xa00];
};

// How loud a voice is on each of the four channels (front left, front right, rear left, rear right) of the three buses.
// 0x30 bytes, as far as is known
class nn::snd::MixParam
{
public:
    f32 mMainBus[4]; // 0
    f32 mAuxBusA[4]; // 10
    f32 mAuxBusB[4]; // 20
};

namespace nn { namespace snd { void sleep(); } } // 003DE2E0

extern nn::snd::VoiceManager sVoiceManager;
