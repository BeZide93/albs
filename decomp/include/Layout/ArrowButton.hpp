#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;

// Arrow that can be touched or pressed as a button; held, it repeats after 20 frames.
// 0x6c bytes
class ArrowButton : public InOutWidget
{
public:
    enum State {
        cState_Wait = 0,
        cState_OnAnim = 1,
        cState_OnWait = 2,
        cState_DecideAnim = 3,
    };

    SEAD_RTTI_OVERRIDE(ArrowButton, InOutWidget);
    ArrowButton(AnimLayout* parent, const sead::SafeString& name); // 0037685C
    virtual void startIn(); // 00376610 v14
    virtual void updateWait(); // 00376568 v28
    void enterWait(); // 00376690
    void executeWait(); // 00376818
    void enterOnAnim(); // 003766D4
    void executeOnAnim(); // 00376634
    void executeOnWait(); // 0037666C
    void enterDecideAnim(); // 003766E4
    void executeDecideAnim(); // 003766AC
    void setButtons(s32 buttons, u8 priority); // 0037654C
    void setEnabled(bool isEnabled); // 00376774
    bool isRepeatPending(); // 00558FC8
    bool isHeld(); // 00558FDC
    bool isTriggered(); // 00559010

    StateMachine<ArrowButton> mStateMachine; // 38
    LayoutAnim mButtonAnim; // 5C
    bool mIsEnabled; // 68
    u8 unk69[0x1];
    u16 mHeldFrames; // 6A
};
