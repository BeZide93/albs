#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class GameTextBox;

// The A button on the main screen, with what it would do now.
// 0x7c bytes
class DoButton : public LayoutWidget
{
public:
    enum State {
        cState_Invalid = 0,
        cState_Validate = 1,
        cState_Valid = 2,
        cState_Invalidate = 3,
    };

    SEAD_RTTI_OVERRIDE(DoButton, LayoutWidget);
    DoButton(AnimLayout* parent, const sead::SafeString& name); // 00199554
    virtual void startIn(); // 001991F0 v14
    virtual void updateWait(); // 00199178 v28
    void executeInvalid(); // 00199260
    void enterInvalid(); // 00199434
    void enterValidate(); // 00199438
    void executeValidate(); // 001993BC
    void enterValid(); // 001993E4
    void executeValid(); // 00199088
    void enterInvalidate(); // 00199488
    void executeInvalidate(); // 0019940C
    void updateText(); // 0019929C
    void startPositionIn(); // 00199500
    void startPositionDecide(); // 001994AC

    StateMachine<DoButton> mStateMachine; // 20
    LayoutAnim mInvalidAnim; // 44
    LayoutAnim mWaitAnim; // 50
    LayoutAnim mChangeAnim; // 5C
    LayoutAnim mPositionAnim; // 68
    GameTextBox* mText; // 74
    u8 mAction; // 78
    u8 mButtonFlags; // 79
    u8 unk7A[0x2];
};
