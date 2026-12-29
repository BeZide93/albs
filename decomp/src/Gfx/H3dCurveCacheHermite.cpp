#include "Gfx/H3dCurveCacheHermite.hpp"

#include "Gfx/H3dCurveEvaluate.hpp"
#include "Gfx/H3dCurveInterpolation.hpp"
#include "Gfx/H3dCurveRepeat.hpp"
#include "Math/FloatFunctions.hpp"
#include "Raw.hpp"
#include "Types.hpp"

H3dKeyHermite48* H3dCurveHermite48::findKey(f32 frame)
{
    H3dKeyHermite48* foundKey;
    u8 previousFrame;
    u8 nextFrame;
    H3dKeyHermite48* keys = mKeys;
    s32 rawFrame = toUInt(frame / mFrameScale);
    if (keys->mFrame > (u32)rawFrame) return keys;
    u16 keyNum = mKeyNum;
    H3dKeyHermite48* lastKey = &keys[keyNum - 1];
    if ((u32)rawFrame >= lastKey->mFrame) {
        foundKey = lastKey;
    } else {
        s32 guess = toUInt(mInvDuration * ((f32)(keyNum - 1) * frame));
        foundKey = &keys[guess];
        if ((u32)rawFrame >= foundKey->mFrame) {
            do {
                nextFrame = field<u8>(foundKey, 0x6);
                foundKey = (H3dKeyHermite48*)((u8*)foundKey + 0x6);
            } while (nextFrame <= (u32)rawFrame);
            return (H3dKeyHermite48*)((u8*)foundKey + -0x6);
        }
        do {
            previousFrame = field<u8>(foundKey, -0x6);
            foundKey = (H3dKeyHermite48*)((u8*)foundKey + -0x6);
        } while (previousFrame > (u32)rawFrame);
    }
    return foundKey;
}

void H3dCurveHermite48::fillCache(AnimKeyCache* cache, f32 frame)
{
    u8 previousFrame;
    u8 nextFrame;
    u8 previousFrame2;
    u8 nextFrame2;
    f32 localFrame = frame;
    s32 isMirrored = 0;
    f32 frameScale = mFrameScale;
    u16 keyNum = mKeyNum;
    H3dKeyHermite48* keys = mKeys;
    f32 loopOffset = 0.0f;
    H3dKeyHermite48* lastKey = &keys[keyNum - 1];
    s32 rawFrame = toUInt(localFrame / frameScale);
    if (!(localFrame < 0.0f) && lastKey->mFrame > (u32)rawFrame) {
        cache->mLoop = 0;
    } else {
        H3dCurveRepeat repeat = localFrame < 0.0f ? mPreRepeat : mPostRepeat;
        if (repeat == cH3dCurveRepeat_Clamp) {
            if (localFrame < 0.0f) {
                f32 valueScale2 = mValueScale;
                f32 valueOffset2 = mValueOffset;
                s32 rawValue = keys->mValueLow + (keys->mValueHigh << 8);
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
            f32 rawValue2 = (f32)(u32)(lastKey->mValueLow + (lastKey->mValueHigh << 8));
            f32 lastFrame = (f32)(u32)lastKey->mFrame * frameScale + mStartFrame;
            f32 valueOffset = mValueOffset;
            cache->mLoop = 1;
            cache->mKey = NULL;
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
        rawFrame = toUInt(localFrame / mFrameScale);
    }
    void* key = cache->mKey;
    if (!key) {
        s32 guess = toUInt(mInvDuration * ((f32)(mKeyNum - 1) * localFrame));
        key = &mKeys[guess];
    }
    u8 keyFrame = field<u8>(key, 0x0);
    if (isMirrored == 0) {
        if (keyFrame <= (u32)rawFrame) {
            do {
                nextFrame2 = field<u8>(key, 0x6);
                key = (u8*)key + 0x6;
            } while (nextFrame2 <= (u32)rawFrame);
            key = (u8*)key + -0x6;
        } else {
            do {
                previousFrame2 = field<u8>(key, -0x6);
                key = (u8*)key + -0x6;
            } while (previousFrame2 > (u32)rawFrame);
        }
        f32 frameScale2 = mFrameScale;
        f32 startFrame2 = mStartFrame;
        s32 nextKey = (s32)((u8*)key + 0x6);
        u8 keyFrame2 = field<u8>(key, 0x0);
        u8 nextKeyFrame = field<u8>(key, 0x6);
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        f32 pairStart = (f32)(u32)keyFrame2 * frameScale2 + loopOffset + startFrame2;
        f32 pairEnd = (f32)(u32)nextKeyFrame * frameScale2 + loopOffset + startFrame2;
        if (interpolation == cH3dCurveInterpolation_Step) {
            cache->mCoefficients[0] = mValueOffset + (f32)(u32)(field<u8>(key, 0x1) + (field<u8>(key, 0x2) << 8)) * mValueScale;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset3 = mValueOffset;
            f32 valueScale3 = mValueScale;
            f32 value = valueOffset3 + (f32)(u32)(field<u8>(key, 0x1) + (field<u8>(key, 0x2) << 8)) * valueScale3;
            cache->mCoefficients[1] = (valueOffset3 + (f32)(u32)(field<u8>(nextKey, 0x1) + (field<u8>(nextKey, 0x2) << 8)) * valueScale3 - value) / (pairEnd - pairStart);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = value;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset4 = mValueOffset;
            f32 valueScale4 = mValueScale;
            u8 nextInSlopeLow = field<u8>(nextKey, 0x3);
            f32 value2 = valueOffset4 + (f32)(u32)(field<u8>(key, 0x1) + (field<u8>(key, 0x2) << 8)) * valueScale4;
            f32 nextRawValue = (f32)(u32)(field<u8>(nextKey, 0x1) + (field<u8>(nextKey, 0x2) << 8));
            s32 rawSlope = (field<s8>(key, 0x5) << 4) + (field<u8>(key, 0x4) >> 4);
            s32 nextInSlopeHigh = (s8)(field<u8>(nextKey, 0x4) << 4);
            cache->mCoefficients[0] = value2;
            f32 valueDiff = value2 - (valueOffset4 + nextRawValue * valueScale4);
            f32 nextSlope = (f32)(nextInSlopeLow + (nextInSlopeHigh << 4)) * 0.03125f;
            f32 slope = (f32)rawSlope * 0.03125f;
            cache->mCoefficients[1] = slope;
            f32 invLength = 1.0f / (pairEnd - pairStart);
            cache->mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            cache->mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
        }
    } else {
        if (keyFrame < (u32)rawFrame) {
            do {
                nextFrame = field<u8>(key, 0x6);
                key = (u8*)key + 0x6;
            } while (nextFrame < (u32)rawFrame);
        } else {
            do {
                previousFrame = field<u8>(key, -0x6);
                key = (u8*)key + -0x6;
            } while (previousFrame >= (u32)rawFrame);
            key = (u8*)key + 0x6;
        }
        f32 frameScale3 = mFrameScale;
        s32 nextKey2 = (s32)((u8*)key + -0x6);
        f32 nextKeyFrame2 = (f32)(u32)field<u8>(key, -0x6);
        f32 keyFrame3 = (f32)(u32)field<u8>(key, 0x0) * frameScale3;
        f32 startFrame3 = mStartFrame;
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart2 = startFrame3 - keyFrame3 + loopOffset;
        f32 pairEnd2 = startFrame3 - nextKeyFrame2 * frameScale3 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            u8 valueLow = field<u8>(key, 0x1);
            u8 valueHigh = field<u8>(key, 0x2);
            f32 valueScale5 = mValueScale;
            f32 valueOffset5 = mValueOffset;
            cache->mStartFrame = pairStart2;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = valueOffset5 + (f32)(u32)(valueLow + (valueHigh << 8)) * valueScale5;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 valueOffset6 = mValueOffset;
            f32 valueScale6 = mValueScale;
            s32 rawValue3 = field<u8>(key, 0x1) + (field<u8>(key, 0x2) << 8);
            u8 nextValueLow = field<u8>(nextKey2, 0x1);
            u8 nextValueHigh = field<u8>(nextKey2, 0x2);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            f32 value3 = valueOffset6 + (f32)(u32)rawValue3 * valueScale6;
            cache->mCoefficients[0] = value3;
            cache->mCoefficients[1] = (valueOffset6 + (f32)(u32)(nextValueLow + (nextValueHigh << 8)) * valueScale6 - value3) / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset7 = mValueOffset;
            f32 valueScale7 = mValueScale;
            u8 nextInSlopeHighOutSlopeLow = field<u8>(nextKey2, 0x4);
            u8 nextInSlopeLow2 = field<u8>(nextKey2, 0x3);
            f32 value4 = valueOffset7 + (f32)(u32)(field<u8>(key, 0x1) + (field<u8>(key, 0x2) << 8)) * valueScale7;
            s32 nextRawValue2 = field<u8>(nextKey2, 0x1) + (field<u8>(nextKey2, 0x2) << 8);
            s8 outSlopeHigh = field<s8>(key, 0x5);
            u8 inSlopeHighOutSlopeLow = field<u8>(key, 0x4);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value4;
            f32 valueDiff2 = value4 - (valueOffset7 + (f32)(u32)nextRawValue2 * valueScale7);
            f32 nextSlope2 = (f32)(nextInSlopeLow2 + ((s8)(nextInSlopeHighOutSlopeLow << 4) << 4)) * -0.03125f;
            f32 slope2 = (f32)(s32)((outSlopeHigh << 4) + (inSlopeHighOutSlopeLow >> 4)) * -0.03125f;
            cache->mCoefficients[1] = slope2;
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = ((pairEnd2 - pairStart2) * -2.0f * slope2 - valueDiff2 * 3.0f - (pairEnd2 - pairStart2) * nextSlope2) * (invLength2 * invLength2);
            cache->mCoefficients[3] = (valueDiff2 * 2.0f + (pairEnd2 - pairStart2) * slope2 + (pairEnd2 - pairStart2) * nextSlope2) * (invLength2 * invLength2 * invLength2);
        }
    }
}

H3dKeyHermite64* H3dCurveHermite64::findKey(f32 frame)
{
    H3dKeyHermite64* foundKey;
    s32 previousFrame;
    s32 nextFrame;
    H3dKeyHermite64* keys = mKeys;
    s32 rawFrame = toUInt(frame / mFrameScale);
    if ((keys->mFrameAndValue & 0xFFF) > (u32)rawFrame) return keys;
    u16 keyNum = mKeyNum;
    H3dKeyHermite64* lastKey = &keys[keyNum - 1];
    if ((u32)rawFrame >= (lastKey->mFrameAndValue & 0xFFF)) {
        foundKey = lastKey;
    } else {
        foundKey = &keys[toUInt(mInvDuration * ((f32)(keyNum - 1) * frame))];
        if ((u32)rawFrame >= (foundKey->mFrameAndValue & 0xFFF)) {
            do {
                nextFrame = field<s32>(foundKey, 0x8);
                foundKey = (H3dKeyHermite64*)((u8*)foundKey + 0x8);
            } while ((u32)(nextFrame & 0xFFF) <= (u32)rawFrame);
            return (H3dKeyHermite64*)((u8*)foundKey + -0x8);
        }
        do {
            previousFrame = field<s32>(foundKey, -0x8);
            foundKey = (H3dKeyHermite64*)((u8*)foundKey + -0x8);
        } while ((u32)(previousFrame & 0xFFF) > (u32)rawFrame);
    }
    return foundKey;
}

void H3dCurveHermite64::fillCache(AnimKeyCache* cache, f32 frame)
{
    s32 previousFrame;
    s32 nextFrame;
    s32 previousFrame2;
    s32 nextFrame2;
    f32 localFrame = frame;
    f32 frameScale = mFrameScale;
    H3dKeyHermite64* keys = mKeys;
    f32 loopOffset = 0.0f;
    s32 isMirrored = 0;
    H3dKeyHermite64* lastKey = &keys[mKeyNum - 1];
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
            if (!(endFrame >= lastFrame)) lastFrame = endFrame;
            cache->mStartFrame = lastFrame;
            cache->mCoefficients[0] = valueOffset + (f32)(u32)(frameAndValue >> 0xC) * valueScale;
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
    s32 keyFrame = field<s32>(key, 0x0) & 0xFFF;
    if (isMirrored == 0) {
        if ((u32)keyFrame <= (u32)rawFrame) {
            do {
                nextFrame2 = field<s32>(key, 0x8);
                key = (u8*)key + 0x8;
            } while ((u32)(nextFrame2 & 0xFFF) <= (u32)rawFrame);
            key = (u8*)key + -0x8;
        } else {
            do {
                previousFrame2 = field<s32>(key, -0x8);
                key = (u8*)key + -0x8;
            } while ((u32)(previousFrame2 & 0xFFF) > (u32)rawFrame);
        }
        f32 frameScale2 = mFrameScale;
        f32 startFrame2 = mStartFrame;
        s32 nextKey = (s32)((u8*)key + 0x8);
        s32 keyFrame2 = field<s32>(key, 0x0) & 0xFFF;
        s32 nextFrameAndValue = field<s32>(key, 0x8);
        cache->mKey = (void*)nextKey;
        H3dCurveInterpolation interpolation = mInterpolation;
        f32 pairStart = (f32)(u32)keyFrame2 * frameScale2 + loopOffset + startFrame2;
        f32 pairEnd = (f32)(u32)(nextFrameAndValue & 0xFFF) * frameScale2 + loopOffset + startFrame2;
        if (interpolation == cH3dCurveInterpolation_Step) {
            s32 frameAndValue2 = field<s32>(key, 0x0);
            f32 valueScale3 = mValueScale;
            f32 valueOffset3 = mValueOffset;
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            cache->mCoefficients[0] = valueOffset3 + (f32)(u32)((u32)frameAndValue2 >> 0xC) * valueScale3;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Linear) {
            f32 valueOffset4 = mValueOffset;
            f32 valueScale4 = mValueScale;
            s32 rawValue2 = (u32)field<s32>(key, 0x0) >> 0xC;
            s32 nextFrameAndValue2 = field<s32>(nextKey, 0x0);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            f32 value = valueOffset4 + (f32)(u32)rawValue2 * valueScale4;
            cache->mCoefficients[0] = value;
            cache->mCoefficients[1] = (valueOffset4 + (f32)(u32)((u32)nextFrameAndValue2 >> 0xC) * valueScale4 - value) / (pairEnd - pairStart);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset5 = mValueOffset;
            f32 valueScale5 = mValueScale;
            s16 rawSlope = field<s16>(key, 0x6);
            s32 rawValue3 = (u32)field<s32>(key, 0x0) >> 0xC;
            s32 nextFrameAndValue3 = field<s32>(nextKey, 0x0);
            s16 nextRawSlope = field<s16>(nextKey, 0x4);
            cache->mStartFrame = pairStart;
            cache->mEndFrame = pairEnd;
            f32 value2 = valueOffset5 + (f32)(u32)rawValue3 * valueScale5;
            cache->mCoefficients[0] = value2;
            f32 valueDiff = value2 - (valueOffset5 + (f32)(u32)((u32)nextFrameAndValue3 >> 0xC) * valueScale5);
            f32 invLength = 1.0f / (pairEnd - pairStart);
            f32 slope = (f32)rawSlope * 0.00390625f;
            f32 nextSlope = (f32)nextRawSlope * 0.00390625f;
            cache->mCoefficients[1] = slope;
            cache->mCoefficients[2] = ((pairEnd - pairStart) * -2.0f * slope - valueDiff * 3.0f - (pairEnd - pairStart) * nextSlope) * (invLength * invLength);
            cache->mCoefficients[3] = (valueDiff * 2.0f + (pairEnd - pairStart) * slope + (pairEnd - pairStart) * nextSlope) * (invLength * invLength * invLength);
        }
    } else {
        if ((u32)keyFrame < (u32)rawFrame) {
            do {
                nextFrame = field<s32>(key, 0x8);
                key = (u8*)key + 0x8;
            } while ((u32)(nextFrame & 0xFFF) < (u32)rawFrame);
        } else {
            do {
                previousFrame = field<s32>(key, -0x8);
                key = (u8*)key + -0x8;
            } while ((u32)(previousFrame & 0xFFF) >= (u32)rawFrame);
            key = (u8*)key + 0x8;
        }
        f32 frameScale3 = mFrameScale;
        f32 startFrame3 = mStartFrame;
        s32 nextKey2 = (s32)((u8*)key + -0x8);
        s32 keyFrame3 = field<s32>(key, 0x0) & 0xFFF;
        s32 nextFrameAndValue4 = field<s32>(key, -0x8);
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart2 = startFrame3 - (f32)(u32)keyFrame3 * frameScale3 + loopOffset;
        f32 pairEnd2 = startFrame3 - (f32)(u32)(nextFrameAndValue4 & 0xFFF) * frameScale3 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            s32 frameAndValue3 = field<s32>(key, 0x0);
            f32 valueScale6 = mValueScale;
            f32 valueOffset6 = mValueOffset;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = valueOffset6 + (f32)(u32)((u32)frameAndValue3 >> 0xC) * valueScale6;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 valueOffset7 = mValueOffset;
            f32 valueScale7 = mValueScale;
            f32 value3 = valueOffset7 + (f32)(u32)((u32)field<s32>(key, 0x0) >> 0xC) * valueScale7;
            f32 nextRawValue = (f32)(u32)((u32)field<s32>(nextKey2, 0x0) >> 0xC);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value3;
            cache->mCoefficients[1] = (valueOffset7 + nextRawValue * valueScale7 - value3) / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Hermite) {
            f32 valueOffset8 = mValueOffset;
            f32 valueScale8 = mValueScale;
            s16 rawSlope2 = field<s16>(key, 0x6);
            f32 nextRawSlope2 = (f32)field<s16>(nextKey2, 0x4);
            f32 value4 = valueOffset8 + (f32)(u32)((u32)field<s32>(key, 0x0) >> 0xC) * valueScale8;
            f32 nextRawValue2 = (f32)(u32)((u32)field<s32>(nextKey2, 0x0) >> 0xC);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value4;
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart2);
            f32 valueDiff2 = value4 - (valueOffset8 + nextRawValue2 * valueScale8);
            f32 slope2 = (f32)rawSlope2 * -0.00390625f;
            f32 nextSlope2 = nextRawSlope2 * -0.00390625f;
            cache->mCoefficients[1] = slope2;
            cache->mCoefficients[2] = ((pairEnd2 - pairStart2) * -2.0f * slope2 - valueDiff2 * 3.0f - (pairEnd2 - pairStart2) * nextSlope2) * (invLength2 * invLength2);
            cache->mCoefficients[3] = (valueDiff2 * 2.0f + (pairEnd2 - pairStart2) * slope2 + (pairEnd2 - pairStart2) * nextSlope2) * (invLength2 * invLength2 * invLength2);
        }
    }
}

// Looks for the keys around the frame and keeps their polynomial in the cache.
void H3dCurveHermite128::fillCache(AnimKeyCache* cache, f32 frame)
{
    f32 localFrame = frame;
    H3dKeyHermite128* keys = mKeys;
    f32 loopOffset = 0.0f;
    H3dKeyHermite128* lastKey = &keys[mKeyNum - 1];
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
                key = (u8*)key + 0x10;
            } while (field<f32>(key, 0x0) <= localFrame);
            key = (u8*)key + -0x10;
        } else {
            do {
                key = (u8*)key + -0x10;
            } while (field<f32>(key, 0x0) > localFrame);
        }
        f32 startFrame2 = mStartFrame;
        s32 nextKey = (s32)((u8*)key + 0x10);
        f32 keyFrame2 = field<f32>(key, 0x0) + startFrame2;
        f32 nextKeyFrame = field<f32>(key, 0x10) + startFrame2;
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
            f32 slope = field<f32>(key, 0xC);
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
                key = (u8*)key + 0x10;
            } while (field<f32>(key, 0x0) < localFrame);
        } else {
            do {
                key = (u8*)key + -0x10;
            } while (field<f32>(key, 0x0) >= localFrame);
            key = (u8*)key + 0x10;
        }
        void* foundKey = key;
        f32 keyFrame3 = field<f32>(key, 0x0);
        s32 nextKey2 = (s32)((u8*)key + -0x10);
        f32 startFrame3 = mStartFrame;
        f32 nextKeyFrame2 = field<f32>(nextKey2, 0x0);
        cache->mKey = (void*)nextKey2;
        H3dCurveInterpolation interpolation2 = mInterpolation;
        f32 pairStart2 = startFrame3 - keyFrame3 + loopOffset;
        f32 pairEnd2 = startFrame3 - nextKeyFrame2 + loopOffset;
        if (interpolation2 == cH3dCurveInterpolation_Step) {
            f32 value6 = field<f32>(foundKey, 0x4);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value6;
            cache->mCoefficients[1] = 0.0f;
            cache->mCoefficients[2] = 0.0f;
            cache->mCoefficients[3] = 0.0f;
            return;
        }
        if (interpolation2 == cH3dCurveInterpolation_Linear) {
            f32 value7 = field<f32>(foundKey, 0x4);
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
            f32 slope2 = field<f32>(foundKey, 0xC);
            f32 nextSlope2 = field<f32>(nextKey2, 0x8);
            f32 value8 = field<f32>(foundKey, 0x4);
            f32 nextValue4 = field<f32>(nextKey2, 0x4);
            cache->mStartFrame = pairStart2;
            cache->mEndFrame = pairEnd2;
            cache->mCoefficients[0] = value8;
            cache->mCoefficients[1] = -slope2;
            f32 invLength2 = 1.0f / (pairEnd2 - pairStart2);
            cache->mCoefficients[2] = ((pairEnd2 - pairStart2) * -2.0f * -slope2 - (value8 - nextValue4) * 3.0f - (pairEnd2 - pairStart2) * -nextSlope2) * (invLength2 * invLength2);
            cache->mCoefficients[3] = ((value8 - nextValue4) * 2.0f + (pairEnd2 - pairStart2) * -slope2 + (pairEnd2 - pairStart2) * -nextSlope2) * (invLength2 * invLength2 * invLength2);
        }
    }
}
