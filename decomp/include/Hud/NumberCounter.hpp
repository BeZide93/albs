#pragma once

#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class LayoutWindow;
class NumberWidget;

// A number on the screen that runs up or down to the real one, a digit at a time, with a sound; then it stays for a while.
// 0x54 bytes
class NumberCounter
{
public:
    NumberCounter(s32 digitNum, s32 maxNumber, s32 stepFrames, s32 holdFrames); // 002608C8
    virtual s32 sf00() { return 0; } // never called: not in the game, v00
    virtual s32 sf04() { return 0; } // never called: not in the game, v04
    virtual sead::SafeString* getPaneName() = 0; // v08
    virtual s32 getNumber() = 0; // v0C
    virtual s32 isHeld() = 0; // v10
    virtual void playEndSE(s32 soundId); // 0053999C v14
    virtual void holdCountSE(s32 soundId); // 0053993C v18
    void executeCounting(); // 00260250
    void setSounds(const sead::SafeString& name); // 00260520
    void updateDigitFlags(); // 00260700
    void enterCounting(); // 002607AC
    s32 isNumberChanged(); // 00260214
    s32 isChanged(); // 0026045C
    void enterHold(); // 00260440
    void executeHold(); // 00260848
    void reset(); // 00260820
    s32 restartHold(); // 00260500
    void initialize(AnimLayout* layout, LayoutWindow* window); // 002604BC

    s32 mDigitNum; // 4
    s32 mUpBit; // 8
    StateMachine<NumberCounter> mStateMachine; // C
    NumberWidget* mNumberWidget; // 30
    s32 mShownNumber; // 34
    u8 mDigitFlags; // 38
    u8 unk39[0x3];
    s32 mSoundIdNum; // 3C
    s32* mSoundIds; // 40
    bool mIsDone; // 44
    u8 unk45[0x3];
    s32 mStepFrames; // 48
    s32 mHoldFrames; // 4C
    f32 mStepRate; // 50
};
