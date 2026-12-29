#pragma once

#include "Types.hpp"

namespace nw { namespace snd { class FxReverb; } }
namespace nw { namespace snd { class FxReverbParam; } }
namespace sead { class AudioFxNwReverb; }

// Kind 1 of AudioFxObjectCtr: nw::snd's reverb.
// 0xc bytes, as far as is known
class sead::AudioFxNwReverb
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual bool setParam(nw::snd::FxReverbParam* param, s32 unused1, s32 unused2); // 0040D144 v08
    virtual u32 getWorkBufferSize(); // 0040D048 v0C
    virtual bool assignWorkBuffer(void* buffer, u32 size); // 0040D014 v10
    virtual void releaseWorkBuffer(); // 0040D034 v14
    virtual nw::snd::FxReverb* getEffect(); // 00691BA0 v18
    virtual nw::snd::FxReverbParam* getParam(); // 00691BA8 v1C

    nw::snd::FxReverb* mEffect; // 4
    nw::snd::FxReverbParam* mParam; // 8
};
