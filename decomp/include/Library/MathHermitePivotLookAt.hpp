#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

namespace sead { class Matrix44f; }

f32 hermite(f32 from, f32 fromSlope, f32 to, f32 toSlope, f32 rate); // 003E19E8
f32 hermiteOverFrames(f32 from, f32 fromSlope, f32 to, f32 toSlope, f32 frame, f32 frameNum); // 003E1A24
namespace nn { namespace math { void MTX44Pivot(sead::Matrix44f* matrix, s32 posture); } } // 003E1A70
namespace nn { namespace math { void MTX34LookAt(sead::Matrix34f* out, sead::Vector3f* position, sead::Vector3f* up, sead::Vector3f* target); } } // 003E1B2C
