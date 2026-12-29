#include "Gfx/H3dCurveEvaluate.hpp"

#include "Gfx/H3dCurveCache.hpp"
#include "Gfx/H3dCurveCacheHermite.hpp"
#include "Gfx/H3dCurveInterpolation.hpp"
#include "Gfx/H3dCurveRepeat.hpp"
#include "Library/MathHermitePivotLookAt.hpp"
#include "Raw.hpp"
#include "Types.hpp"

CommandBlock::CommandBlock()
{
    mCommands = NULL;
    mCommandNum = 0;
}

bool AnimKeyCache::setStepLinear32Mirrored(H3dCurveStepLinear32* curve, H3dKeyStepLinear32* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - (f32)(u32)(key->mFrameAndValue & 0xFFF) * frameScale + frameOffset;
    f32 pairEnd = startFrame - (f32)(u32)(field<s32>(key, -0x4) & 0xFFF) * frameScale + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x4;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            mCoefficients[0] = curve->mValueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * curve->mValueScale;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset = curve->mValueOffset;
            f32 valueScale = curve->mValueScale;
            f32 value = valueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * valueScale;
            f32 nextRawValue = (f32)(u32)((u32)field<s32>(key, -0x4) >> 0xC);
            mCoefficients[0] = value;
            mCoefficients[1] = (valueOffset + nextRawValue * valueScale - value) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueScale2 = curve->mValueScale;
            f32 valueOffset2 = curve->mValueOffset;
            f32 nextValue = valueOffset2 + (f32)(u32)((u32)field<s32>(key, -0x4) >> 0xC) * valueScale2;
            f32 value2 = valueOffset2 + (f32)(u32)(key->mFrameAndValue >> 0xC) * valueScale2;
            mCoefficients[0] = value2;
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[1] = -0.0f;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * -0.0f - (value2 - nextValue) * 3.0f - (pairEnd - pairStart) * -0.0f) * (invLength * invLength);
            mCoefficients[3] = ((value2 - nextValue) * 2.0f + (pairEnd - pairStart) * -0.0f + (pairEnd - pairStart) * -0.0f) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setStepLinear64Mirrored(H3dCurveStepLinear64* curve, H3dKeyStepLinear64* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - key->mFrame + frameOffset;
    f32 pairEnd = startFrame - field<f32>(key, -0x8) + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x8;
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
            f32 nextValue = field<f32>(key, -0x4);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            mCoefficients[1] = (nextValue - value2) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 value3 = key->mValue;
            f32 nextValue2 = field<f32>(key, -0x4);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value3;
            mCoefficients[1] = -0.0f;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * -0.0f - (value3 - nextValue2) * 3.0f - (pairEnd - pairStart) * -0.0f) * (invLength * invLength);
            mCoefficients[3] = ((value3 - nextValue2) * 2.0f + (pairEnd - pairStart) * -0.0f + (pairEnd - pairStart) * -0.0f) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setUnifiedHermite32Mirrored(H3dCurveUnifiedHermite32* curve, H3dKeyUnifiedHermite32* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - (f32)(u32)key->mFrame * frameScale + frameOffset;
    f32 pairEnd = startFrame - (f32)(u32)field<u8>(key, -0x4) * frameScale + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x4;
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
            u8 nextValueHighSlopeLow = field<u8>(key, -0x2);
            u8 nextValueLow = field<u8>(key, -0x3);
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
            u8 nextValueHighSlopeLow2 = field<u8>(key, -0x2);
            f32 value2 = valueOffset3 + (f32)(u32)(key->mValueLow + ((valueHighSlopeLow & 0xF) << 8)) * valueScale3;
            s32 nextRawValue = field<u8>(key, -0x3) + ((nextValueHighSlopeLow2 & 0xF) << 8);
            s8 slopeHigh = key->mSlopeHigh;
            s8 nextSlopeHigh = field<s8>(key, -0x1);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue * valueScale3);
            f32 invLength = 1.0f / (pairEnd - pairStart);
            f32 slope = (f32)(s32)((slopeHigh << 4) + (valueHighSlopeLow >> 4)) * -0.03125f;
            f32 nextSlope = (f32)(s32)((nextSlopeHigh << 4) + (nextValueHighSlopeLow2 >> 4)) * -0.03125f;
            mCoefficients[1] = slope;
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setUnifiedHermite48Mirrored(H3dCurveUnifiedHermite48* curve, H3dKeyUnifiedHermite48* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - (f32)(u32)key->mFrame * 0.03125f * frameScale + frameOffset;
    f32 pairEnd = startFrame - (f32)(u32)field<u16>(key, -0x6) * 0.03125f * frameScale + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x6;
        H3dCurveInterpolation interpolation = curve->mInterpolation;
        if (interpolation == cH3dCurveInterpolation_Step) {
            f32 valueScale = curve->mValueScale;
            f32 valueOffset = curve->mValueOffset;
            u16 rawValue = key->mValue;
            mStartFrame = pairStart;
            mCoefficients[1] = 0.0f;
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mEndFrame = pairEnd;
            mCoefficients[0] = valueOffset + (f32)(u32)rawValue * valueScale;
        } else if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset2 = curve->mValueOffset;
            f32 valueScale2 = curve->mValueScale;
            u16 rawValue2 = key->mValue;
            u16 nextRawValue = field<u16>(key, -0x4);
            mStartFrame = pairStart;
            f32 value = valueOffset2 + (f32)(u32)rawValue2 * valueScale2;
            mCoefficients[1] = (valueOffset2 + (f32)(u32)nextRawValue * valueScale2 - value) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
            mEndFrame = pairEnd;
            mCoefficients[0] = value;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset3 = curve->mValueOffset;
            f32 valueScale3 = curve->mValueScale;
            f32 value2 = valueOffset3 + (f32)(u32)key->mValue * valueScale3;
            u16 nextRawValue2 = field<u16>(key, -0x4);
            s16 slope = key->mSlope;
            s16 nextRawSlope = field<s16>(key, -0x2);
            mStartFrame = pairStart;
            f32 nextSlope = (f32)nextRawSlope * -0.00390625f;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue2 * valueScale3);
            f32 slope2 = (f32)slope * -0.00390625f;
            mCoefficients[1] = slope2;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope2 - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope2 + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setUnifiedHermite96Mirrored(H3dCurveUnifiedHermite96* curve, H3dKeyUnifiedHermite96* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - key->mFrame + frameOffset;
    f32 pairEnd = startFrame - field<f32>(key, -0xC) + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0xC;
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
            f32 nextValue = field<f32>(key, -0x8);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            mCoefficients[1] = (nextValue - value2) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 slope = key->mSlope;
            f32 nextSlope = field<f32>(key, -0x4);
            f32 value3 = key->mValue;
            f32 nextValue2 = field<f32>(key, -0x8);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value3;
            mCoefficients[1] = -slope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * -slope - (value3 - nextValue2) * 3.0f - (pairEnd - pairStart) * -nextSlope) * (invLength * invLength);
            mCoefficients[3] = ((value3 - nextValue2) * 2.0f + (pairEnd - pairStart) * -slope + (pairEnd - pairStart) * -nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool AnimKeyCache::setHermite48Mirrored(H3dCurveHermite48* curve, H3dKeyHermite48* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - (f32)(u32)key->mFrame * frameScale + frameOffset;
    f32 pairEnd = startFrame - (f32)(u32)field<u8>(key, -0x6) * frameScale + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x6;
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
            u8 nextValueHigh = field<u8>(key, -0x4);
            u8 nextValueLow = field<u8>(key, -0x5);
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
            u8 nextInSlopeLow = field<u8>(key, -0x3);
            s32 nextInSlopeHigh = (s8)(field<u8>(key, -0x2) << 4);
            f32 value2 = valueOffset3 + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * valueScale3;
            s32 nextRawValue = field<u8>(key, -0x5) + (field<u8>(key, -0x4) << 8);
            s8 outSlopeHigh = key->mOutSlopeHigh;
            u8 inSlopeHighOutSlopeLow = key->mInSlopeHighOutSlopeLow;
            mStartFrame = pairStart;
            f32 nextSlope = (f32)(nextInSlopeLow + (nextInSlopeHigh << 4)) * -0.03125f;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue * valueScale3);
            f32 slope = (f32)(s32)((outSlopeHigh << 4) + (inSlopeHighOutSlopeLow >> 4)) * -0.03125f;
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

bool AnimKeyCache::setHermite64Mirrored(H3dCurveHermite64* curve, H3dKeyHermite64* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 frameScale = curve->mFrameScale;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - (f32)(u32)(key->mFrameAndValue & 0xFFF) * frameScale + frameOffset;
    f32 pairEnd = startFrame - (f32)(u32)(field<s32>(key, -0x8) & 0xFFF) * frameScale + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x8;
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
            s32 nextFrameAndValue = field<s32>(key, -0x8);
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
            s32 nextRawValue = (u32)field<s32>(key, -0x8) >> 0xC;
            s16 outSlope = key->mOutSlope;
            s16 nextRawSlope = field<s16>(key, -0x4);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            f32 valueDiff = value2 - (valueOffset3 + (f32)(u32)nextRawValue * valueScale3);
            f32 slope = (f32)outSlope * -0.00390625f;
            f32 nextSlope = (f32)nextRawSlope * -0.00390625f;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[1] = slope;
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

// The same for a stretch played backward: from this key to the one before it.
bool AnimKeyCache::setHermite128Mirrored(H3dCurveHermite128* curve, H3dKeyHermite128* key, f32 frameOffset, f32 frame)
{
    s32 isInside;
    f32 startFrame = curve->mStartFrame;
    f32 pairStart = startFrame - key->mFrame + frameOffset;
    f32 pairEnd = startFrame - field<f32>(key, -0x10) + frameOffset;
    if (frame < pairStart || pairEnd <= frame) {
        isInside = 0;
    } else {
        mKey = (u8*)key + -0x10;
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
            f32 nextValue = field<f32>(key, -0xC);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value2;
            mCoefficients[1] = (nextValue - value2) / (pairEnd - pairStart);
            mCoefficients[2] = 0.0f;
            mCoefficients[3] = 0.0f;
        } else if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 outSlope = key->mOutSlope;
            f32 nextSlope = field<f32>(key, -0x8);
            f32 value3 = key->mValue;
            f32 nextValue2 = field<f32>(key, -0xC);
            mStartFrame = pairStart;
            mEndFrame = pairEnd;
            mCoefficients[0] = value3;
            mCoefficients[1] = -outSlope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * -outSlope - (value3 - nextValue2) * 3.0f - (pairEnd - pairStart) * -nextSlope) * (invLength * invLength);
            mCoefficients[3] = ((value3 - nextValue2) * 2.0f + (pairEnd - pairStart) * -outSlope + (pairEnd - pairStart) * -nextSlope) * (invLength * invLength * invLength);
        }
        isInside = 1;
    }
    return isInside;
}

bool H3dCurveStepLinear32::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat;
    H3dKeyStepLinear32* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[mKeyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L61;
            }
            return cache->setStepLinear32(this, (H3dKeyStepLinear32*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L61:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setStepLinear32(this, (H3dKeyStepLinear32*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setStepLinear32Mirrored(this, (H3dKeyStepLinear32*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            keys = (H3dKeyStepLinear32*)mPreRepeat;
            if (loop + 1 != 0) goto L14;
        }
        return cache->setStepLinear32(this, keys, 0.0f, frame);
    }
    keys = (H3dKeyStepLinear32*)mPostRepeat;
L14:;
    if (keys) {
        if ((u32)(s32)keys != (u32)2 || (loop + 1 & 1) == 0) return cache->setStepLinear32(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        return cache->setStepLinear32Mirrored(this, &mKeys[mKeyNum - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    f32 valueScale = mValueScale;
    u32 frameAndValue = mKeys[mKeyNum - 1].mFrameAndValue;
    f32 lastFrame = (f32)(u32)(frameAndValue & 0xFFF) * mFrameScale + mStartFrame;
    f32 valueOffset = mValueOffset;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mCoefficients[0] = valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

bool H3dCurveStepLinear64::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat2;
    H3dCurveRepeat postRepeat;
    H3dKeyStepLinear64* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[mKeyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L56;
            }
            return cache->setStepLinear64(this, (H3dKeyStepLinear64*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L56:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setStepLinear64(this, (H3dKeyStepLinear64*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setStepLinear64Mirrored(this, (H3dKeyStepLinear64*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            postRepeat2 = mPreRepeat;
            if (loop + 1 != 0) goto L14;
        }
        return cache->setStepLinear64(this, keys, 0.0f, frame);
    }
    postRepeat2 = mPostRepeat;
L14:;
    if (postRepeat2 != cH3dCurveRepeat_Clamp) {
        if (postRepeat2 != cH3dCurveRepeat_Mirror || (loop + 1 & 1) == 0) return cache->setStepLinear64(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        return cache->setStepLinear64Mirrored(this, &mKeys[mKeyNum - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    f32 startFrame = mStartFrame;
    H3dKeyStepLinear64* lastKey = &mKeys[mKeyNum - 1];
    f32 frame2 = lastKey->mFrame;
    f32 value = lastKey->mValue;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 lastFrame = frame2 + startFrame;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[0] = value;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

bool H3dCurveUnifiedHermite32::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat;
    H3dKeyUnifiedHermite32* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[mKeyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L63;
            }
            return cache->setUnifiedHermite32(this, (H3dKeyUnifiedHermite32*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L63:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setUnifiedHermite32(this, (H3dKeyUnifiedHermite32*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setUnifiedHermite32Mirrored(this, (H3dKeyUnifiedHermite32*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            keys = (H3dKeyUnifiedHermite32*)mPreRepeat;
            if (loop + 1 != 0) goto L14;
        }
        return cache->setUnifiedHermite32(this, keys, 0.0f, frame);
    }
    keys = (H3dKeyUnifiedHermite32*)mPostRepeat;
L14:;
    if (keys) {
        if ((u32)(s32)keys != (u32)2 || (loop + 1 & 1) == 0) return cache->setUnifiedHermite32(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        return cache->setUnifiedHermite32Mirrored(this, &mKeys[mKeyNum - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    f32 valueScale = mValueScale;
    H3dKeyUnifiedHermite32* lastKey = &mKeys[mKeyNum - 1];
    f32 rawValue = (f32)(u32)(lastKey->mValueLow + ((lastKey->mValueHighSlopeLow & 0xF) << 8));
    f32 lastFrame = (f32)(u32)lastKey->mFrame * mFrameScale + mStartFrame;
    f32 valueOffset = mValueOffset;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mCoefficients[0] = valueOffset + rawValue * valueScale;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

bool H3dCurveUnifiedHermite48::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite48* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[keyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L64;
            }
            return cache->setUnifiedHermite48(this, (H3dKeyUnifiedHermite48*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L64:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setUnifiedHermite48(this, (H3dKeyUnifiedHermite48*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setUnifiedHermite48Mirrored(this, (H3dKeyUnifiedHermite48*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            keys = (H3dKeyUnifiedHermite48*)mPreRepeat;
            if (loop + 1 != 0) goto L15;
        }
        return cache->setUnifiedHermite48(this, keys, 0.0f, frame);
    }
    keys = (H3dKeyUnifiedHermite48*)mPostRepeat;
L15:;
    if (keys) {
        if ((u32)(s32)keys != (u32)2 || (loop + 1 & 1) == 0) return cache->setUnifiedHermite48(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        u16 keyNum3 = mKeyNum;
        return cache->setUnifiedHermite48Mirrored(this, &mKeys[keyNum3 - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    u16 keyNum2 = mKeyNum;
    H3dKeyUnifiedHermite48* keys2 = mKeys;
    s32 lastKeyOffset = keyNum2 * 6 - 6;
    f32 rawValue = (f32)(u32)field<u16>(keys2, lastKeyOffset + 0x2);
    f32 valueScale = mValueScale;
    f32 lastFrame = (f32)(u32)field<u16>(keys2, lastKeyOffset) * 0.03125f * mFrameScale + mStartFrame;
    f32 valueOffset = mValueOffset;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mCoefficients[0] = valueOffset + rawValue * valueScale;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

bool H3dCurveUnifiedHermite96::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat2;
    H3dCurveRepeat postRepeat;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite96* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[keyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L5A;
            }
            return cache->setUnifiedHermite96(this, (H3dKeyUnifiedHermite96*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L5A:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setUnifiedHermite96(this, (H3dKeyUnifiedHermite96*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setUnifiedHermite96Mirrored(this, (H3dKeyUnifiedHermite96*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            postRepeat2 = mPreRepeat;
            if (loop + 1 != 0) goto L15;
        }
        return cache->setUnifiedHermite96(this, keys, 0.0f, frame);
    }
    postRepeat2 = mPostRepeat;
L15:;
    if (postRepeat2 != cH3dCurveRepeat_Clamp) {
        if (postRepeat2 != cH3dCurveRepeat_Mirror || (loop + 1 & 1) == 0) return cache->setUnifiedHermite96(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        u16 keyNum3 = mKeyNum;
        return cache->setUnifiedHermite96Mirrored(this, &mKeys[keyNum3 - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    u16 keyNum2 = mKeyNum;
    f32 startFrame = mStartFrame;
    H3dKeyUnifiedHermite96* lastKey = &mKeys[keyNum2 - 1];
    f32 frame2 = lastKey->mFrame;
    f32 value = lastKey->mValue;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 lastFrame = frame2 + startFrame;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[0] = value;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

bool H3dCurveHermite48::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat;
    u16 keyNum = mKeyNum;
    H3dKeyHermite48* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[keyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L65;
            }
            return cache->setHermite48(this, (H3dKeyHermite48*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L65:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setHermite48(this, (H3dKeyHermite48*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setHermite48Mirrored(this, (H3dKeyHermite48*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            keys = (H3dKeyHermite48*)mPreRepeat;
            if (loop + 1 != 0) goto L15;
        }
        return cache->setHermite48(this, keys, 0.0f, frame);
    }
    keys = (H3dKeyHermite48*)mPostRepeat;
L15:;
    if (keys) {
        if ((u32)(s32)keys != (u32)2 || (loop + 1 & 1) == 0) return cache->setHermite48(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        u16 keyNum3 = mKeyNum;
        return cache->setHermite48Mirrored(this, &mKeys[keyNum3 - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    u16 keyNum2 = mKeyNum;
    f32 valueScale = mValueScale;
    H3dKeyHermite48* lastKey = &mKeys[keyNum2 - 1];
    f32 rawValue = (f32)(u32)(lastKey->mValueLow + (lastKey->mValueHigh << 8));
    f32 lastFrame = (f32)(u32)lastKey->mFrame * mFrameScale + mStartFrame;
    f32 valueOffset = mValueOffset;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mCoefficients[0] = valueOffset + rawValue * valueScale;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

bool H3dCurveHermite64::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat;
    H3dKeyHermite64* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[mKeyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L61;
            }
            return cache->setHermite64(this, (H3dKeyHermite64*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L61:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setHermite64(this, (H3dKeyHermite64*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setHermite64Mirrored(this, (H3dKeyHermite64*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            keys = (H3dKeyHermite64*)mPreRepeat;
            if (loop + 1 != 0) goto L14;
        }
        return cache->setHermite64(this, keys, 0.0f, frame);
    }
    keys = (H3dKeyHermite64*)mPostRepeat;
L14:;
    if (keys) {
        if ((u32)(s32)keys != (u32)2 || (loop + 1 & 1) == 0) return cache->setHermite64(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        return cache->setHermite64Mirrored(this, &mKeys[mKeyNum - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    f32 valueScale = mValueScale;
    u32 frameAndValue = mKeys[mKeyNum - 1].mFrameAndValue;
    f32 lastFrame = (f32)(u32)(frameAndValue & 0xFFF) * mFrameScale + mStartFrame;
    f32 valueOffset = mValueOffset;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mCoefficients[0] = valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

// Goes on to the next pair of keys; false if the frame is not between them, either.
bool H3dCurveHermite128::advanceCache(AnimKeyCache* cache, f32 frame)
{
    H3dCurveRepeat postRepeat2;
    H3dCurveRepeat postRepeat;
    H3dKeyHermite128* keys = mKeys;
    void* key = cache->mKey;
    s32 loop = cache->mLoop;
    if ((s32)key != (s32)&keys[mKeyNum - 1] && (s32)key != (s32)keys) {
        if (loop <= 0) {
            if (loop < 0) {
                postRepeat = mPreRepeat;
                if (loop != 0) goto L56;
            }
            return cache->setHermite128(this, (H3dKeyHermite128*)key, 0.0f, frame);
        }
        postRepeat = mPostRepeat;
    L56:;
        if (postRepeat != cH3dCurveRepeat_Mirror || (loop & 1) == 0) return cache->setHermite128(this, (H3dKeyHermite128*)key, (mEndFrame - mStartFrame) * (f32)loop, frame);
        return cache->setHermite128Mirrored(this, (H3dKeyHermite128*)key, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
    }
    cache->mLoop = loop + 1;
    if (loop + 1 <= 0) {
        if (loop + 1 < 0) {
            postRepeat2 = mPreRepeat;
            if (loop + 1 != 0) goto L14;
        }
        return cache->setHermite128(this, keys, 0.0f, frame);
    }
    postRepeat2 = mPostRepeat;
L14:;
    if (postRepeat2 != cH3dCurveRepeat_Clamp) {
        if (postRepeat2 != cH3dCurveRepeat_Mirror || (loop + 1 & 1) == 0) return cache->setHermite128(this, mKeys, (mEndFrame - mStartFrame) * (f32)(loop + 1), frame);
        return cache->setHermite128Mirrored(this, &mKeys[mKeyNum - 1], (mEndFrame - mStartFrame) * (f32)(loop + 2), frame);
    }
    f32 startFrame = mStartFrame;
    H3dKeyHermite128* lastKey = &mKeys[mKeyNum - 1];
    f32 frame2 = lastKey->mFrame;
    f32 value = lastKey->mValue;
    cache->mKey = NULL;
    cache->mLoop = 1;
    f32 lastFrame = frame2 + startFrame;
    f32 endFrame = mEndFrame;
    if (!(endFrame >= lastFrame)) lastFrame = endFrame;
    cache->mStartFrame = lastFrame;
    cache->mEndFrame = 3.40282347e38f;
    cache->mCoefficients[0] = value;
    cache->mCoefficients[1] = 0.0f;
    cache->mCoefficients[2] = 0.0f;
    cache->mCoefficients[3] = 0.0f;
    return true;
}

f32 H3dCurveStepLinear32::evaluateStep(f32 frame)
{
    s32 previousFrame;
    s32 nextFrame;
    H3dKeyStepLinear32* key = mKeys;
    H3dKeyStepLinear32* firstKey = key;
    s32 rawFrame = toUInt(frame / mFrameScale);
    if ((key->mFrameAndValue & 0xFFF) <= (u32)rawFrame) {
        u16 keyNum = mKeyNum;
        key = &firstKey[keyNum - 1];
        if ((u32)rawFrame < (key->mFrameAndValue & 0xFFF)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if ((u32)rawFrame >= (key->mFrameAndValue & 0xFFF)) {
                do {
                    nextFrame = field<s32>(key, 0x4);
                    key = (H3dKeyStepLinear32*)((u8*)key + 0x4);
                } while ((u32)rawFrame >= (u32)(nextFrame & 0xFFF));
                key = (H3dKeyStepLinear32*)((u8*)key + -0x4);
            } else {
                do {
                    previousFrame = field<s32>(key, -0x4);
                    key = (H3dKeyStepLinear32*)((u8*)key + -0x4);
                } while ((u32)(previousFrame & 0xFFF) > (u32)rawFrame);
            }
        }
    }
    return mValueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * mValueScale;
}

f32 H3dCurveStepLinear64::evaluateStep(f32 frame)
{
    H3dKeyStepLinear64* key = mKeys;
    H3dKeyStepLinear64* firstKey = key;
    if (!(key->mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = &firstKey[keyNum - 1];
        if (!(key->mFrame <= frame)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyStepLinear64*)((u8*)key + 0x8);
                } while (key->mFrame <= frame);
                key = (H3dKeyStepLinear64*)((u8*)key + -0x8);
            } else {
                do {
                    key = (H3dKeyStepLinear64*)((u8*)key + -0x8);
                } while (key->mFrame > frame);
            }
        }
    }
    return key->mValue;
}

f32 H3dCurveUnifiedHermite32::evaluateStep(f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    H3dKeyUnifiedHermite32* key = mKeys;
    H3dKeyUnifiedHermite32* firstKey = key;
    s32 rawFrame = toUInt(frame / mFrameScale);
    if (key->mFrame <= (u32)rawFrame) {
        u16 keyNum = mKeyNum;
        key = &firstKey[keyNum - 1];
        if ((u32)rawFrame < key->mFrame) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if ((u32)rawFrame >= key->mFrame) {
                do {
                    nextFrame = field<u8>(key, 0x4);
                    key = (H3dKeyUnifiedHermite32*)((u8*)key + 0x4);
                } while ((u32)rawFrame >= nextFrame);
                key = (H3dKeyUnifiedHermite32*)((u8*)key + -0x4);
            } else {
                do {
                    previousFrame = field<u8>(key, -0x4);
                    key = (H3dKeyUnifiedHermite32*)((u8*)key + -0x4);
                } while (previousFrame > (u32)rawFrame);
            }
        }
    }
    return mValueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * mValueScale;
}

f32 H3dCurveUnifiedHermite48::evaluateStep(f32 frame)
{
    H3dKeyUnifiedHermite48* key = findKey(frame);
    return mValueOffset + (f32)(u32)key->mValue * mValueScale;
}

f32 H3dCurveUnifiedHermite96::evaluateStep(f32 frame)
{
    H3dKeyUnifiedHermite96* key = mKeys;
    H3dKeyUnifiedHermite96* firstKey = key;
    if (!(key->mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = &firstKey[keyNum - 1];
        if (!(key->mFrame <= frame)) {
            s32 guess = toUInt(mInvDuration * ((f32)(keyNum - 1) * frame));
            key = &firstKey[guess];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyUnifiedHermite96*)((u8*)key + 0xC);
                } while (key->mFrame <= frame);
                key = (H3dKeyUnifiedHermite96*)((u8*)key + -0xC);
            } else {
                do {
                    key = (H3dKeyUnifiedHermite96*)((u8*)key + -0xC);
                } while (key->mFrame > frame);
            }
        }
    }
    return key->mValue;
}

f32 H3dCurveHermite48::evaluateStep(f32 frame)
{
    H3dKeyHermite48* key = findKey(frame);
    return mValueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * mValueScale;
}

f32 H3dCurveHermite64::evaluateStep(f32 frame)
{
    H3dKeyHermite64* key = findKey(frame);
    return mValueOffset + (f32)(u32)(key->mFrameAndValue >> 0xC) * mValueScale;
}

f32 H3dCurveHermite128::evaluateStep(f32 frame)
{
    H3dKeyHermite128* key = mKeys;
    H3dKeyHermite128* firstKey = key;
    if (!(key->mFrame > frame)) {
        u16 keyNum = mKeyNum;
        key = &firstKey[keyNum - 1];
        if (!(key->mFrame <= frame)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyHermite128*)((u8*)key + 0x10);
                } while (key->mFrame <= frame);
                key = (H3dKeyHermite128*)((u8*)key + -0x10);
            } else {
                do {
                    key = (H3dKeyHermite128*)((u8*)key + -0x10);
                } while (key->mFrame > frame);
            }
        }
    }
    return key->mValue;
}

f32 H3dCurveStepLinear32::evaluateLinear(f32 frame)
{
    s32 previousFrame;
    s32 nextFrame;
    f32 frameScale = mFrameScale;
    H3dKeyStepLinear32* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyStepLinear32* firstKey = key;
    H3dKeyStepLinear32* lastKey = &key[keyNum - 1];
    s32 rawFrame = toUInt(frame / frameScale);
    if ((key->mFrameAndValue & 0xFFF) <= (u32)rawFrame) {
        key = lastKey;
        if ((u32)rawFrame < (lastKey->mFrameAndValue & 0xFFF)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if ((u32)rawFrame >= (key->mFrameAndValue & 0xFFF)) {
                do {
                    nextFrame = field<s32>(key, 0x4);
                    key = (H3dKeyStepLinear32*)((u8*)key + 0x4);
                } while ((u32)rawFrame >= (u32)(nextFrame & 0xFFF));
                key = (H3dKeyStepLinear32*)((u8*)key + -0x4);
            } else {
                do {
                    previousFrame = field<s32>(key, -0x4);
                    key = (H3dKeyStepLinear32*)((u8*)key + -0x4);
                } while ((u32)rawFrame < (u32)(previousFrame & 0xFFF));
            }
        }
    }
    u32 frameAndValue = key->mFrameAndValue;
    f32 keyFrame = (f32)(u32)(frameAndValue & 0xFFF) * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(frameAndValue >> 0xC) * mValueScale;
    s32 nextFrameAndValue = field<s32>(key, 0x4);
    f32 valueScale = mValueScale;
    f32 ratio = (frame - keyFrame) / ((f32)(u32)(nextFrameAndValue & 0xFFF) * frameScale - keyFrame);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale) * (1.0f - ratio) + (valueOffset + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale) * ratio;
}

f32 H3dCurveStepLinear64::evaluateLinear(f32 frame)
{
    f32 value;
    H3dKeyStepLinear64* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyStepLinear64* firstKey = key;
    H3dKeyStepLinear64* lastKey = &key[keyNum - 1];
    if (!(key->mFrame > frame)) {
        key = lastKey;
        if (!(lastKey->mFrame <= frame)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyStepLinear64*)((u8*)key + 0x8);
                } while (key->mFrame <= frame);
                key = (H3dKeyStepLinear64*)((u8*)key + -0x8);
            } else {
                do {
                    key = (H3dKeyStepLinear64*)((u8*)key + -0x8);
                } while (key->mFrame > frame);
            }
        }
    }
    f32 frame2 = key->mFrame;
    if (frame2 == frame || key == lastKey) {
        value = key->mValue;
    } else {
        f32 ratio = (frame - frame2) / (field<f32>(key, 0x8) - frame2);
        value = key->mValue * (1.0f - ratio) + field<f32>(key, 0xC) * ratio;
    }
    return value;
}

f32 H3dCurveUnifiedHermite32::evaluateLinear(f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    f32 frameScale = mFrameScale;
    H3dKeyUnifiedHermite32* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite32* firstKey = key;
    H3dKeyUnifiedHermite32* lastKey = &key[keyNum - 1];
    s32 rawFrame = toUInt(frame / frameScale);
    if (key->mFrame <= (u32)rawFrame) {
        key = lastKey;
        if ((u32)rawFrame < lastKey->mFrame) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if ((u32)rawFrame >= key->mFrame) {
                do {
                    nextFrame = field<u8>(key, 0x4);
                    key = (H3dKeyUnifiedHermite32*)((u8*)key + 0x4);
                } while ((u32)rawFrame >= nextFrame);
                key = (H3dKeyUnifiedHermite32*)((u8*)key + -0x4);
            } else {
                do {
                    previousFrame = field<u8>(key, -0x4);
                    key = (H3dKeyUnifiedHermite32*)((u8*)key + -0x4);
                } while ((u32)rawFrame < previousFrame);
            }
        }
    }
    f32 keyFrame = (f32)(u32)key->mFrame * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * mValueScale;
    f32 valueScale = mValueScale;
    f32 ratio = (frame - keyFrame) / ((f32)(u32)field<u8>(key, 0x4) * frameScale - keyFrame);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * valueScale) * (1.0f - ratio) + (valueOffset + (f32)(u32)(field<u8>(key, 0x5) + ((field<u8>(key, 0x6) & 0xF) << 8)) * valueScale) * ratio;
}

f32 H3dCurveUnifiedHermite48::evaluateLinear(f32 frame)
{
    H3dKeyUnifiedHermite48* key = findKey(frame);
    u16 keyNum = mKeyNum;
    f32 frameScale = mFrameScale;
    H3dKeyUnifiedHermite48* lastKey = &mKeys[keyNum - 1];
    f32 keyFrame = (f32)(u32)key->mFrame * 0.03125f * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)key->mValue * mValueScale;
    f32 valueScale = mValueScale;
    f32 ratio = (frame - keyFrame) / ((f32)(u32)field<u16>(key, 0x6) * 0.03125f * frameScale - keyFrame);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)key->mValue * valueScale) * (1.0f - ratio) + (valueOffset + (f32)(u32)field<u16>(key, 0x8) * valueScale) * ratio;
}

f32 H3dCurveUnifiedHermite96::evaluateLinear(f32 frame)
{
    f32 value;
    H3dKeyUnifiedHermite96* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite96* firstKey = key;
    H3dKeyUnifiedHermite96* lastKey = &key[keyNum - 1];
    if (!(key->mFrame > frame)) {
        key = lastKey;
        if (!(lastKey->mFrame <= frame)) {
            s32 guess = toUInt(mInvDuration * ((f32)(keyNum - 1) * frame));
            key = &firstKey[guess];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyUnifiedHermite96*)((u8*)key + 0xC);
                } while (key->mFrame <= frame);
                key = (H3dKeyUnifiedHermite96*)((u8*)key + -0xC);
            } else {
                do {
                    key = (H3dKeyUnifiedHermite96*)((u8*)key + -0xC);
                } while (key->mFrame > frame);
            }
        }
    }
    f32 frame2 = key->mFrame;
    if (frame2 == frame || key == lastKey) {
        value = key->mValue;
    } else {
        f32 ratio = (frame - frame2) / (field<f32>(key, 0xC) - frame2);
        value = key->mValue * (1.0f - ratio) + field<f32>(key, 0x10) * ratio;
    }
    return value;
}

f32 H3dCurveHermite48::evaluateLinear(f32 frame)
{
    H3dKeyHermite48* key = findKey(frame);
    u16 keyNum = mKeyNum;
    f32 frameScale = mFrameScale;
    H3dKeyHermite48* lastKey = &mKeys[keyNum - 1];
    f32 keyFrame = (f32)(u32)key->mFrame * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * mValueScale;
    f32 valueScale = mValueScale;
    f32 ratio = (frame - keyFrame) / ((f32)(u32)field<u8>(key, 0x6) * frameScale - keyFrame);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * valueScale) * (1.0f - ratio) + (valueOffset + (f32)(u32)(field<u8>(key, 0x7) + (field<u8>(key, 0x8) << 8)) * valueScale) * ratio;
}

f32 H3dCurveHermite64::evaluateLinear(f32 frame)
{
    H3dKeyHermite64* key = findKey(frame);
    f32 frameScale = mFrameScale;
    H3dKeyHermite64* lastKey = &mKeys[mKeyNum - 1];
    u32 frameAndValue = key->mFrameAndValue;
    f32 keyFrame = (f32)(u32)(frameAndValue & (u32)-8 >> 0x14) * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(frameAndValue >> 0xC) * mValueScale;
    s32 nextFrameAndValue = field<s32>(key, 0x8);
    f32 valueScale = mValueScale;
    f32 ratio = (frame - keyFrame) / ((f32)(u32)(nextFrameAndValue & 0xFFF) * frameScale - keyFrame);
    f32 valueOffset = mValueOffset;
    return (valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale) * (1.0f - ratio) + (valueOffset + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale) * ratio;
}

f32 H3dCurveHermite128::evaluateLinear(f32 frame)
{
    f32 value;
    H3dKeyHermite128* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyHermite128* firstKey = key;
    H3dKeyHermite128* lastKey = &key[keyNum - 1];
    if (!(key->mFrame > frame)) {
        key = lastKey;
        if (!(lastKey->mFrame <= frame)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyHermite128*)((u8*)key + 0x10);
                } while (key->mFrame <= frame);
                key = (H3dKeyHermite128*)((u8*)key + -0x10);
            } else {
                do {
                    key = (H3dKeyHermite128*)((u8*)key + -0x10);
                } while (key->mFrame > frame);
            }
        }
    }
    f32 frame2 = key->mFrame;
    if (frame2 == frame || key == lastKey) {
        value = key->mValue;
    } else {
        f32 ratio = (frame - frame2) / (field<f32>(key, 0x10) - frame2);
        value = key->mValue * (1.0f - ratio) + field<f32>(key, 0x14) * ratio;
    }
    return value;
}

f32 H3dCurveUnifiedHermite32::evaluateHermite(f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    f32 frameScale = mFrameScale;
    H3dKeyUnifiedHermite32* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite32* firstKey = key;
    H3dKeyUnifiedHermite32* lastKey = &key[keyNum - 1];
    s32 rawFrame = toUInt(frame / frameScale);
    if (key->mFrame <= (u32)rawFrame) {
        key = lastKey;
        if ((u32)rawFrame < lastKey->mFrame) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if ((u32)rawFrame >= key->mFrame) {
                do {
                    nextFrame = field<u8>(key, 0x4);
                    key = (H3dKeyUnifiedHermite32*)((u8*)key + 0x4);
                } while ((u32)rawFrame >= nextFrame);
                key = (H3dKeyUnifiedHermite32*)((u8*)key + -0x4);
            } else {
                do {
                    previousFrame = field<u8>(key, -0x4);
                    key = (H3dKeyUnifiedHermite32*)((u8*)key + -0x4);
                } while ((u32)rawFrame < previousFrame);
            }
        }
    }
    f32 keyFrame = (f32)(u32)key->mFrame * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(key->mValueLow + ((key->mValueHighSlopeLow & 0xF) << 8)) * mValueScale;
    u8 valueHighSlopeLow = key->mValueHighSlopeLow;
    f32 valueScale = mValueScale;
    f32 valueOffset = mValueOffset;
    u8 nextValueHighSlopeLow = field<u8>(key, 0x6);
    return hermiteOverFrames(valueOffset + (f32)(u32)(key->mValueLow + ((valueHighSlopeLow & 0xF) << 8)) * valueScale, (f32)(s32)((key->mSlopeHigh << 4) + (valueHighSlopeLow >> 4)) * 0.03125f, valueOffset + (f32)(u32)(field<u8>(key, 0x5) + ((nextValueHighSlopeLow & 0xF) << 8)) * valueScale, (f32)(s32)((field<s8>(key, 0x7) << 4) + (nextValueHighSlopeLow >> 4)) * 0.03125f, frame - keyFrame, (f32)(u32)field<u8>(key, 0x4) * frameScale - keyFrame);
}

f32 H3dCurveUnifiedHermite48::evaluateHermite(f32 frame)
{
    H3dKeyUnifiedHermite48* key = findKey(frame);
    u16 keyNum = mKeyNum;
    f32 frameScale = mFrameScale;
    H3dKeyUnifiedHermite48* lastKey = &mKeys[keyNum - 1];
    f32 keyFrame = (f32)(u32)key->mFrame * 0.03125f * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)key->mValue * mValueScale;
    f32 valueScale = mValueScale;
    f32 valueOffset = mValueOffset;
    return hermiteOverFrames(valueOffset + (f32)(u32)key->mValue * valueScale, (f32)key->mSlope * 0.00390625f, valueOffset + (f32)(u32)field<u16>(key, 0x8) * valueScale, (f32)field<s16>(key, 0xA) * 0.00390625f, frame - keyFrame, (f32)(u32)field<u16>(key, 0x6) * 0.03125f * frameScale - keyFrame);
}

f32 H3dCurveUnifiedHermite96::evaluateHermite(f32 frame)
{
    H3dKeyUnifiedHermite96* firstKey;
    f32 value;
    H3dKeyUnifiedHermite96* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyUnifiedHermite96* lastKey = &key[keyNum - 1];
    if (key->mFrame > frame) {
        firstKey = key;
    } else {
        firstKey = lastKey;
        if (!(lastKey->mFrame <= frame)) {
            s32 guess = toUInt(mInvDuration * ((f32)(keyNum - 1) * frame));
            firstKey = &key[guess];
            if (!(firstKey->mFrame > frame)) {
                do {
                    firstKey = (H3dKeyUnifiedHermite96*)((u8*)firstKey + 0xC);
                } while (firstKey->mFrame <= frame);
                firstKey = (H3dKeyUnifiedHermite96*)((u8*)firstKey + -0xC);
            } else {
                do {
                    firstKey = (H3dKeyUnifiedHermite96*)((u8*)firstKey + -0xC);
                } while (firstKey->mFrame > frame);
            }
        }
    }
    f32 frame2 = firstKey->mFrame;
    if (frame2 == frame || firstKey == lastKey) {
        value = firstKey->mValue;
    } else {
        value = hermiteOverFrames(firstKey->mValue, firstKey->mSlope, field<f32>(firstKey, 0x10), field<f32>(firstKey, 0x14), frame - frame2, field<f32>(firstKey, 0xC) - frame2);
    }
    return value;
}

f32 H3dCurveHermite48::evaluateHermite(f32 frame)
{
    H3dKeyHermite48* key = findKey(frame);
    u16 keyNum = mKeyNum;
    f32 frameScale = mFrameScale;
    H3dKeyHermite48* lastKey = &mKeys[keyNum - 1];
    f32 keyFrame = (f32)(u32)key->mFrame * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * mValueScale;
    f32 valueScale = mValueScale;
    f32 valueOffset = mValueOffset;
    return hermiteOverFrames(valueOffset + (f32)(u32)(key->mValueLow + (key->mValueHigh << 8)) * valueScale, (f32)(s32)((key->mOutSlopeHigh << 4) + (key->mInSlopeHighOutSlopeLow >> 4)) * 0.03125f, valueOffset + (f32)(u32)(field<u8>(key, 0x7) + (field<u8>(key, 0x8) << 8)) * valueScale, (f32)(field<u8>(key, 0x9) + ((s8)(field<u8>(key, 0xA) << 4) << 4)) * 0.03125f, frame - keyFrame, (f32)(u32)field<u8>(key, 0x6) * frameScale - keyFrame);
}

f32 H3dCurveHermite64::evaluateHermite(f32 frame)
{
    H3dKeyHermite64* key = findKey(frame);
    f32 frameScale = mFrameScale;
    u32 frameAndValue = key->mFrameAndValue;
    H3dKeyHermite64* lastKey = &mKeys[mKeyNum - 1];
    f32 keyFrame = (f32)(u32)(frameAndValue & 0xFFF) * frameScale;
    if (keyFrame == frame || key == lastKey) return mValueOffset + (f32)(u32)(frameAndValue >> 0xC) * mValueScale;
    s32 nextFrameAndValue = field<s32>(key, 0x8);
    f32 valueScale = mValueScale;
    f32 valueOffset = mValueOffset;
    return hermiteOverFrames(valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale, (f32)key->mOutSlope * 0.00390625f, valueOffset + (f32)(u32)((u32)nextFrameAndValue >> 0xC) * valueScale, (f32)field<s16>(key, 0xC) * 0.00390625f, frame - keyFrame, (f32)(u32)(nextFrameAndValue & 0xFFF) * frameScale - keyFrame);
}

f32 H3dCurveHermite128::evaluateHermite(f32 frame)
{
    f32 value;
    H3dKeyHermite128* key = mKeys;
    u16 keyNum = mKeyNum;
    H3dKeyHermite128* firstKey = key;
    H3dKeyHermite128* lastKey = &key[keyNum - 1];
    if (!(key->mFrame > frame)) {
        key = lastKey;
        if (!(lastKey->mFrame <= frame)) {
            key = &firstKey[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
            if (!(key->mFrame > frame)) {
                do {
                    key = (H3dKeyHermite128*)((u8*)key + 0x10);
                } while (key->mFrame <= frame);
                key = (H3dKeyHermite128*)((u8*)key + -0x10);
            } else {
                do {
                    key = (H3dKeyHermite128*)((u8*)key + -0x10);
                } while (key->mFrame > frame);
            }
        }
    }
    f32 frame2 = key->mFrame;
    if (frame2 == frame || key == lastKey) {
        value = key->mValue;
    } else {
        value = hermiteOverFrames(key->mValue, key->mOutSlope, field<f32>(key, 0x14), field<f32>(key, 0x18), frame - frame2, field<f32>(key, 0x10) - frame2);
    }
    return value;
}
