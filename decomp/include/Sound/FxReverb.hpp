#pragma once

#include "Library/Sound/FxReverbParam.hpp"
#include "Library/Sound/ReverbFilterSize.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

namespace nn { namespace snd { class AuxBusData; } }
namespace nw { namespace snd { class FxReverb; } }

// The sound library's own echoing room, worked out by the CPU: early reflections, two comb filters side by side, an all-pass filter and a damping filter.
// 0x110 bytes
class nw::snd::FxReverb
{
public:
    FxReverb(); // 0040D2DC
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool initialize(); // 0040CABC v08
    virtual void finalize(); // 0040D0F0 v0C
    virtual void updateBuffer(s32 channelNum, nn::snd::AuxBusData* data, s32 sampleNum, f32 unused1, f32 unused2); // 0040CBD4 v10
    void updateCoefs(); // 0040CE44
    bool assignWorkBuffer(void* buffer, u32 size); // 0040D01C
    void releaseWorkBuffer(); // 0040D03C
    u32 getWorkBufferSize(); // 0040D050
    bool setParam(nw::snd::FxReverbParam* param, s32 unused1, s32 unused2); // 0040D150

    nw::ut::internal::LinkListNode mLink; // 4
    nw::snd::FxReverbParam mParam; // C
    void* mWorkBuffer; // 30
    u32 mWorkBufferSize; // 34
    nn::snd::ReverbFilterSize mFilterSize; // 38
    s32* mEarlyLines[4]; // 44
    s32* mPreDelayLines[4]; // 54
    s32* mCombLines[4][2]; // 64
    s32* mAllPassLines[4]; // 84
    s32 unk94; // 94
    s32 unk98; // 98
    s32 unk9C; // 9C
    s32 unkA0; // A0
    s32 mEarlyLength; // A4
    s32 mEarlyPosition; // A8
    s32 mPreDelayLength; // AC
    s32 mPreDelayPosition; // B0
    s32 mCombLengths[2]; // B4
    s32 mCombPositions[2]; // BC
    s32 mCombGains[2]; // C4
    s32 mAllPassLength; // CC
    s32 mAllPassPosition; // D0
    s32 mAllPassGain; // D4
    s32 mFilterStates[4]; // D8
    s32 mEarlyGain; // E8
    s32 mFusedGain; // EC
    s32 mInputCoef; // F0
    s32 mDampingCoef; // F4
    u32 mMaxEarlyReflectionTime; // F8
    u32 mMaxPreDelayTime; // FC
    nn::snd::ReverbFilterSize mMaxFilterSize; // 100
    bool mIsMaxSurround; // 10C
    u8 mChannelNum; // 10D
    bool mIsInitialized; // 10E
    u8 unk10F[0x1];
};
