#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class ReverbFilterSize; } }
namespace nn { namespace snd { class ReverbParam; } }
namespace nn { namespace snd { class SoftwareReverb; } }
namespace sead { class AudioFxSoftwareReverb; }

// For the reverb that the program calculates itself; the DSP's has FxReverbParam.
// 0x24 bytes, as far as is known
class nn::snd::ReverbParam
{
public:
    s32 mEarlyReflectionTime; // 0
    s32 mFusedTime; // 4
    s32 mPreDelayTime; // 8
    f32 mColoration; // C
    f32 mDamping; // 10
    nn::snd::ReverbFilterSize* mFilterSize; // 14
    f32 mEarlyGain; // 18
    f32 mFusedGain; // 1C
    bool mUsesHighPassDamping; // 20
    u8 unk21[0x3];
};

// 0xc bytes, as far as is known
class sead::AudioFxSoftwareReverb
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool setParam(nn::snd::ReverbParam* param); // 003E081C v08
    virtual s32 getWorkBufferSize(); // 003E0728 v0C
    virtual bool assignWorkBuffer(s32 buffer, s32 size); // 003E06F4 v10
    virtual void releaseWorkBuffer(); // 003E0714 v14
    virtual nn::snd::SoftwareReverb* getEffect(); // 00691B80 v18
    virtual nn::snd::ReverbParam* getParam(); // 00691B88 v1C

    nn::snd::SoftwareReverb* mEffect; // 4
    nn::snd::ReverbParam* mParam; // 8
};
