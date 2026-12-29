#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace nw { namespace snd { class Sound3DParam; } }

// 0x2c bytes, as far as is known
class nw::snd::Sound3DParam
{
public:
    Sound3DParam(); // 004088D0

    sead::Vector3f mPosition; // 0
    sead::Vector3f mVelocity; // C
    s32 mControlFlags; // 18
    u32 mActorUserParam; // 1C
    u32 mSoundUserParam; // 20
    f32 mDecayRatio; // 24
    u8 mDecayCurve; // 28
    u8 mDopplerFactor; // 29
    u8 unk2A[0x2];
};
