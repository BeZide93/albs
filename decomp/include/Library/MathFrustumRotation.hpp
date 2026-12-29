#pragma once

#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_003E2298;
namespace nn { namespace math { class SinCosSample; } }
namespace sead { class Matrix44f; }

// 0x30 bytes, as far as is known
struct S_003E2298
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
};

namespace nn { namespace math { void MTX44Frustum(sead::Matrix44f* out, f32 left, f32 right, f32 bottom, f32 top, f32 near, f32 far); } } // 003E1E9C
namespace nn { namespace math { void RotationXYZToMatrix(sead::Matrix34f* out, bool clearsTranslation, f32 angleX, f32 angleY, f32 angleZ); } } // 003E1F40
namespace nn { namespace math { sead::Matrix34f* MTX34Identity(); } } // 003E2134
namespace nn { namespace math { f32 SinIdx(s32 angle); } } // 003E21B4
namespace nn { namespace math { s32 CountPopulation(s32 bits); } } // 003E21EC
namespace nn { namespace math { f32 CosFIdx(f32 angle); } } // 003E2230
namespace nn { namespace math { void VEC3Cross(sead::Vector3f* out, sead::Vector3f* a, sead::Vector3f* b); } } // 003E2298

extern nn::math::SinCosSample sMathSinCosTable[256];
