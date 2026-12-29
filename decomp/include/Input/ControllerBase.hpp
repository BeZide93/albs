#pragma once

#include "Math/Vector.hpp"
#include "Menu/BoundBox2f.hpp"
#include "Types.hpp"

namespace sead { class ControllerBase; }

// The buttons of a pad, one bit each.
// 0x130 bytes, as far as is known
class sead::ControllerBase
{
public:
    ControllerBase(s32 padBitNum, s32 leftStickCrossStartBit, s32 rightStickCrossStartBit, s32 touchKeyBit); // 0048F99C
    void setPointerWithBound(bool isOn, bool isTouchKeyHold, const sead::Vector2f& position); // 0048F6C4
    bool isIdleBase(); // 0048F338
    void setIdleBase(); // 0048F3E0
    void setPadRepeat(u32 mask, u8 delay, u8 interval); // 0048F4A4
    u32 createStickCrossMask(u32 prevHold, sead::Vector2f* stick, s32 startBit, f32 thresholdHold, f32 thresholdRelease); // 0048F4E4
    void updateDerivativeParams(u32 prevHold, bool wasPointerOn); // 0048F7D4

    u32 mPadTrig; // 0
    u32 mPadRelease; // 4
    u32 mPadRepeat; // 8
    u32 mPointerFlag; // C
    s32 mPointerInt[2]; // 10
    sead::BoundBox2f mPointerBound; // 18
    s32 mPadHoldFrames[32]; // 28
    u8 mRepeatDelays[32]; // A8
    u8 mRepeatIntervals[32]; // C8
    f32 mLeftStickCrossThresholdHold; // E8
    f32 mRightStickCrossThresholdHold; // EC
    f32 mLeftStickCrossThresholdRelease; // F0
    f32 mRightStickCrossThresholdRelease; // F4
    s32 mPadBitNum; // F8
    s32 mLeftStickCrossStartBit; // FC
    s32 mRightStickCrossStartBit; // 100
    s32 mTouchKeyBit; // 104
    s32 mIdleFrame; // 108
    u32 mPadHold; // 10C
    sead::Vector2f mPointer; // 110
    sead::Vector2f mLeftStick; // 118
    sead::Vector2f mRightStick; // 120
    f32 mLeftAnalogTrigger; // 128
    f32 mRightAnalogTrigger; // 12C
};
