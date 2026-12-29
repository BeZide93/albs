#pragma once

#include "Sound/LfoCurve.hpp"
#include "Types.hpp"

namespace nw { namespace snd { namespace internal { class CurveLfo; } } }
namespace nw { namespace snd { namespace internal { class LoadItemInfo; } } }

// 0x8 bytes, as far as is known
class nw::snd::internal::LoadItemInfo
{
public:
    LoadItemInfo(); // 0040FA70

    u32 mItemId; // 0
    void* mAddress; // 4
};

// A slow swinging that changes a channel's pitch, volume or pan.
// 0x20 bytes, as far as is known
class nw::snd::internal::CurveLfo
{
public:
    CurveLfo(); // 0040FAB0
    void reset(); // 0041D66C
    void update(s32 msec); // 0041D698
    f32 getValue(); // 0056F090
    void initializeParam(); // 0040FA80
    nw::snd::internal::CurveLfo* construct(); // 0041D754

    f32 mDepth; // 0
    f32 mSpeed; // 4
    u32 mDelay; // 8
    u8 mRange; // C
    LfoCurve mCurve; // D
    u8 mPhase; // E
    u8 unkF[0x11];
};
