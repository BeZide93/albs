#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class DelayParam; } }
namespace nn { namespace snd { class SoftwareDelay; } }
namespace sead { class AudioFxSoftwareDelay; }

// 0xc bytes, as far as is known
class sead::AudioFxSoftwareDelay
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool setParam(nn::snd::DelayParam* param); // 003DFF6C v08
    virtual s32 getWorkBufferSize(); // 003DFEFC v0C
    virtual bool assignWorkBuffer(s32 buffer, s32 size); // 003DFEC8 v10
    virtual void releaseWorkBuffer(); // 003DFEE8 v14
    virtual nn::snd::SoftwareDelay* getEffect(); // 00691B70 v18
    virtual nn::snd::DelayParam* getParam(); // 00691B78 v1C

    nn::snd::SoftwareDelay* mEffect; // 4
    nn::snd::DelayParam* mParam; // 8
};
