#pragma once

#include "Layout/Material.hpp"
#include "Types.hpp"

class AnimShareGroup;
namespace nw { namespace lyt { class AnimTransformBasic; } }

// 0x38 bytes, as far as is known
class AnimLayoutTrack
{
public:
    AnimLayoutTrack(); // 00168204

    nw::lyt::AnimResource mResource; // 0
    nw::lyt::AnimTransformBasic* mTransform; // 10
    f32 mFrame; // 14
    f32 mPrevFrame; // 18
    f32 mRate; // 1C
    f32 mEndFrame; // 20
    s32 mLoopCount; // 24
    bool mIsLoop; // 28
    u8 unk29[0x3];
    AnimShareGroup* mShareGroup; // 2C
    u8 unk30[0x4];
    bool mIsChanged; // 34
    bool mIsPlaying; // 35
    u8 unk36[0x2];
};
