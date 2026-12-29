#pragma once

#include "Library/Sound/ReverbFilterSize.hpp"
#include "Sound/AudioFxSoftwareReverb.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AuxBusData; } }
namespace nn { namespace snd { class SoftwareReverb; } }

// An echoing room that the CPU works out: early reflections, two comb filters side by side, an all-pass filter and a damping filter.
// 0x108 bytes
class nn::snd::SoftwareReverb
{
public:
    virtual void vf00();
    SoftwareReverb(); // 003E099C
    void finalize(); // 003E07DC
    void process(nn::snd::AuxBusData* samples); // 003E02D0
    bool setParam(nn::snd::ReverbParam* param); // 003E0828
    void reset(); // 003E01C4
    void updateCoefs(); // 003E0500
    bool assignWorkBuffer(s32 buffer, s32 size); // 003E06FC
    void releaseWorkBuffer(); // 003E071C
    s32 getWorkBufferSize(); // 003E0730

    nn::snd::ReverbParam mParam; // 4
    s32 mWorkBuffer; // 28
    s32 mWorkBufferSize; // 2C
    nn::snd::ReverbFilterSize mFilterSize; // 30
    s32* mEarlyLines[4]; // 3C
    s32* mPreDelayLines[4]; // 4C
    s32* mCombLines[4][2]; // 5C
    s32* mAllPassLines[4]; // 7C
    s32 unk8C; // 8C
    s32 unk90; // 90
    s32 unk94; // 94
    s32 unk98; // 98
    s32 mEarlyLength; // 9C
    s32 mEarlyPosition; // A0
    s32 mPreDelayLength; // A4
    s32 mPreDelayPosition; // A8
    s32 mCombLengths[2]; // AC
    s32 mCombPositions[2]; // B4
    s32 mCombGains[2]; // BC
    s32 mAllPassLength; // C4
    s32 mAllPassPosition; // C8
    s32 mAllPassGain; // CC
    s32 mFilterStates[4]; // D0
    s32 mEarlyGain; // E0
    s32 mFusedGain; // E4
    s32 mInputCoef; // E8
    s32 mDampingCoef; // EC
    s32 mMaxEarlyReflectionTime; // F0
    s32 mMaxPreDelayTime; // F4
    nn::snd::ReverbFilterSize mMaxFilterSize; // F8
    bool mIsInitialized; // 104
    u8 unk105[0x3];
};
