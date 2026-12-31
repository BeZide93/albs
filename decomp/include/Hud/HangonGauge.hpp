#pragma once

#include "Event/EventReceiver.hpp"
#include "Hud/HangonGaugeEvent.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;

// The gauge of the energy that Link's items use up.
// 0x130 bytes
class HangonGauge : public LayoutWidget
{
public:
    enum State {
        cState_Plus = 0,
        cState_DownLoop = 1,
        cState_DownOnce = 2,
        cState_Minus = 3,
        cState_EventStart = 4,
        cState_MaskWait = 5,
    };

    SEAD_RTTI_OVERRIDE(HangonGauge, LayoutWidget);
    HangonGauge(AnimLayout* parent, const sead::SafeString& name); // 0031C7D4
    virtual void startIn(); // 0031C2F4 v14
    virtual void updateWait(); // 0031C110 v28
    void reset(); // 0031C3A4
    void enterPlus(); // 0031C588
    void requestPowerUpEvent(); // 0031C6F4
    void executePlus(); // 0031C754
    void enterDownLoop(); // 0031C5E8
    void executeDownLoop(); // 0031C464
    void enterDownOnce(); // 0031C634
    void executeDownOnce(); // 0031C4B0
    void enterMinus(); // 0031C590
    void executeMinus(); // 0031C0B8
    void enterEventStart(); // 0031C740
    void executeEventStart(); // 0031C5E4
    void exitEventStart(s32 next); // 0031C72C
    void executeMaskWait(); // 0031C58C
    void setVisible(s32 isVisible); // 0031C064

    HangonGaugeEvent mPowerUpEvent; // 20
    StateMachine<HangonGauge> mStateMachine; // 50
    LayoutAnim mAppearAnim; // 74
    LayoutAnim mProgressAnim; // 80
    LayoutAnim mFollowAnim; // 8C
    LayoutAnim mColorLoopAnim; // 98
    LayoutAnim mConsumeLoopAnim; // A4
    LayoutAnim mColorAnim; // B0
    LayoutAnim mConsumeAnim; // BC
    LayoutAnim mCautionOnOffAnim; // C8
    LayoutAnim mCautionAnim; // D4
    f32 mRate; // E0
    f32 mPrevRate; // E4
    bool mIsActive; // E8
    bool mIsCautionOn; // E9
    bool mIsPowerUpWanted; // EA
    u8 unkEB[0x1];
    s32 mFollowTimer; // EC
    f32 mProgressFrames; // F0
    EventReceiver mEventReceiver; // F4
};
