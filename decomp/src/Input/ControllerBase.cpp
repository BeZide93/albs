#include "Input/ControllerBaseParts.hpp"

#include "Input/ControllerBase.hpp"
#include "Math/AngleTables.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void sead::ControllerBase::setIdleBase()
{
    mPadHold = 0;
    mPadTrig = 0;
    mPadRelease = 0;
    mPadRepeat = 0;
    mPointerFlag = 0;
    s32 padBitNum = mPadBitNum;
    if (padBitNum > 0) {
        s32 framesCleared = padBitNum & 1;
        s32 index = 0;
        if (framesCleared == 1) {
            index = 1;
            mPadHoldFrames[0] = 0;
        }
        if (padBitNum > framesCleared) {
            do {
                mPadHoldFrames[index] = 0;
                framesCleared += 2;
                mPadHoldFrames[index + 1] = 0;
                index += 2;
            } while (mPadBitNum > framesCleared);
        }
    }
    mPointer.x = sIdlePointer.x;
    mPointer.y = sIdlePointer.y;
    mPointerInt[0] = sIdlePointerInt[0];
    mPointerInt[1] = sIdlePointerInt[1];
    mLeftStick.x = 0.0f;
    mLeftStick.y = 0.0f;
    mRightStick.x = 0.0f;
    mRightStick.y = 0.0f;
    mLeftAnalogTrigger = 0.0f;
    mRightAnalogTrigger = 0.0f;
}

void sead::ControllerBase::setPadRepeat(u32 mask, u8 delay, u8 interval)
{
    s32 padBitNum = mPadBitNum;
    if (padBitNum > 0) {
        s32 i = 0;
        do {
            if ((s32)(mask & lsl(1, i)) != 0) {
                mRepeatDelays[i] = delay;
                mRepeatIntervals[i] = interval;
            }
            padBitNum--;
            i++;
        } while (padBitNum != 0);
    }
}

u32 sead::ControllerBase::createStickCrossMask(u32 prevHold, sead::Vector2f* stick, s32 startBit, f32 thresholdHold, f32 thresholdRelease)
{
    s32 mask;
    s32 angle;
    f32 x = stick->x;
    f32 y = stick->y;
    f32 length = __builtin_sqrtf(x * x + y * y);
    if (!(length < thresholdRelease)) {
        s32 downBit = lsl(1, startBit + 1);
        s32 leftBit = lsl(1, startBit + 2);
        s32 rightBit = lsl(1, startBit + 3);
        if (!(thresholdHold > length) || (s32)((lsl(1, startBit) | downBit | leftBit | rightBit) & prevHold) != 0) {
            if (x != 0.0f || y != 0.0f) {
                if (!(x >= 0.0f)) {
                    if (!(y >= 0.0f)) {
                        if (!(x <= y)) {
                            angle = (s32)(s32)0xC0000000 - atanTable(x / y);
                        } else {
                            angle = atanTable(y / x) + (s32)(s32)0x80000000;
                        }
                    } else if (!(-x >= y)) {
                        angle = atanTable(-x / y) + 0x40000000;
                    } else {
                        angle = (s32)(s32)0x80000000 - atanTable(y / -x);
                    }
                } else if (!(y >= 0.0f)) {
                    if (!(x >= -y)) {
                        angle = atanTable(x / -y) + (s32)(s32)0xC0000000;
                    } else {
                        angle = -atanTable(-y / x);
                    }
                } else if (!(x >= y)) {
                    angle = 0x40000000 - atanTable(x / y);
                } else {
                    angle = atanTable(y / x);
                }
                if ((u32)angle >= 0x10000000) {
                    if ((u32)angle < 0x30000000) {
                        mask = rightBit | lsl(1, startBit);
                        return mask;
                    }
                    if ((u32)angle < 0x50000000) {
                        mask = lsl(1, startBit);
                        return mask;
                    }
                    if ((u32)angle < 0x70000000) {
                        mask = leftBit | lsl(1, startBit);
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0x90000000) {
                        mask = leftBit;
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0xB0000000) {
                        mask = leftBit | downBit;
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0xD0000000) {
                        mask = downBit;
                        return mask;
                    }
                    if ((u32)angle < (u32)(s32)(s32)0xF0000000) {
                        mask = rightBit | downBit;
                        return mask;
                    }
                }
            }
            return rightBit;
        }
    }
    mask = 0;
    return mask;
}

void sead::ControllerBase::setPointerWithBound(bool isOn, bool isTouchKeyHold, const sead::Vector2f& position)
{
    s32 newPointerFlag;
    u32 pointerFlag;
    if (isOn) {
        f32 minX = mPointerBound.mMin.x;
        f32 maxX = mPointerBound.mMax.x;
        if (!(minX > maxX)) {
            f32 minY = mPointerBound.mMin.y;
            f32 maxY = mPointerBound.mMax.y;
            if (!(minY > maxY)) {
                f32 positionX = position.x;
                if (minX <= positionX && positionX <= maxX) {
                    f32 positionY = position.y;
                    if (minY <= positionY && positionY <= maxY) {
                        mPointer.x = positionX - minX;
                        mPointer.y = position.y - minY;
                        goto L24;
                    }
                }
                isOn = false;
                goto L24;
            }
        }
        mPointer.x = position.x;
        mPointer.y = position.y;
    L24:;
        if (isOn) {
            newPointerFlag = mPointerFlag | 1;
            goto L2A;
        }
    }
    newPointerFlag = mPointerFlag & ~1;
L2A:;
    mPointerFlag = newPointerFlag;
    s32 touchKeyBit = mTouchKeyBit;
    if (touchKeyBit < 0) {
        pointerFlag = mPointerFlag;
        if ((s32)(pointerFlag & 8) == 0) return;
    } else {
        u32 padHold = mPadHold;
        mPadHold = (isOn & isTouchKeyHold) != 0 ? (s32)(lsl(1, touchKeyBit) | padHold) : (s32)(padHold & ~lsl(1, touchKeyBit));
        pointerFlag = mPointerFlag;
        if ((s32)(pointerFlag & 8) == 0) return;
    }
    if ((s32)(pointerFlag & 1) == 0) {
        mPointer.x = sIdlePointer.x;
        mPointer.y = sIdlePointer.y;
    }
    mPointerFlag &= ~8;
}

void sead::ControllerBase::updateDerivativeParams(u32 prevHold, bool wasPointerOn)
{
    f32 x;
    s32 newPointerFlag;
    s32 leftStickCrossStartBit = mLeftStickCrossStartBit;
    u32 stickMask = 0;
    if (leftStickCrossStartBit >= 0) stickMask = createStickCrossMask(prevHold, &mLeftStick, leftStickCrossStartBit, mLeftStickCrossThresholdHold, mLeftStickCrossThresholdRelease);
    s32 rightStickCrossStartBit = mRightStickCrossStartBit;
    if (rightStickCrossStartBit >= 0) stickMask = stickMask | createStickCrossMask(prevHold, &mRightStick, rightStickCrossStartBit, mRightStickCrossThresholdHold, mRightStickCrossThresholdRelease);
    s32 leftStickCrossStartBit2 = mLeftStickCrossStartBit;
    u32 padHold = mPadHold;
    s32 allStickBits = leftStickCrossStartBit2 < 0 ? 0 : lsl(1, leftStickCrossStartBit2) | lsl(1, leftStickCrossStartBit2 + 1) | lsl(1, leftStickCrossStartBit2 + 2) | lsl(1, leftStickCrossStartBit2 + 3);
    s32 rightStickCrossStartBit2 = mRightStickCrossStartBit;
    if (rightStickCrossStartBit2 >= 0) allStickBits = allStickBits | lsl(1, rightStickCrossStartBit2) | lsl(1, rightStickCrossStartBit2 + 1) | lsl(1, rightStickCrossStartBit2 + 2) | lsl(1, rightStickCrossStartBit2 + 3);
    s32 newHold = padHold & ~allStickBits | stickMask;
    mPadHold = newHold;
    mPadTrig = newHold & ~prevHold;
    mPadRelease = prevHold & ~newHold;
    mPadRepeat = 0;
    for (s32 i = 0; mPadBitNum > i; i++) {
        s32 bit = lsl(1, i);
        if ((s32)(mPadHold & bit) == 0) {
            mPadHoldFrames[i] = 0;
        } else {
            s32 v7 = (s32)((u8*)this + i);
            u8 repeatPulse = field<u8>(v7, 0xC8);
            if (repeatPulse != 0) {
                u8 repeatDelay = field<u8>(v7, 0xA8);
                s32 padHoldFrames = mPadHoldFrames[i];
                if (repeatDelay == padHoldFrames || (repeatDelay < (u32)padHoldFrames && (s32)((u32)(padHoldFrames - repeatDelay) % repeatPulse) == 0)) mPadRepeat |= bit;
            }
            s32 v10 = (s32)((u8*)this + i * 4);
            field<s32>(v10, 0x28)++;
        }
    }
    if (!wasPointerOn) {
        u32 pointerFlag = mPointerFlag;
        if ((s32)(pointerFlag & 1) != 0) {
            newPointerFlag = pointerFlag | 2;
            goto L63;
        }
    }
    newPointerFlag = mPointerFlag & ~2;
L63:;
    mPointerFlag = newPointerFlag;
    mPointerFlag = wasPointerOn && (newPointerFlag & 1) == 0 ? newPointerFlag | 4 : newPointerFlag & ~4;
    mPointerInt[0] = toInt(mPointer.x);
    mPointerInt[1] = toInt(mPointer.y);
}

sead::ControllerBase::ControllerBase(s32 padBitNum, s32 leftStickCrossStartBit, s32 rightStickCrossStartBit, s32 touchKeyBit)
{
    f32 x;
    mPadTrig = 0;
    mPadRelease = 0;
    mPadRepeat = 0;
    mPointerFlag = 0;
    f32 sIdlePointerInt2 = flt(sIdlePointerInt[1]);
    (f32&)mPointerInt[0] = flt(sIdlePointerInt[0]);
    (f32&)mPointerInt[1] = sIdlePointerInt2;
    mPointerBound.mMin.x = 3.40282347e38f;
    mPointerBound.mMin.y = 3.40282347e38f;
    mPointerBound.mMax.x = -3.40282347e38f;
    mPointerBound.mMax.y = -3.40282347e38f;
    mLeftStickCrossThresholdHold = 0.5f;
    mRightStickCrossThresholdHold = 0.5f;
    mLeftStickCrossThresholdRelease = 0.25f;
    mRightStickCrossThresholdRelease = 0.25f;
    mPadBitNum = padBitNum;
    mLeftStickCrossStartBit = leftStickCrossStartBit;
    mRightStickCrossStartBit = rightStickCrossStartBit;
    mTouchKeyBit = touchKeyBit;
    mIdleFrame = 0;
    mPadHold = 0;
    mPointer = *&sIdlePointer;
    mLeftStick.x = 0.0f;
    mLeftStick.y = 0.0f;
    mRightStick.x = 0.0f;
    mRightStick.y = 0.0f;
    mLeftAnalogTrigger = 0.0f;
    mRightAnalogTrigger = 0.0f;
    if (padBitNum > 32) mPadBitNum = 32;
    __aeabi_memset((void*)mRepeatDelays, 32, 0x1E);
    __aeabi_memset((void*)mRepeatIntervals, 32, 1);
    __aeabi_memclr((void*)mPadHoldFrames, 128);
}
