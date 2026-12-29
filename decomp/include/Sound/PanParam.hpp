#pragma once

#include "Types.hpp"

struct S_00409610;
struct S_004098FC;
struct S_00409940;
struct S_00409A64;
namespace nw { namespace snd { class PanParam; } }

// 0xc bytes, as far as is known
struct S_00409A64
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00409940
{
    S_00409610* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_004098FC
{
    S_00409940* unk0; // 0
};

// The angles in radians at which the speakers are thought to stand.
// 0x10 bytes, as far as is known
class nw::snd::PanParam
{
public:
    f32 mStereoSpeakerAngle; // 0
    f32 mFrontSpeakerAngle; // 4
    f32 mRearSpeakerAngle; // 8
    f32 mSurroundPanOffset; // C
};

// 0x4 bytes, as far as is known
struct S_00409610
{
    f32 unk0; // 0
};

namespace nw { namespace snd { f32 interpolate(f32 x, f32 x1, f32 x2, f32 y1, f32 y2); } } // 0040C650
