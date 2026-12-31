#pragma once

#include "Library/OsConfigDsp.hpp"
#include "Library/SndOutputMode.hpp"
#include "Library/Sound/AuxEffects.hpp"
#include "Types.hpp"

struct S_003DCD1C_18;
namespace nn { namespace snd { class MasterSettings; } }
namespace nn { namespace snd { class OutputCapture; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace nn { namespace snd { class SoftwareReverb; } }

// Records what comes out of the speakers into a ring buffer.
// 0x14 bytes, as far as is known
class nn::snd::OutputCapture
{
public:
    void append(s32 samples, s32 sampleNum); // 003DCDC4

    s32 mBuffer; // 0
    s32 mCapacity; // 4
    u8 unk8[0x4];
    s32 mPosition; // C
    bool mIsCapturing; // 10
    u8 unk11[0x3];
};

// 0xc bytes, as far as is known
struct S_003DCD1C_18
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// What holds for the whole sound output: volume, output mode, the effects' callbacks.
// 0x50 bytes, as far as is known
class nn::snd::MasterSettings
{
public:
    ~MasterSettings(); // 003DCDC0
    void setSurroundDepth(f32 depth); // 003DCB98
    void setSpeakerPosition(u8 position); // 003DCC08
    void initialize(); // 003DC8F0
    void getAuxCallback(s32 bus, s32* outCallback, s32* outArg); // 003DCB24
    void setMasterVolume(f32 volume); // 003DCB58
    void setAuxReturnVolume(s32 bus, f32 volume); // 003DCBB0
    void registerAuxCallback(s32 bus, s32 callback, s32 arg); // 003DCBD4
    void setOutputBufferNum(u16 num); // 003DCBEC
    void setHeadphoneConnected(bool isConnected); // 003DCBF8
    void finalize(); // 003DCC44
    bool setAuxDelay(s32 bus, nn::snd::SoftwareDelay* delay); // 003DCC78
    bool setAuxReverb(s32 bus, nn::snd::SoftwareReverb* reverb); // 003DCD1C
    void clearAuxEffects(s32 bus); // 003DC9D0
    void clearAuxCallback(s32 bus); // 003DCB78
    s32 getOutputMode(); // 003DCBA8
    void callAuxCallback(s32 bus, s32* samples); // 003DCB3C
    void processAuxEffect(s32 bus, s32* samples); // 003DCAB0
    s32 getRequiredDspCycles(); // 003DCA30
    void updateDroppedFrameCount(); // 003DCC18

    bool mIsInitialized; // 0
    u8 unk1[0x1];
    u8 mClippingMode; // 2
    SndOutputMode mOutputMode; // 3
    f32 mMasterVolume; // 4
    f32 mMasterVolumeScale; // 8
    f32 mAuxReturnVolumes[2]; // C
    s32 mAuxCallbacks[2]; // 14
    s32 mAuxCallbackArgs[2]; // 1C
    bool mIsAuxFrontBypass[2]; // 24
    bool mIsHeadphoneConnected; // 26
    u8 mSpeakerPosition; // 27
    f32 mSurroundDepth; // 28
    f32 mRearRatio; // 2C
    s32 mDroppedFrameCount; // 30
    nn::snd::AuxEffects mAuxEffects[2]; // 34
    nn::os::CriticalSection mLock; // 44
};
