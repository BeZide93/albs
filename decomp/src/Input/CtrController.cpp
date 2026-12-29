#include "Input/CtrController.hpp"

#include "Input/Controller.hpp"
#include "Input/ControllerBase.hpp"
#include "Input/ControllerMgr.hpp"
#include "Input/CtrDevice.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

extern sead::ControllerBase* data_007275C0;

// From raw to -1 to 1. Beyond the threshold, the stick has to stay or go on for a while before the value gets there (mScale).
void nn::hid::AnalogStickClamper::normalizeStickWithScale(f32* outX, f32* outY, s16 x, s16 y)
{
    f32 x1;
    f32 x7;
    f32 directionY;
    f32 lengthSpeed2;
    f32 directionX = 0.0f;
    f32 x3 = directionX;
    u8 clampMode = mClampMode;
    if (clampMode == 0) {
        x1 = (f32)(mThreshold - mMinOfCircle);
    } else if (clampMode == 1) {
        x1 = (f32)(mThreshold - mMinOfCross);
    } else if (clampMode == 2) {
        x1 = (f32)(mThreshold - mMinOfMinimum);
    }
    f32 curLength = __builtin_sqrtf((f32)((s16)y * (s16)y + (s16)x * (s16)x));
    if (curLength == directionX) {
        directionY = directionX;
    } else {
        f32 rawLength = mRawLength;
        directionX = (f32)x / curLength;
        directionY = (f32)y / curLength;
        x3 = curLength - rawLength;
        if (!(x1 <= curLength)) {
            if (rawLength >= x1) {
                mLengthSpeed = x3;
            } else {
                f32 lengthSpeed = mLengthSpeed;
                if (!(lengthSpeed < x3)) lengthSpeed = x3;
                mLengthSpeed = lengthSpeed;
            }
            directionX *= curLength / x1;
            directionY *= curLength / x1;
        } else {
            if (!(rawLength < x1)) {
                lengthSpeed2 = mLengthSpeed;
                if (x3 > lengthSpeed2) lengthSpeed2 = x3;
            } else {
                lengthSpeed2 = mRawLengthSpeed;
                if (lengthSpeed2 < x3) {
                    mLengthSpeed = x3;
                    goto L4D;
                }
            }
            mLengthSpeed = lengthSpeed2;
        }
    }
L4D:;
    f32 scale = mScale;
    f32 maxLength = scale > 1.0f ? scale * x1 : x1;
    f32 lengthSpeed3 = mLengthSpeed;
    if (!(curLength >= x1)) {
        if (lengthSpeed3 > -1.0f) lengthSpeed3 = -1.0f;
    } else if (lengthSpeed3 <= 1.0f) {
        lengthSpeed3 = 1.0f;
    }
    mLengthSpeed = lengthSpeed3;
    if (clampMode == 0) {
        x7 = (f32)(mMaxOfCircle - mMinOfCircle) * 0.0068965517f;
    } else if (clampMode == 1) {
        x7 = (f32)(mMaxOfCross - mMinOfCross) * 0.0068965517f;
    } else if (clampMode == 2) {
        x7 = (f32)(mMaxOfMinimum - 0x28) * 0.0068965517f;
    }
    f32 length = mLength + mLengthSpeed * x7;
    mLength = length;
    if (length < x1) {
        length = x1;
        mLength = x1;
    } else {
        if (length > maxLength) length = maxLength;
        mLength = length;
    }
    f32 lengthRate = length / maxLength;
    f32 stickX = lengthRate * directionX;
    f32 stickY = lengthRate * directionY;
    f32 squaredLength = stickX * stickX + stickY * stickY;
    if (squaredLength > 1.0f) {
        stickX = stickX / __builtin_sqrtf(squaredLength);
        stickY = stickY / __builtin_sqrtf(squaredLength);
    }
    mRawLength = curLength;
    mRawLengthSpeed = x3;
    *outX = stickX;
    *outY = stickY;
}

void nn::hid::PadReader::normalizeStickWithScale(f32* outX, f32* outY, s16 x, s16 y)
{
    mStickClamper.normalizeStickWithScale(outX, outY, x, y);
}

void sead::CtrController::calcImpl()
{
    sead::Vector2f touchPosition;
    f32 x;
    sead::CtrDevice* controlDevice = mMgr->getControlDevice(2);
    sead::ControllerBase* controllerBase = data_007275C0;
    sead::CtrDevice* ctrDevice = sead::DynamicCast<sead::CtrDevice>(controlDevice);
    if (ctrDevice) {
        if ((s32)(ctrDevice->mReadFlags & 1) != 0) {
            u32 hold = ctrDevice->mPadStatus.mHold;
            mBase.mPadHold = 0;
            if ((s32)(hold & 1) != 0) mBase.mPadHold = 1;
            u32 padHold = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 2) >> 1) != 0 ? (s32)(padHold | 2) : (s32)(padHold & ~2);
            u32 padHold2 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 8) >> 3) != 0 ? (s32)(padHold2 | 0x800) : (s32)(padHold2 & ~0x800);
            u32 padHold3 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 16) >> 4) != 0 ? (s32)(padHold3 | 0x80000) : (s32)(padHold3 & ~0x80000);
            u32 padHold4 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 32) >> 5) != 0 ? (s32)(padHold4 | 0x40000) : (s32)(padHold4 & ~0x40000);
            u32 padHold5 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 64) >> 6) != 0 ? (s32)(padHold5 | 0x10000) : (s32)(padHold5 & ~0x10000);
            u32 padHold6 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 128) >> 7) != 0 ? (s32)(padHold6 | 0x20000) : (s32)(padHold6 & ~0x20000);
            u32 padHold7 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x100) >> 8) != 0 ? (s32)(padHold7 | 0x4000) : (s32)(padHold7 & ~0x4000);
            u32 padHold8 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x200) >> 9) != 0 ? (s32)(padHold8 | 0x2000) : (s32)(padHold8 & ~0x2000);
            u32 padHold9 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x400) >> 0xA) != 0 ? (s32)(padHold9 | 8) : (s32)(padHold9 & ~8);
            u32 padHold10 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x800) >> 0xB) != 0 ? (s32)(padHold10 | 16) : (s32)(padHold10 & ~16);
            u32 padHold11 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x1000) >> 0xC) != 0 ? (s32)(padHold11 | 128) : (s32)(padHold11 & ~128);
            u32 padHold12 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 4) >> 2) != 0 ? (s32)(padHold12 | 0x1000) : (s32)(padHold12 & ~0x1000);
            u32 padHold13 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x10000000) >> 0x1C) != 0 ? (s32)(padHold13 | 0x800000) : (s32)(padHold13 & ~0x800000);
            u32 padHold14 = mBase.mPadHold;
            mBase.mPadHold = (s32)((hold & 0x20000000) >> 0x1D) != 0 ? (s32)(padHold14 | 0x400000) : (s32)(padHold14 & ~0x400000);
            u32 padHold15 = mBase.mPadHold;
            s32 v = (s32)((hold & 0x40000000) >> 0x1E) != 0 ? (s32)(padHold15 | 0x100000) : (s32)(padHold15 & ~0x100000);
            mBase.mPadHold = v;
            mBase.mPadHold = (s32)(hold >> 0x1F) != 0 ? v | 0x200000 : v & ~0x200000;
            ctrDevice->mPadReader->normalizeStickWithScale(&mBase.mLeftStick.x, &mBase.mLeftStick.y, ctrDevice->mPadStatus.mStickX, ctrDevice->mPadStatus.mStickY);
            mBase.mRightStick.x = 0.0f;
            mBase.mRightStick.y = 0.0f;
            mBase.mLeftAnalogTrigger = 0.0f;
            mBase.mRightAnalogTrigger = 0.0f;
        }
        controllerBase = (sead::ControllerBase*)ctrDevice->mReadFlags;
        if (((s32)controllerBase & 2) != 0) {
            f32 x5 = (f32)(u32)ctrDevice->mTouchPanelStatus.mY;
            touchPosition.x = (f32)(u32)ctrDevice->mTouchPanelStatus.mX;
            touchPosition.y = x5;
            controllerBase = &mBase;
            controllerBase->setPointerWithBound(ctrDevice->mTouchPanelStatus.mIsTouched == 1 ? 1 : 0, true, touchPosition);
        }
    }
}

sead::CtrController::CtrController(sead::ControllerMgr* mgr)
    : sead::Controller(mgr)
{
    mId = 2;
    mBase.mLeftStickCrossStartBit = -1;
    mBase.mRightStickCrossStartBit = -1;
}
