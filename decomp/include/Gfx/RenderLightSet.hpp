#pragma once

#include "Gfx/LightColors.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Types.hpp"

class H3dLutSampler;

// A set of eight lights as the graphics library needs it.
// 0x278 bytes, as far as is known
class RenderLightSet
{
public:
    RenderLightSet() : mFlags(0), mAmbientColor(0xFF000000), mAngleSamplers(), mDistanceSamplers() {}
    u8 mFlags; // 0
    u8 unk1[0x3];
    nn::gr::FragmentLight mLight; // 4
    LightColors mColors[8]; // 1B4
    u32 mAmbientColor; // 234
    H3dLutSampler* mAngleSamplers[8]; // 238
    H3dLutSampler* mDistanceSamplers[8]; // 258
};
