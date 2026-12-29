#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class FxDelay; } }
namespace nn { namespace snd { class FxDelayParam; } }
namespace sead { class AudioFxDspDelay; }

// The DSP's own delay effect.
// 0x14 bytes, as far as is known
class nn::snd::FxDelay
{
public:
    FxDelay(); // 003DBB54
    bool attach(s8 bus); // 003DB804
    bool setEnabled(bool isEnabled); // 003DB894
    void detach(); // 003DB920
    bool setParam(nn::snd::FxDelayParam* param); // 003DB9EC
    bool assignWorkBuffer(s32 buffer, s32 size); // 003DB6FC
    bool isInUse(); // 003DB770

    s32 mBuffer; // 0
    s32 mPhysicalAddress; // 4
    s32 mBufferSize; // 8
    bool mIsBufferAssigned; // C
    s8 mBus; // D
    bool mIsEnabled; // E
    u8 mDisableFrame; // F
    nn::snd::FxDelayParam* mParam; // 10
};

// 0xc bytes, as far as is known
class sead::AudioFxDspDelay
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool setParam(nn::snd::FxDelayParam* param); // 00688DA8 v08
    virtual s32 getWorkBufferSize(); // 003DB7B8 v0C
    virtual bool assignWorkBuffer(s32 buffer, s32 size); // 003DB6F4 v10
    virtual void releaseWorkBuffer(); // 00688DA4 v14
    virtual nn::snd::FxDelay* getEffect(); // 00691BB0 v18
    virtual nn::snd::FxDelayParam* getParam(); // 00691BB8 v1C

    nn::snd::FxDelay* mEffect; // 4
    nn::snd::FxDelayParam* mParam; // 8
};
