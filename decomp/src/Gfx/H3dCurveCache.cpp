#include "Gfx/H3dCurveCache.hpp"

#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/H3dCurveEvaluate.hpp"
#include "Gfx/H3dCurveInterpolation.hpp"
#include "Gfx/H3dCurveRepeat.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool AnimKeyCache::setStepLinear32(H3dCurveStepLinear32* curve, H3dKeyStepLinear32* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = (f32)(u32)(key->mFrameAndValue & 0xFFF) * frameScale + frameOffset + startFrame;
    f32 pairEnd = (f32)(u32)(field<s32>(key, 0x4) & 0xFFF) * frameScale + frameOffset + startFrame;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x4;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        f32 cube = 0.0f;
        if (interpolation == cH3dCurveInterpolation_Step) {
            mCoefficients[0] = curve->mValueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * curve->mValueScale;
            mCoefficients[1] = cube;
            mCoefficients[2] = cube;
            mCoefficients[3] = cube;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
        } else {
            if (interpolation == cH3dCurveInterpolation_Linear) {
                f32 valueOffset = curve->mValueOffset;
                f32 valueScale = curve->mValueScale;
                f32 value = valueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * valueScale;
                f32 nextRawValue = (f32)(u32)((u32)field<s32>(key, 0x4) >> 0xC);
                mCoefficients[0] = value;
                mStartFrame = pairStart;
                mEndFrame = pairEnd;
                mCoefficients[1] = (valueOffset + nextRawValue * valueScale - value) / (pairEnd - pairStart);
                mCoefficients[2] = cube;
            } else {
                if (interpolation != cH3dCurveInterpolation_Hermite) goto L6B;
                f32 valueOffset2 = curve->mValueOffset;
                f32 valueScale2 = curve->mValueScale;
                f32 value2 = valueOffset2 + (f32)(u32)(key->mFrameAndValue >> 0xC) * valueScale2;
                f32 nextRawValue2 = (f32)(u32)((u32)field<s32>(key, 0x4) >> 0xC);
                mStartFrame = pairStart;
                mEndFrame = pairEnd;
                mCoefficients[0] = value2;
                mCoefficients[1] = cube;
                f32 valueDiff = value2 - (valueOffset2 + nextRawValue2 * valueScale2);
                f32 invLength = 1.0f / (pairEnd - pairStart);
                f32 square = ((pairEnd - pairStart) * -2.0f * cube - valueDiff * 3.0f - (pairEnd - pairStart) * cube) * (invLength * invLength);
                cube = (valueDiff * 2.0f + (pairEnd - pairStart) * cube + (pairEnd - pairStart) * cube) * (invLength * invLength * invLength);
                mCoefficients[2] = square;
            }
            mCoefficients[3] = cube;
        }
    L6B:;
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setStepLinear64(H3dCurveStepLinear64* curve, H3dKeyStepLinear64* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = key->mFrame + startFrame + frameOffset;
    f32 pairEnd = field<f32>(key, 0x8) + startFrame + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x8;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        f32 cube = 0.0f;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 value = key->mValue;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
            mCoefficients[1] = cube;
            mCoefficients[2] = cube;
        } else {
            if (interpolation == cH3dCurveInterpolation_Linear) {
                f32 value2 = key->mValue;
                f32 nextValue = field<f32>(key, 0xC);
                mStartFrame = pairStart;
                mEndFrame = pairEnd;
                mCoefficients[0] = value2;
                mCoefficients[1] = (nextValue - value2) / (pairEnd - pairStart);
                mCoefficients[2] = cube;
                mCoefficients[3] = cube;
                goto L45;
            }
            if (interpolation != cH3dCurveInterpolation_Hermite) goto L45;
            f32 value3 = key->mValue;
            f32 nextValue2 = field<f32>(key, 0xC);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value3;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[1] = cube;
            f32 square = ((pairEnd - pairStart) * -2.0f * cube - (value3 - nextValue2) * 3.0f - (pairEnd - pairStart) * cube) * (invLength * invLength);
            cube = ((value3 - nextValue2) * 2.0f + (pairEnd - pairStart) * cube + (pairEnd - pairStart) * cube) * (invLength * invLength * invLength);
            mCoefficients[2] = square;
        }
        mCoefficients[3] = cube;
    L45:;
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setUnifiedHermite32(H3dCurveUnifiedHermite32* curve, H3dKeyUnifiedHermite32* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = (f32)(u32)key->mFrame * frameScale + frameOffset + startFrame;
    f32 pairEnd = (f32)(u32)field<u8>(key, 0x4) * frameScale + frameOffset + startFrame;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x4;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 valueScale = curve->mValueScale;
            f32 valueOffset = curve->mValueOffset;
            s32 rawValue = key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8);
            mStartFrame = pairStart;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mEndFrame = pairEnd;
            mCoefficients[0] = valueOffset + (f32)(u32)rawValue * valueScale;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueScale2 = curve->mValueScale;
            f32 valueOffset2 = curve->mValueOffset;
            s32 rawValue2 = key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8);
            u8 nextValueHighSlopeLow = field<u8>(key, 0x6);
            u8 nextValueLow = field<u8>(key, 0x5);
            mStartFrame = pairStart;
            f32 value = valueOffset2 + (f32)(u32)rawValue2 * valueScale2;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
            mCoefficients[1] = (valueOffset2 + (f32)(u32)(nextValueLow + ((nextValueHighSlopeLow & 0xF) << 8)) * valueScale2 - value) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            u8 valueHighSlopeLow = key->mValueHighSlopeLow;
            f32 valueScale3 = curve->mValueScale;
            f32 valueOffset3 = curve->mValueOffset;
            u8 nextValueHighSlopeLow2 = field<u8>(key, 0x6);
            f32 value2 = valueOffset3 + (f32)(u32)(key->mValueLow + ((valueHighSlopeLow & 0xF) << 8)) * valueScale3;
            s32 nextRawValue = field<u8>(key, 0x5) + ((nextValueHighSlopeLow2 & 0xF) << 8);
            s8 slopeHigh = key->mSlopeHigh;
            s8 nextSlopeHigh = field<s8>(key, 0x7);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue * valueScale3);
            f32 invLength = 1.0f / (pairEnd - pairStart);
            f32 slope = (f32)(s32)((slopeHigh << 4) + (valueHighSlopeLow >> 4)) * 0.03125f;
            f32 nextSlope = (f32)(s32)((nextSlopeHigh << 4) + (nextValueHighSlopeLow2 >> 4)) * 0.03125f;
            mCoefficients[1] = slope;
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setUnifiedHermite48(H3dCurveUnifiedHermite48* curve, H3dKeyUnifiedHermite48* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = (f32)(u32)key->mFrame * 0.03125f * frameScale + frameOffset + startFrame;
    f32 pairEnd = (f32)(u32)field<u16>(key, 0x6) * 0.03125f * frameScale + frameOffset + startFrame;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x6;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            mCoefficients[0] = curve->mValueOffset + (f32)(u32)key->mValue * curve->mValueScale;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset = curve->mValueOffset;
            f32 valueScale = curve->mValueScale;
            u16 rawValue = key->mValue;
            u16 nextRawValue = field<u16>(key, 0x8);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            f32 value = valueOffset + (f32)(u32)rawValue * valueScale;
            mCoefficients[0] = value;
            mCoefficients[1] = (valueOffset + (f32)(u32)nextRawValue * valueScale - value) / (pairEnd - pairStart);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset2 = curve->mValueOffset;
            f32 valueScale2 = curve->mValueScale;
            f32 value2 = valueOffset2 + (f32)(u32)key->mValue * valueScale2;
            s16 slope = key->mSlope;
            s16 nextRawSlope = field<s16>(key, 0xA);
            f32 nextRawValue2 = (f32)(u32)field<u16>(key, 0x8);
            mCoefficients[0] = value2;
            f32 slope2 = (f32)slope * 0.00390625f;
            f32 nextSlope = (f32)nextRawSlope * 0.00390625f;
            f32 valueDiff = value2 - (valueOffset2 + nextRawValue2 * valueScale2);
            mCoefficients[1] = slope2;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope2 - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope2 + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setUnifiedHermite96(H3dCurveUnifiedHermite96* curve, H3dKeyUnifiedHermite96* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = key->mFrame + startFrame + frameOffset;
    f32 pairEnd = field<f32>(key, 0xC) + startFrame + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0xC;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 value = key->mValue;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 value2 = key->mValue;
            f32 nextValue = field<f32>(key, 0x10);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            mCoefficients[1] = (nextValue - value2) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 value3 = key->mValue;
            f32 slope = key->mSlope;
            f32 nextValue2 = field<f32>(key, 0x10);
            f32 nextSlope = field<f32>(key, 0x14);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value3;
            mCoefficients[1] = slope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - (value3 - nextValue2) * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = ((value3 - nextValue2) * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setHermite48(H3dCurveHermite48* curve, H3dKeyHermite48* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = (f32)(u32)key->mFrame * frameScale + frameOffset + startFrame;
    f32 pairEnd = (f32)(u32)field<u8>(key, 0x6) * frameScale + frameOffset + startFrame;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x6;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            u8 valueLow = key->mValueLow;
            u8 valueHigh = key->mValueHigh;
            f32 valueScale = curve->mValueScale;
            f32 valueOffset = curve->mValueOffset;
            mStartFrame = pairStart;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mEndFrame = pairEnd;
            mCoefficients[0] = valueOffset + (f32)(u32)(valueLow + (valueHigh << 8)) * valueScale;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueScale2 = curve->mValueScale;
            f32 valueOffset2 = curve->mValueOffset;
            s32 rawValue = key->mValueLow + (key->mValueHigh << 8);
            u8 nextValueHigh = field<u8>(key, 0x8);
            u8 nextValueLow = field<u8>(key, 0x7);
            mStartFrame = pairStart;
            f32 value = valueOffset2 + (f32)(u32)rawValue * valueScale2;
            mCoefficients[1] = (valueOffset2 + (f32)(u32)(nextValueLow + (nextValueHigh << 8)) * valueScale2 - value) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueScale3 = curve->mValueScale;
            f32 valueOffset3 = curve->mValueOffset;
            u8 nextInSlopeLow = field<u8>(key, 0x9);
            s32 nextInSlopeHigh = (s8)(field<u8>(key, 0xA) << 4);
            f32 value2 = valueOffset3 + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * valueScale3;
            s32 nextRawValue = field<u8>(key, 0x7) + (field<u8>(key, 0x8) << 8);
            s8 outSlopeHigh = key->mOutSlopeHigh;
            u8 inSlopeHighOutSlopeLow = key->mInSlopeHighOutSlopeLow;
            mStartFrame = pairStart;
            f32 nextSlope = (f32)(nextInSlopeLow + (nextInSlopeHigh << 4)) * 0.03125f;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue * valueScale3);
            f32 slope = (f32)(s32)((outSlopeHigh << 4) + (inSlopeHighOutSlopeLow >> 4)) * 0.03125f;
            mCoefficients[1] = slope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setHermite64(H3dCurveHermite64* curve, H3dKeyHermite64* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = (f32)(u32)(key->mFrameAndValue & 0xFFF) * frameScale + frameOffset + startFrame;
    f32 pairEnd = (f32)(u32)(field<s32>(key, 0x8) & 0xFFF) * frameScale + frameOffset + startFrame;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x8;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            u32 frameAndValue = key->mFrameAndValue;
            f32 valueScale = curve->mValueScale;
            f32 valueOffset = curve->mValueOffset;
            mStartFrame = pairStart;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mEndFrame = pairEnd;
            mCoefficients[0] = valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset2 = curve->mValueOffset;
            f32 valueScale2 = curve->mValueScale;
            s32 nextFrameAndValue = field<s32>(key, 0x8);
            s32 rawValue = key->mFrameAndValue >> 0xC;
            mStartFrame = pairStart;
            f32 value = valueOffset2 + (f32)(u32)rawValue * valueScale2;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
            mCoefficients[1] = (valueOffset2 + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale2 - value) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset3 = curve->mValueOffset;
            f32 valueScale3 = curve->mValueScale;
            f32 value2 = valueOffset3 + (f32)(u32)(key->mFrameAndValue >> 0xC) * valueScale3;
            s32 nextRawValue = (u32)field<s32>(key, 0x8) >> 0xC;
            s16 outSlope = key->mOutSlope;
            s16 nextRawSlope = field<s16>(key, 0xC);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue * valueScale3);
            f32 invLength = 1.0f / (pairEnd - pairStart);
            f32 slope = (f32)outSlope * 0.00390625f;
            f32 nextSlope = (f32)nextRawSlope * 0.00390625f;
            mCoefficients[1] = slope;
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

// False if the frame is not between this key and the next one.
bool AnimKeyCache::setHermite128(H3dCurveHermite128* curve, H3dKeyHermite128* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = key->mFrame + startFrame + frameOffset;
    f32 pairEnd = field<f32>(key, 0x10) + startFrame + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + 0x10;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 value = key->mValue;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 value2 = key->mValue;
            f32 nextValue = field<f32>(key, 0x14);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            mCoefficients[1] = (nextValue - value2) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 value3 = key->mValue;
            f32 outSlope = key->mOutSlope;
            f32 nextValue2 = field<f32>(key, 0x14);
            f32 nextSlope = field<f32>(key, 0x18);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value3;
            mCoefficients[1] = outSlope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * outSlope - (value3 - nextValue2) * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = ((value3 - nextValue2) * 2.0f + (pairEnd - pairStart) * outSlope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

void H3dCurveStepLinear32::fillCache(AnimKeyCache* cache, f32 frame)
{
    s32 previousFrame;
    s32 nextFrame;
    s32 previousFrame2;
    s32 nextFrame2;
    f32 localFrame = frame;
    f32 frameScale = mFrameScale;
    H3dKeyStepLinear32* keys = mKeys;
    f32 loopOffset = 0.0f;
    s32 isMirrored = 0;
    H3dKeyStepLinear32* lastKey = &keys[mKeyNum - 1];
    s32 rawFrame = toUInt(localFrame / frameScale);
    if (!(localFrame < loopOffset) && (lastKey->mFrameAndValue & 0xFFF) > (u32)rawFrame) {
        cache->mLoop = 0;
    } else {
        H3dCurveRepeat repeat = localFrame < 0.0f ? mPreRepeat : mPostRepeat;
        if (repeat == cH3dCurveRepeat_Clamp) {
            if (localFrame < 0.0f) {
                f32 valueScale2 = mValueScale;
                f32 valueOffset2 = mValueOffset;
                s32 rawValue = keys->mFrameAndValue >> 0xC;
                cache->mKey = keys;
                cache->mLoop = -1;
                f32 startFrame = mStartFrame;
                cache->mStartFrame = -3.40282347e38f;
                cache->mEndFrame = startFrame;
                cache->mCoefficients[0] = valueOffset2 + (f32)(u32)rawValue * valueScale2;
                cache->mCoefficients[1] = 0.0f;
                cache->mCoefficients[2] = 0.0f;
                cache->mCoefficients[3] = 0.0f;
                return;
            }
            u32 frameAndValue = lastKey->mFrameAndValue;
            f32 valueScale = mValueScale;
            f32 lastFrame = (f32)(u32)(frameAndValue & 0xFFF) * frameScale + mStartFrame;
            f32 valueOffset = mValueOffset;
            cache->mLoop = 1;
            cache->mKey = NULL;
            f32 endFrame = mEndFrame;
            cache->mCoefficients[0] = valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            if (!(endFrame >= lastFrame)) lastFrame = endFrame;
            cache->mStartFrame = lastFrame;
            cache->mEndFrame = 3.40282347e38f;
            return;
        }
        s32 loop = toInt(floorF(mInvDuration * localFrame));
        cache->mLoop = loop;
        if (repeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) {
            loopOffset = (mEndFrame - mStartFrame) * (f32)loop;
            localFrame -= loopOffset;
        } else {
            isMirrored = 1;
            loopOffset = (mEndFrame - mStartFrame) * (f32)(loop + 1);
            localFrame = loopOffset - localFrame;
        }
        rawFrame = toUInt(localFrame / mFrameScale);
    }
    void* key = cache->mKey;
    if (!key) key = &mKeys[toUInt(mInvDuration * ((f32)(mKeyNum - 1) * localFrame))];
    s32 keyFrame = field<s32>(key, 0x0) & 0xFFF;
    if (isMirrored == 0) {
        if ((u32)keyFrame <= (u32)rawFrame) {
            do {
                nextFrame2 = field<s32>(key, 0x4);
                key = (u8*)key + 0x4;
            } while ((u32)(nextFrame2 & 0xFFF) <= (u32)rawFrame);
            key = (u8*)key + -0x4;
        } else {
            do {
                previousFrame2 = field<s32>(key, -0x4);
                key = (u8*)key + -0x4;
            } while ((u32)(previousFrame2 & 0xFFF) > (u32)rawFrame);
        }
        f32 frameScale2 = mFrameScale;
        s32 nextKey = (s32)((u8*)key + 0x4);
        f32 nextKeyFrame = (f32)(u32)(field<s32>(key, 0x4) & 0xFFF) * frameScale2;
        f32 keyFrame2 = (f32)(u32)(field<s32>(key, 0x0) & 0xFFF) * frameScale2 + loopOffset;
        f32 startFrame2 = mStartFrame;
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        f32 pairEnd = nextKeyFrame + loopOffset + startFrame2;
        if (interpolation == cH3dCurveInterpolation_Step) {
            s32 frameAndValue2 = field<s32>(key, 0x0);
            f32 valueScale3 = mValueScale;
            f32 valueOffset3 = mValueOffset;
            cache->mStartFrame = keyFrame2 + startFrame2;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = valueOffset3 + (f32)(u32)((u32)frameAndValue2 >> 0xC) * valueScale3;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset4 = mValueOffset;
            f32 valueScale4 = mValueScale;
            s32 rawValue2 = (u32)field<s32>(key, 0x0) >> 0xC;
            s32 nextFrameAndValue = field<s32>(nextKey, 0x0);
            cache->mStartFrame = keyFrame2 + startFrame2;
            cache->mEndFrame = pairEnd;
            f32 value = valueOffset4 + (f32)(u32)rawValue2 * valueScale4;
            cache->mCoefficients[0] = value;
            cache->mCoefficients[1] = (valueOffset4 + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale4 - value) / (pairEnd - (keyFrame2 + startFrame2));
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset5 = mValueOffset;
            f32 valueScale5 = mValueScale;
            s32 rawValue3 = (u32)field<s32>(key, 0x0) >> 0xC;
            s32 nextFrameAndValue2 = field<s32>(nextKey, 0x0);
            cache->mStartFrame = keyFrame2 + startFrame2;
            cache->mEndFrame = pairEnd;
            f32 length = pairEnd - (keyFrame2 + startFrame2);
            f32 invLength = 1.0f / length;
            f32 value2 = valueOffset5 + (f32)(u32)rawValue3 * valueScale5;
            cache->mCoefficients[0] = value2;
            cache->mCoefficients[1] = 0.0f;
            f32 valueDiff = value2 - (valueOffset5 + (f32)(u32)((u32)nextFrameAndValue2 >> 0xC) * valueScale5);
            cache->mCoefficients[2] = (length * -2.0f * 0.0f - valueDiff * 3.0f - length * 0.0f) * (invLength * invLength);
            cache->mCoefficients[3] = (valueDiff * 2.0f + length * 0.0f + length * 0.0f) * (invLength * invLength * invLength);
        }
    } else {
        if ((u32)keyFrame < (u32)rawFrame) {
            do {
                nextFrame = field<s32>(key, 0x4);
                key = (u8*)key + 0x4;
            } while ((u32)(nextFrame & 0xFFF) < (u32)rawFrame);
        } else {
            do {
                previousFrame = field<s32>(key, -0x4);
                key = (u8*)key + -0x4;
            } while ((u32)(previousFrame & 0xFFF) >= (u32)rawFrame);
            key = (u8*)key + 0x4;
        }
        f32 frameScale3 = mFrameScale;
        f32 startFrame3 = mStartFrame;
        s32 nextKey2 = (s32)((u8*)key + -0x4);
        s32 keyFrame3 = field<s32>(key, 0x0) & 0xFFF;
        s32 nextFrameAndValue3 = field<s32>(key, -0x4);
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart = startFrame3 - (f32)(u32)keyFrame3 * frameScale3 + loopOffset;
        f32 pairEnd2 = startFrame3 - (f32)(u32)(nextFrameAndValue3 & 0xFFF) * frameScale3 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            s32 frameAndValue3 = field<s32>(key, 0x0);
            f32 valueScale6 = mValueScale;
            f32 valueOffset6 = mValueOffset;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = valueOffset6 + (f32)(u32)((u32)frameAndValue3 >> 0xC) * valueScale6;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 valueOffset7 = mValueOffset;
            f32 valueScale7 = mValueScale;
            f32 value3 = valueOffset7 + (f32)(u32)((u32)field<s32>(key, 0x0) >> 0xC) * valueScale7;
            f32 nextRawValue = (f32)(u32)((u32)field<s32>(nextKey2, 0x0) >> 0xC);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value3;
            cache->mCoefficients[1] = (valueOffset7 + nextRawValue * valueScale7 - value3) / (pairEnd2 - pairStart);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset8 = mValueOffset;
            f32 valueScale8 = mValueScale;
            f32 value4 = valueOffset8 + (f32)(u32)((u32)field<s32>(key, 0x0) >> 0xC) * valueScale8;
            f32 nextRawValue2 = (f32)(u32)((u32)field<s32>(nextKey2, 0x0) >> 0xC);
            cache->mCoefficients[0] = value4;
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[1] = -0.0f;
            f32 valueDiff2 = value4 - (valueOffset8 + nextRawValue2 * valueScale8);
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart);
            cache->mCoefficients[2] = ((pairEnd2 - pairStart) * -2.0f * -0.0f - valueDiff2 * 3.0f - (pairEnd2 - pairStart) * -0.0f) * (invLength2 * invLength2);
            cache->mCoefficients[3] = (valueDiff2 * 2.0f + (pairEnd2 - pairStart) * -0.0f + (pairEnd2 - pairStart) * -0.0f) * (invLength2 * invLength2 * invLength2);
        }
    }
}

void H3dCurveStepLinear64::fillCache(AnimKeyCache* cache, f32 frame)
{
    f32 pairEnd;
    s32 nextKey;
    f32 pairStart;
    f32 nextFrame;
    f32 localFrame = frame;
    H3dKeyStepLinear64* keys = mKeys;
    f32 loopOffset = 0.0f;
    H3dKeyStepLinear64* lastKey = &keys[mKeyNum - 1];
    s32 isMirrored = 0;
    if (!(localFrame < loopOffset) && !(lastKey->mFrame <= localFrame)) {
        cache->mLoop = 0;
    } else {
        H3dCurveRepeat repeat = localFrame < 0.0f ? mPreRepeat : mPostRepeat;
        if (repeat == cH3dCurveRepeat_Clamp) {
            if (localFrame < 0.0f) {
                f32 value2 = keys->mValue;
                cache->mKey = keys;
                cache->mLoop = -1;
                f32 startFrame = mStartFrame;
                cache->mStartFrame = -3.40282347e38f;
                cache->mCoefficients[0] = value2;
                cache->mEndFrame = startFrame;
                cache->mCoefficients[1] = 0.0f;
                cache->mCoefficients[2] = 0.0f;
                cache->mCoefficients[3] = 0.0f;
                return;
            }
            f32 lastFrame = lastKey->mFrame + mStartFrame;
            f32 value = lastKey->mValue;
            cache->mLoop = 1;
            cache->mKey = NULL;
            f32 endFrame = mEndFrame;
            if (!(endFrame >= lastFrame)) lastFrame = endFrame;
            cache->mStartFrame = lastFrame;
            cache->mCoefficients[0] = value;
            cache->mEndFrame = 3.40282347e38f;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        s32 loop = toInt(floorF(mInvDuration * localFrame));
        cache->mLoop = loop;
        if (repeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) {
            loopOffset = (mEndFrame - mStartFrame) * (f32)loop;
            localFrame -= loopOffset;
        } else {
            isMirrored = 1;
            loopOffset = (mEndFrame - mStartFrame) * (f32)(loop + 1);
            localFrame = loopOffset - localFrame;
        }
    }
    void* key = cache->mKey;
    if (!key) key = &mKeys[toUInt(mInvDuration * ((f32)(mKeyNum - 1) * localFrame))];
    f32 keyFrame = field<f32>(key, 0x0);
    if (isMirrored == 0) {
        if (!(keyFrame > localFrame)) {
            do {
                key = (u8*)key + 0x8;
            } while (field<f32>(key, 0x0) <= localFrame);
            key = (u8*)key + -0x8;
        } else {
            do {
                key = (u8*)key + -0x8;
            } while (field<f32>(key, 0x0) > localFrame);
        }
        f32 startFrame2 = mStartFrame;
        nextKey = (s32)((u8*)key + 0x8);
        f32 keyFrame2 = field<f32>(key, 0x0) + startFrame2;
        f32 nextKeyFrame = field<f32>(key, 0x8) + startFrame2;
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        pairStart = keyFrame2 + loopOffset;
        pairEnd = nextKeyFrame + loopOffset;
        if (interpolation != cH3dCurveInterpolation_Step) {
            if (interpolation == cH3dCurveInterpolation_Linear) goto LB4;
            if (interpolation != cH3dCurveInterpolation_Hermite) return;
            f32 value3 = field<f32>(key, 0x4);
            f32 nextValue = field<f32>(nextKey, 0x4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value3;
            cache->mCoefficients[1] = 0.0f;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            cache->mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * 0.0f - (value3 - nextValue) * 3.0f - (pairEnd - pairStart) * 0.0f) * (invLength * invLength);
            cache->mCoefficients[3] = ((value3 - nextValue) * 2.0f + (pairEnd - pairStart) * 0.0f + (pairEnd - pairStart) * 0.0f) * (invLength * invLength * invLength);
            return;
        }
    } else {
        if (!(keyFrame >= localFrame)) {
            do {
                key = (u8*)key + 0x8;
            } while (field<f32>(key, 0x0) < localFrame);
        } else {
            do {
                key = (u8*)key + -0x8;
            } while (field<f32>(key, 0x0) >= localFrame);
            key = (u8*)key + 0x8;
        }
        f32 startFrame3 = mStartFrame;
        nextKey = (s32)((u8*)key + -0x8);
        f32 keyFrame3 = startFrame3 - field<f32>(key, 0x0);
        f32 nextKeyFrame2 = startFrame3 - field<f32>(key, -0x8);
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        pairStart = keyFrame3 + loopOffset;
        pairEnd = nextKeyFrame2 + loopOffset;
        if (interpolation2 != cH3dCurveInterpolation_Step) {
            if (interpolation2 == cH3dCurveInterpolation_Linear) goto LB4;
            if (interpolation2 != cH3dCurveInterpolation_Hermite) return;
            f32 value4 = field<f32>(key, 0x4);
            f32 nextValue2 = field<f32>(nextKey, 0x4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value4;
            cache->mCoefficients[1] = -0.0f;
            f32 invLength2 = 1.0f / (pairEnd - pairStart);
            cache->mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * -0.0f - (value4 - nextValue2) * 3.0f - (pairEnd - pairStart) * -0.0f) * (invLength2 * invLength2);
            cache->mCoefficients[3] = ((value4 - nextValue2) * 2.0f + (pairEnd - pairStart) * -0.0f + (pairEnd - pairStart) * -0.0f) * (invLength2 * invLength2 * invLength2);
            return;
        }
    }
    nextFrame = field<f32>(key, 0x4);
    cache->mStartFrame = pairStart;
    cache->mEndFrame = pairEnd;
    cache->mCoefficients[0] = nextFrame;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return;
LB4:;
    f32 value5 = field<f32>(key, 0x4);
    f32 nextValue3 = field<f32>(nextKey, 0x4);
    cache->mStartFrame = pairStart;
    cache->mEndFrame = pairEnd;
    cache->mCoefficients[0] = value5;
    cache->mCoefficients[1] = (nextValue3 - value5) / (pairEnd - pairStart);
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return;
}

void H3dCurveUnifiedHermite32::fillCache(AnimKeyCache* cache, f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    u8 previousFrame2;
    u8 nextFrame2;
    f32 localFrame = frame;
    f32 frameScale = mFrameScale;
    H3dKeyUnifiedHermite32* keys = mKeys;
    H3dKeyUnifiedHermite32* lastKey = &keys[mKeyNum - 1];
    s32 isMirrored = 0;
    s32 rawFrame = toUInt(localFrame / frameScale);
    f32 loopOffset = 0.0f;
    if (!(localFrame < 0.0f) && lastKey->mFrame > (u32)rawFrame) {
        cache->mLoop = 0;
    } else {
        H3dCurveRepeat repeat = localFrame < 0.0f ? mPreRepeat : mPostRepeat;
        if (repeat == cH3dCurveRepeat_Clamp) {
            if (localFrame < 0.0f) {
                f32 valueScale2 = mValueScale;
                f32 valueOffset2 = mValueOffset;
                s32 rawValue = keys->mValueLow + ((keys->mValueHighSlopeLow & 0xF) << 8);
                cache->mLoop = -1;
                cache->mKey = keys;
                f32 startFrame = mStartFrame;
                cache->mStartFrame = -3.40282347e38f;
                cache->mEndFrame = startFrame;
                cache->mCoefficients[0] = valueOffset2 + (f32)(u32)rawValue * valueScale2;
                cache->mCoefficients[1] = 0.0f;
                cache->mCoefficients[2] = 0.0f;
                cache->mCoefficients[3] = 0.0f;
                return;
            }
            f32 valueScale = mValueScale;
            f32 rawValue2 = (f32)(u32)(lastKey->mValueLow + ((lastKey->mValueHighSlopeLow & 0xF) << 8));
            f32 lastFrame = (f32)(u32)lastKey->mFrame * frameScale + mStartFrame;
            f32 valueOffset = mValueOffset;
            cache->mLoop = 1;
            cache->mKey = NULL;
            f32 endFrame = mEndFrame;
            if (!(endFrame >= lastFrame)) lastFrame = endFrame;
            cache->mStartFrame = lastFrame;
            cache->mCoefficients[0] = valueOffset + rawValue2 * valueScale;
            cache->mEndFrame = 3.40282347e38f;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        s32 loop = toInt(floorF(mInvDuration * localFrame));
        cache->mLoop = loop;
        if (repeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) {
            loopOffset = (mEndFrame - mStartFrame) * (f32)loop;
            localFrame -= loopOffset;
        } else {
            isMirrored = 1;
            loopOffset = (mEndFrame - mStartFrame) * (f32)(loop + 1);
            localFrame = loopOffset - localFrame;
        }
        rawFrame = toUInt(localFrame / mFrameScale);
    }
    void* key = cache->mKey;
    if (!key) key = &mKeys[toUInt(mInvDuration * ((f32)(mKeyNum - 1) * localFrame))];
    u8 keyFrame = field<u8>(key, 0x0);
    if (isMirrored == 0) {
        if (keyFrame <= (u32)rawFrame) {
            do {
                nextFrame2 = field<u8>(key, 0x4);
                key = (u8*)key + 0x4;
            } while (nextFrame2 <= (u32)rawFrame);
            key = (u8*)key + -0x4;
        } else {
            do {
                previousFrame2 = field<u8>(key, -0x4);
                key = (u8*)key + -0x4;
            } while (previousFrame2 > (u32)rawFrame);
        }
        f32 frameScale2 = mFrameScale;
        f32 startFrame2 = mStartFrame;
        s32 nextKey = (s32)((u8*)key + 0x4);
        u8 keyFrame2 = field<u8>(key, 0x0);
        u8 nextKeyFrame = field<u8>(key, 0x4);
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        f32 pairStart = (f32)(u32)keyFrame2 * frameScale2 + loopOffset + startFrame2;
        f32 pairEnd = (f32)(u32)nextKeyFrame * frameScale2 + loopOffset + startFrame2;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 valueScale3 = mValueScale;
            f32 valueOffset3 = mValueOffset;
            s32 rawValue3 = field<u8>(key, 0x1) + ((field<u8>(key, 0x2) & 0xF) << 8);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = valueOffset3 + (f32)(u32)rawValue3 * valueScale3;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueScale4 = mValueScale;
            f32 valueOffset4 = mValueOffset;
            s32 rawValue4 = field<u8>(key, 0x1) + ((field<u8>(key, 0x2) & 0xF) << 8);
            u8 nextValueHighSlopeLow = field<u8>(nextKey, 0x2);
            u8 nextValueLow = field<u8>(nextKey, 0x1);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            f32 value = valueOffset4 + (f32)(u32)rawValue4 * valueScale4;
            cache->mCoefficients[0] = value;
            cache->mCoefficients[1] = (valueOffset4 + (f32)(u32)(nextValueLow + ((nextValueHighSlopeLow & 0xF) << 8)) * valueScale4 - value) / (pairEnd - pairStart);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Hermite) {
            u8 valueHighSlopeLow = field<u8>(key, 0x2);
            f32 valueOffset5 = mValueOffset;
            f32 valueScale5 = mValueScale;
            u8 nextValueHighSlopeLow2 = field<u8>(nextKey, 0x2);
            s8 nextSlopeHigh = field<s8>(nextKey, 0x3);
            f32 rawValue5 = (f32)(u32)(field<u8>(key, 0x1) + ((valueHighSlopeLow & 0xF) << 8));
            s32 nextRawValue = field<u8>(nextKey, 0x1) + ((nextValueHighSlopeLow2 & 0xF) << 8);
            s32 rawSlope = (field<s8>(key, 0x3) << 4) + (valueHighSlopeLow >> 4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            f32 value2 = valueOffset5 + rawValue5 * valueScale5;
            cache->mCoefficients[0] = value2;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            f32 valueDiff = value2 - (valueOffset5 + (f32)(u32)nextRawValue * valueScale5);
            f32 slope = (f32)rawSlope * 0.03125f;
            f32 nextSlope = (f32)(s32)((nextSlopeHigh << 4) + (nextValueHighSlopeLow2 >> 4)) * 0.03125f;
            cache->mCoefficients[1] = slope;
            cache->mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            cache->mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
    } else {
        if (keyFrame < (u32)rawFrame) {
            do {
                nextFrame = field<u8>(key, 0x4);
                key = (u8*)key + 0x4;
            } while (nextFrame < (u32)rawFrame);
        } else {
            do {
                previousFrame = field<u8>(key, -0x4);
                key = (u8*)key + -0x4;
            } while (previousFrame >= (u32)rawFrame);
            key = (u8*)key + 0x4;
        }
        f32 frameScale3 = mFrameScale;
        f32 startFrame3 = mStartFrame;
        u8 keyFrame3 = field<u8>(key, 0x0);
        u8 nextKeyFrame2 = field<u8>(key, -0x4);
        s32 nextKey2 = (s32)((u8*)key + -0x4);
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart2 = startFrame3 - (f32)(u32)keyFrame3 * frameScale3 + loopOffset;
        f32 pairEnd2 = startFrame3 - (f32)(u32)nextKeyFrame2 * frameScale3 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            cache->mCoefficients[0] = mValueOffset + (f32)(u32)(field<u8>(key, 0x1) + ((field<u8>(key, 0x2) & 0xF) << 8)) * mValueScale;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 valueOffset6 = mValueOffset;
            f32 valueScale6 = mValueScale;
            f32 nextValue = valueOffset6 + (f32)(u32)(field<u8>(nextKey2, 0x1) + ((field<u8>(nextKey2, 0x2) & 0xF) << 8)) * valueScale6;
            f32 value3 = valueOffset6 + (f32)(u32)(field<u8>(key, 0x1) + ((field<u8>(key, 0x2) & 0xF) << 8)) * valueScale6;
            cache->mCoefficients[0] = value3;
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[1] = (nextValue - value3) / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Hermite) {
            u8 valueHighSlopeLow2 = field<u8>(key, 0x2);
            f32 valueOffset7 = mValueOffset;
            f32 valueScale7 = mValueScale;
            u8 nextValueHighSlopeLow3 = field<u8>(nextKey2, 0x2);
            s32 rawSlope2 = (field<s8>(key, 0x3) << 4) + (valueHighSlopeLow2 >> 4);
            f32 value4 = valueOffset7 + (f32)(u32)(field<u8>(key, 0x1) + ((valueHighSlopeLow2 & 0xF) << 8)) * valueScale7;
            f32 nextRawSlope = (f32)(s32)((field<s8>(nextKey2, 0x3) << 4) + (nextValueHighSlopeLow3 >> 4));
            f32 nextRawValue2 = (f32)(u32)(field<u8>(nextKey2, 0x1) + ((nextValueHighSlopeLow3 & 0xF) << 8));
            cache->mCoefficients[0] = value4;
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart2);
            f32 valueDiff2 = value4 - (valueOffset7 + nextRawValue2 * valueScale7);
            f32 slope2 = (f32)rawSlope2 * -0.03125f;
            f32 nextSlope2 = nextRawSlope * -0.03125f;
            cache->mCoefficients[1] = slope2;
            cache->mCoefficients[2] = ((pairEnd2 - pairStart2) * -2.0f * slope2 - valueDiff2 * 3.0f - (pairEnd2 - pairStart2) * nextSlope2) * (invLength2 * invLength2);
            cache->mCoefficients[3] = (valueDiff2 * 2.0f + (pairEnd2 - pairStart2) * slope2 + (pairEnd2 - pairStart2) * nextSlope2) * (invLength2 * invLength2 * invLength2);
        }
    }
}

H3dKeyUnifiedHermite48* H3dCurveUnifiedHermite48::findKey(f32 frame)
{
    H3dKeyUnifiedHermite48* foundKey;
    u16 previousFrame;
    u16 nextFrame;
    H3dKeyUnifiedHermite48* keys = mKeys;
    s32 rawFrame = toInt(frame / mFrameScale * 32.0f);
    if (keys->mFrame > (u32)rawFrame) return keys;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite48* lastKey = &keys[keyNum - 1];
    if ((u32)rawFrame >= lastKey->mFrame) {
        foundKey = lastKey;
    } else {
        s32 guess = toUInt(mInvDuration * ((f32)(keyNum - 1) * frame));
        foundKey = &keys[guess];
        if ((u32)rawFrame >= foundKey->mFrame) {
            do {
                nextFrame = field<u16>(foundKey, 0x6);
                foundKey = (H3dKeyUnifiedHermite48*)((u8*)foundKey + 0x6);
            } while (nextFrame <= (u32)rawFrame);
            return (H3dKeyUnifiedHermite48*)((u8*)foundKey + -0x6);
        }
        do {
            previousFrame = field<u16>(foundKey, -0x6);
            foundKey = (H3dKeyUnifiedHermite48*)((u8*)foundKey + -0x6);
        } while (previousFrame > (u32)rawFrame);
    }
    return foundKey;
}

void H3dCurveUnifiedHermite48::fillCache(AnimKeyCache* cache, f32 frame)
{
    u16 previousFrame;
    u16 nextFrame;
    u16 previousFrame2;
    u16 nextFrame2;
    s32 isMirrored = 0;
    f32 localFrame = frame;
    f32 frameScale = mFrameScale;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite48* keys = mKeys;
    f32 loopOffset = 0.0f;
    H3dKeyUnifiedHermite48* lastKey = &keys[keyNum - 1];
    s32 zero_ = isMirrored;
    s32 rawFrame = toInt(localFrame / frameScale * 32.0f);
    if (!(localFrame < 0.0f) && lastKey->mFrame > (u32)rawFrame) {
        cache->mLoop = zero_;
    } else {
        H3dCurveRepeat repeat = localFrame < 0.0f ? mPreRepeat : mPostRepeat;
        if (repeat == cH3dCurveRepeat_Clamp) {
            if (localFrame < 0.0f) {
                f32 valueScale2 = mValueScale;
                f32 valueOffset2 = mValueOffset;
                u16 rawValue = keys->mValue;
                cache->mLoop = -1;
                cache->mKey = keys;
                f32 startFrame = mStartFrame;
                cache->mCoefficients[0] = valueOffset2 + (f32)(u32)rawValue * valueScale2;
                cache->mCoefficients[1] = 0.0f;
                cache->mCoefficients[2] = 0.0f;
                cache->mCoefficients[3] = 0.0f;
                cache->mStartFrame = -3.40282347e38f;
                cache->mEndFrame = startFrame;
                return;
            }
            f32 valueScale = mValueScale;
            f32 rawValue2 = (f32)(u32)lastKey->mValue;
            f32 lastFrame = (f32)(u32)lastKey->mFrame * 0.03125f * frameScale + mStartFrame;
            f32 valueOffset = mValueOffset;
            cache->mLoop = 1;
            cache->mKey = (void*)zero_;
            f32 endFrame = mEndFrame;
            cache->mCoefficients[0] = valueOffset + rawValue2 * valueScale;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            if (!(endFrame >= lastFrame)) lastFrame = endFrame;
            cache->mStartFrame = lastFrame;
            cache->mEndFrame = 3.40282347e38f;
            return;
        }
        s32 loop = toInt(floorF(mInvDuration * localFrame));
        cache->mLoop = loop;
        if (repeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) {
            loopOffset = (mEndFrame - mStartFrame) * (f32)loop;
            localFrame -= loopOffset;
        } else {
            isMirrored = 1;
            loopOffset = (mEndFrame - mStartFrame) * (f32)(loop + 1);
            localFrame = loopOffset - localFrame;
        }
        rawFrame = toInt(localFrame / mFrameScale * 32.0f);
    }
    void* key = cache->mKey;
    if (!key) {
        s32 guess = toUInt(mInvDuration * ((f32)(mKeyNum - 1) * localFrame));
        key = &mKeys[guess];
    }
    u16 keyFrame = field<u16>(key, 0x0);
    if (isMirrored == 0) {
        if (keyFrame <= (u32)rawFrame) {
            do {
                nextFrame2 = field<u16>(key, 0x6);
                key = (u8*)key + 0x6;
            } while (nextFrame2 <= (u32)rawFrame);
            key = (u8*)key + -0x6;
        } else {
            do {
                previousFrame2 = field<u16>(key, -0x6);
                key = (u8*)key + -0x6;
            } while (previousFrame2 > (u32)rawFrame);
        }
        s32 nextKey = (s32)((u8*)key + 0x6);
        f32 frameScale2 = mFrameScale;
        f32 nextKeyFrame = (f32)(u32)field<u16>(key, 0x6) * 0.03125f * frameScale2;
        f32 keyFrame2 = (f32)(u32)field<u16>(key, 0x0) * 0.03125f * frameScale2 + loopOffset;
        f32 startFrame2 = mStartFrame;
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        f32 pairEnd = nextKeyFrame + loopOffset + startFrame2;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 valueScale3 = mValueScale;
            f32 valueOffset3 = mValueOffset;
            u16 rawValue3 = field<u16>(key, 0x2);
            cache->mStartFrame = keyFrame2 + startFrame2;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = valueOffset3 + (f32)(u32)rawValue3 * valueScale3;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset4 = mValueOffset;
            f32 valueScale4 = mValueScale;
            u16 rawValue4 = field<u16>(key, 0x2);
            u16 nextRawValue = field<u16>(nextKey, 0x2);
            cache->mStartFrame = keyFrame2 + startFrame2;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            f32 value = valueOffset4 + (f32)(u32)rawValue4 * valueScale4;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value;
            cache->mCoefficients[1] = (valueOffset4 + (f32)(u32)nextRawValue * valueScale4 - value) / (pairEnd - (keyFrame2 + startFrame2));
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset5 = mValueOffset;
            f32 valueScale5 = mValueScale;
            u16 rawValue5 = field<u16>(key, 0x2);
            u16 nextRawValue2 = field<u16>(nextKey, 0x2);
            s16 rawSlope = field<s16>(key, 0x4);
            s16 nextRawSlope = field<s16>(nextKey, 0x4);
            cache->mStartFrame = keyFrame2 + startFrame2;
            cache->mEndFrame = pairEnd;
            f32 value2 = valueOffset5 + (f32)(u32)rawValue5 * valueScale5;
            cache->mCoefficients[0] = value2;
            f32 nextSlope = (f32)nextRawSlope * 0.00390625f;
            f32 valueDiff = value2 - (valueOffset5 + (f32)(u32)nextRawValue2 * valueScale5);
            f32 slope = (f32)rawSlope * 0.00390625f;
            f32 length = pairEnd - (keyFrame2 + startFrame2);
            cache->mCoefficients[1] = slope;
            f32 invLength = 1.0f / length;
            cache->mCoefficients[2] = (length * -2.0f * slope - valueDiff * 3.0f - length * nextSlope) * (invLength * invLength);
            cache->mCoefficients[3] = (valueDiff * 2.0f + length * slope + length * nextSlope) * (invLength * invLength * invLength);
        }
    } else {
        if (keyFrame < (u32)rawFrame) {
            do {
                nextFrame = field<u16>(key, 0x6);
                key = (u8*)key + 0x6;
            } while (nextFrame < (u32)rawFrame);
        } else {
            do {
                previousFrame = field<u16>(key, -0x6);
                key = (u8*)key + -0x6;
            } while (previousFrame >= (u32)rawFrame);
            key = (u8*)key + 0x6;
        }
        f32 frameScale3 = mFrameScale;
        f32 startFrame3 = mStartFrame;
        u16 keyFrame3 = field<u16>(key, 0x0);
        u16 nextKeyFrame2 = field<u16>(key, -0x6);
        s32 nextKey2 = (s32)((u8*)key + -0x6);
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart = startFrame3 - (f32)(u32)keyFrame3 * 0.03125f * frameScale3 + loopOffset;
        f32 pairEnd2 = startFrame3 - (f32)(u32)nextKeyFrame2 * 0.03125f * frameScale3 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            f32 valueScale6 = mValueScale;
            f32 valueOffset6 = mValueOffset;
            u16 rawValue6 = field<u16>(key, 0x2);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = valueOffset6 + (f32)(u32)rawValue6 * valueScale6;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 valueOffset7 = mValueOffset;
            f32 valueScale7 = mValueScale;
            u16 rawValue7 = field<u16>(key, 0x2);
            u16 nextRawValue3 = field<u16>(nextKey2, 0x2);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd2;
            f32 value3 = valueOffset7 + (f32)(u32)rawValue7 * valueScale7;
            cache->mCoefficients[0] = value3;
            cache->mCoefficients[1] = (valueOffset7 + (f32)(u32)nextRawValue3 * valueScale7 - value3) / (pairEnd2 - pairStart);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset8 = mValueOffset;
            f32 valueScale8 = mValueScale;
            u16 rawValue8 = field<u16>(key, 0x2);
            u16 nextRawValue4 = field<u16>(nextKey2, 0x2);
            s16 rawSlope2 = field<s16>(key, 0x4);
            s16 nextRawSlope2 = field<s16>(nextKey2, 0x4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd2;
            f32 value4 = valueOffset8 + (f32)(u32)rawValue8 * valueScale8;
            cache->mCoefficients[0] = value4;
            f32 nextSlope2 = (f32)nextRawSlope2 * -0.00390625f;
            f32 valueDiff2 = value4 - (valueOffset8 + (f32)(u32)nextRawValue4 * valueScale8);
            f32 slope2 = (f32)rawSlope2 * -0.00390625f;
            cache->mCoefficients[1] = slope2;
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart);
            cache->mCoefficients[2] = ((pairEnd2 - pairStart) * -2.0f * slope2 - valueDiff2 * 3.0f - (pairEnd2 - pairStart) * nextSlope2) * (invLength2 * invLength2);
            cache->mCoefficients[3] = (valueDiff2 * 2.0f + (pairEnd2 - pairStart) * slope2 + (pairEnd2 - pairStart) * nextSlope2) * (invLength2 * invLength2 * invLength2);
        }
    }
}

void H3dCurveUnifiedHermite96::fillCache(AnimKeyCache* cache, f32 frame)
{
    f32 localFrame = frame;
    s32 isMirrored = 0;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite96* keys = mKeys;
    f32 loopOffset = 0.0f;
    H3dKeyUnifiedHermite96* lastKey = &keys[keyNum - 1];
    if (!(localFrame < loopOffset) && !(lastKey->mFrame <= localFrame)) {
        cache->mLoop = 0;
    } else {
        H3dCurveRepeat repeat = localFrame < 0.0f ? mPreRepeat : mPostRepeat;
        if (repeat == cH3dCurveRepeat_Clamp) {
            if (localFrame < 0.0f) {
                f32 value2 = keys->mValue;
                cache->mKey = keys;
                cache->mLoop = -1;
                f32 startFrame = mStartFrame;
                cache->mStartFrame = -3.40282347e38f;
                cache->mCoefficients[0] = value2;
                cache->mEndFrame = startFrame;
                cache->mCoefficients[1] = 0.0f;
                cache->mCoefficients[2] = 0.0f;
                cache->mCoefficients[3] = 0.0f;
                return;
            }
            f32 lastFrame = lastKey->mFrame + mStartFrame;
            f32 value = lastKey->mValue;
            cache->mLoop = 1;
            cache->mKey = NULL;
            f32 endFrame = mEndFrame;
            if (!(endFrame >= lastFrame)) lastFrame = endFrame;
            cache->mStartFrame = lastFrame;
            cache->mCoefficients[0] = value;
            cache->mEndFrame = 3.40282347e38f;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        s32 loop = toInt(floorF(mInvDuration * localFrame));
        cache->mLoop = loop;
        if (repeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) {
            loopOffset = (mEndFrame - mStartFrame) * (f32)loop;
            localFrame -= loopOffset;
        } else {
            isMirrored = 1;
            loopOffset = (mEndFrame - mStartFrame) * (f32)(loop + 1);
            localFrame = loopOffset - localFrame;
        }
    }
    void* key = cache->mKey;
    if (!key) {
        s32 guess = toUInt(mInvDuration * ((f32)(mKeyNum - 1) * localFrame));
        key = &mKeys[guess];
    }
    f32 keyFrame = field<f32>(key, 0x0);
    if (isMirrored == 0) {
        if (!(keyFrame > localFrame)) {
            do {
                key = (u8*)key + 0xC;
            } while (field<f32>(key, 0x0) <= localFrame);
            key = (u8*)key + -0xC;
        } else {
            do {
                key = (u8*)key + -0xC;
            } while (field<f32>(key, 0x0) > localFrame);
        }
        f32 startFrame2 = mStartFrame;
        s32 nextKey = (s32)((u8*)key + 0xC);
        f32 keyFrame2 = field<f32>(key, 0x0) + startFrame2;
        f32 nextKeyFrame = field<f32>(key, 0xC) + startFrame2;
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        f32 pairStart = keyFrame2 + loopOffset;
        f32 pairEnd = nextKeyFrame + loopOffset;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 value3 = field<f32>(key, 0x4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value3;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 value4 = field<f32>(key, 0x4);
            f32 nextValue = field<f32>(nextKey, 0x4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value4;
            cache->mCoefficients[1] = (nextValue - value4) / (pairEnd - pairStart);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 value5 = field<f32>(key, 0x4);
            f32 slope = field<f32>(key, 0x8);
            f32 nextValue2 = field<f32>(nextKey, 0x4);
            f32 nextSlope = field<f32>(nextKey, 0x8);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value5;
            cache->mCoefficients[1] = slope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            cache->mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - (value5 - nextValue2) * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            cache->mCoefficients[3] = ((value5 - nextValue2) * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
    } else {
        if (!(keyFrame >= localFrame)) {
            do {
                key = (u8*)key + 0xC;
            } while (field<f32>(key, 0x0) < localFrame);
        } else {
            do {
                key = (u8*)key + -0xC;
            } while (field<f32>(key, 0x0) >= localFrame);
            key = (u8*)key + 0xC;
        }
        f32 startFrame3 = mStartFrame;
        s32 nextKey2 = (s32)((u8*)key + -0xC);
        f32 keyFrame3 = startFrame3 - field<f32>(key, 0x0);
        f32 nextKeyFrame2 = startFrame3 - field<f32>(key, -0xC);
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart2 = keyFrame3 + loopOffset;
        f32 pairEnd2 = nextKeyFrame2 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            f32 value6 = field<f32>(key, 0x4);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value6;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 value7 = field<f32>(key, 0x4);
            f32 nextValue3 = field<f32>(nextKey2, 0x4);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value7;
            cache->mCoefficients[1] = (nextValue3 - value7) / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Hermite) {
            f32 nextSlope2 = field<f32>(nextKey2, 0x8);
            f32 value8 = field<f32>(key, 0x4);
            f32 nextValue4 = field<f32>(nextKey2, 0x4);
            f32 slope2 = -field<f32>(key, 0x8);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value8;
            cache->mCoefficients[1] = slope2;
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = ((pairEnd2 - pairStart2) * -2.0f * slope2 - (value8 - nextValue4) * 3.0f - (pairEnd2 - pairStart2) * -nextSlope2) * (invLength2 * invLength2);
            cache->mCoefficients[3] = ((value8 - nextValue4) * 2.0f + (pairEnd2 - pairStart2) * slope2 + (pairEnd2 - pairStart2) * -nextSlope2) * (invLength2 * invLength2 * invLength2);
        }
    }
}
