#include "Input/ControllerWrapper.hpp"

#include "Input/Controller.hpp"
#include "Input/ControllerBase.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern u8 sDefaultPadConfig[28];

void sead::ControllerWrapper::calc(u32 prevHold, bool wasPointerOn)
{
    f32 x;
    s32 isTouchKeyHold;
    sead::Vector2f* pointer;
    s32 isPointerOn;
    if (mIsEnabled) {
        sead::Controller* controller = mController;
        if (controller && controller->isConnected()) {
            s32 padBitNum = mBase.mPadBitNum;
            s32 mappedHold = 0;
            u32 padHold = mController->mBase.mPadHold;
            for (s32 i = 0; padBitNum > i; i++) {
                if ((s32)(padHold & lsl(1, mPadConfig[i])) != 0) mappedHold |= lsl(1, i);
            }
            mBase.mPadHold = mappedHold;
            sead::ControllerBase* source = &mController->mBase;
            mBase.mLeftStick.x = source->mLeftStick.x;
            mBase.mLeftStick.y = source->mLeftStick.y;
            mBase.mRightStick.x = source->mRightStick.x;
            mBase.mRightStick.y = source->mRightStick.y;
            sead::Controller* controller2 = mController;
            mBase.mLeftAnalogTrigger = source->mLeftAnalogTrigger;
            mBase.mRightAnalogTrigger = source->mRightAnalogTrigger;
            s32 touchKeyBit = mBase.mTouchKeyBit;
            if (touchKeyBit < 0) {
                isTouchKeyHold = 0;
                pointer = &controller2->mBase.mPointer;
                if ((s32)(source->mPointerFlag & 1) == 0) goto L3A_1;
            } else if ((s32)(mBase.mPadHold & lsl(1, touchKeyBit)) != 0) {
                isTouchKeyHold = 1;
                pointer = &controller2->mBase.mPointer;
                if ((s32)(source->mPointerFlag & 1) == 0) goto L3A_1;
            } else {
                isTouchKeyHold = 0;
                pointer = &controller2->mBase.mPointer;
                if ((s32)(source->mPointerFlag & 1) == 0) goto L3A_1;
            }
            isPointerOn = 1;
            goto L3B;
        L3A_1:;
            isPointerOn = 0;
        L3B:;
            mBase.setPointerWithBound(isPointerOn, isTouchKeyHold, *pointer);
            s32 padBitNum2 = mBase.mPadBitNum;
            s32 mappedPrevHold = 0;
            for (s32 j = 0; padBitNum2 > j; j++) {
                if ((s32)(prevHold & lsl(1, mPadConfig[j])) != 0) mappedPrevHold |= lsl(1, j);
            }
            mBase.updateDerivativeParams(mappedPrevHold, wasPointerOn);
            goto L53;
        }
    }
    setIdle();
L53:;
    if (!isIdle()) {
        mBase.mIdleFrame = 0;
    } else {
        mBase.mIdleFrame++;
    }
}

sead::ControllerWrapper::ControllerWrapper()
{
    memcpy((void*)mPadConfig, (void*)sDefaultPadConfig, 0x1C);
}
