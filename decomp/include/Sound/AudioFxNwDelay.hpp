#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DelayParam; } }
namespace nw { namespace snd { class FxDelay; } }
namespace nw { namespace snd { class FxDelayParam; } }
namespace sead { class AudioFxNwDelay; }

// For the delay that the program calculates itself; the DSP's has FxDelayParam.
// 0x10 bytes, as far as is known
class nn::snd::DelayParam
{
public:
    s32 mDelayTime; // 0
    f32 mFeedbackGain; // 4
    f32 mDamping; // 8
    bool mIsSurround; // C
    u8 unkD[0x3];
};

// Kind 2 of AudioFxObjectCtr: nw::snd's delay.
// 0xc bytes, as far as is known
class sead::AudioFxNwDelay
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool setParam(nw::snd::FxDelayParam* param); // 0040C8E0 v08
    virtual u32 getWorkBufferSize(); // 0040C870 v0C
    virtual bool assignWorkBuffer(void* buffer, u32 size); // 0040C83C v10
    virtual void releaseWorkBuffer(); // 0040C85C v14
    virtual nw::snd::FxDelay* getEffect(); // 00691B90 v18
    virtual nw::snd::FxDelayParam* getParam(); // 00691B98 v1C

    nw::snd::FxDelay* mEffect; // 4
    nw::snd::FxDelayParam* mParam; // 8
};
