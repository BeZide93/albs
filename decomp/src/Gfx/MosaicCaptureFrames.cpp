#include "Gfx/MosaicCaptureFrames.hpp"

#include "Gfx/LightType.hpp"
#include "Gfx/MosaicCapture.hpp"
#include "Types.hpp"

s32 MosaicCapture::getFrameNum()
{
    return mStepNum << 3;
}

// Only point lights and spotlights get weaker with the distance.
bool Light::getAttenuationStart(f32* out)
{
    s32 result;
    LightType type = mType;
    if (type == cLightType_Point || type == cLightType_Spot) {
        *out = mAttenuationStart;
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
