#pragma once

#include "Types.hpp"

namespace nn { namespace snd { class FxReverb; } }
namespace nn { namespace snd { class FxReverbParam; } }
namespace sead { class AudioFxDspReverb; }

// The DSP's own reverb effect.
// 0x14 bytes, as far as is known
class nn::snd::FxReverb
{
public:
    FxReverb(); // 003DC2BC
    bool attach(s8 bus); // 003DBD8C
    bool setEnabled(bool isEnabled); // 003DBDE4
    void detach(); // 003DBE70
    bool setParam(nn::snd::FxReverbParam* param); // 003DBF3C
    bool assignWorkBuffer(s32 buffer, s32 size); // 003DBC50
    bool isInUse(); // 003DBCC4

    s32 mBuffer; // 0
    s32 mPhysicalAddress; // 4
    s32 mBufferSize; // 8
    bool mIsBufferAssigned; // C
    s8 mBus; // D
    bool mIsEnabled; // E
    u8 mDisableFrame; // F
    nn::snd::FxReverbParam* mParam; // 10
};

// 0xc bytes, as far as is known
class sead::AudioFxDspReverb
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool setParam(nn::snd::FxReverbParam* param); // 00688DC4 v08
    virtual s32 getWorkBufferSize(); // 003DBD0C v0C
    virtual bool assignWorkBuffer(s32 buffer, s32 size); // 003DBC48 v10
    virtual void releaseWorkBuffer(); // 00688DC0 v14
    virtual nn::snd::FxReverb* getEffect(); // 00691BC0 v18
    virtual nn::snd::FxReverbParam* getParam(); // 00691BC8 v1C

    nn::snd::FxReverb* mEffect; // 4
    nn::snd::FxReverbParam* mParam; // 8
};
