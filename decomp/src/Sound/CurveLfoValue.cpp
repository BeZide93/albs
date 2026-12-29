#include "Sound/CurveLfoValue.hpp"

#include "Raw.hpp"
#include "Sound/LfoCurve.hpp"
#include "Sound/LoadItemInfo.hpp"
#include "Types.hpp"

f32 nw::snd::internal::CurveLfo::getValue()
{
    f32 curveValue;
    f32 value = 0.0f;
    if (mDepth == value) return value;
    if (mDelay <= (u32)field<s32>(this, 0x10)) {
        LfoCurve curve = mCurve;
        void* curveFunction = sLfoCurves[curve];
        if (!curveFunction) {
            curveValue = 1.0f;
        } else if (curve == cLfoCurve_Random) {
            if (field<u8>(this, 0x1D) == 0) {
                curveValue = field<f32>(this, 0x18);
            } else {
                curveValue = ((f32 (*)(f32))curveFunction)(field<f32>(this, 0x14));
                field<f32>(this, 0x18) = curveValue;
            }
        } else {
            curveValue = ((f32 (*)(f32))curveFunction)(field<f32>(this, 0x14));
        }
        value = (f32)(u32)mRange * (mDepth * curveValue);
    }
    return value;
}
