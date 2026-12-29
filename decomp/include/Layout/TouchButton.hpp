#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"

// A button for the pen, with a pad button as a shortcut: Idle, Push (the pen is on it), Pop (let go: decided or canceled), Invalid (cannot be used). What it looks like is up to the classes made from it.
// 0x60 bytes, as far as is known
class TouchButton : public InOutWidget
{
public:
    enum State {
        cState_Idle = 0,
        cState_Push = 1,
        cState_Pop = 2,
        cState_Invalid = 3,
    };

    SEAD_RTTI_OVERRIDE(TouchButton, InOutWidget);
    TouchButton(); // 002BF520
    virtual void startIn(); // 001B6BE4 v14
    virtual void updateWait(); // 002BEA20 v28
    virtual void startOut(); // 001B6D20 v2C
    virtual void onHidden(); // 002BF3EC v34
    virtual bool isTouchEnabled(); // 0054377C v3C
    virtual void showIdle(); // 002BF2EC v40
    virtual void playPush(); // 002BEE7C v44
    virtual void playDecide(); // 002BF2E8 v48
    virtual void playCancel(); // 002BF2E4 v4C
    virtual void showInvalid(); // 002BF314 v50
    virtual bool isAnimPlaying(); // 002BEE74 v54
    void connectTouchArea(); // 002C00C0
    void enterIdle(); // 002BEE38
    void executeIdle(); // 002BF418
    void enterPush(); // 002BEE68
    void executePush(); // 002BF4BC
    void enterPop(); // 002BED28
    void executePop(); // 002BF318
    void enterInvalid(); // 002BF2F0
    void executeInvalid(); // 002BEDE4
    void enableTouch(); // 002BED00
    void disableTouch(); // 002BEE00
    void enable(bool enablesTouch); // 002BECAC
    void disable(); // 002BF2BC
    void unlockTouch(); // 002BEE80
    void lockTouch(); // 002BF3B0

    StateMachine<TouchButton> mStateMachine; // 38
    bool mIsTouchEnabled; // 5C
    bool mIsPopInside; // 5D
    bool mIsDecideStarted; // 5E
    bool mIsDecided; // 5F
};
