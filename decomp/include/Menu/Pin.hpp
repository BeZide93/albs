#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/PinColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class FieldMap;
class Widget;
namespace nw { namespace lyt { class Pane; } }

// A pin that the player holds with the stylus and sticks on the map of the lower screen.
// 0x130 bytes
class Pin : public LayoutWindow
{
public:
    enum State {
        cState_Invalid = 0,
        cState_Move = 1,
        cState_MoveCancelBase = 2,
        cState_MoveCancelMap = 3,
        cState_Stick = 4,
        cState_TouchOnL = 5,
        cState_TouchReleaseL = 6,
        cState_TouchOnS = 7,
        cState_TouchReleaseS = 8,
        cState_PopMenu = 9,
        cState_BackStart = 10,
        cState_BackMove = 11,
        cState_BackBase = 12,
    };

    SEAD_RTTI_OVERRIDE(Pin, LayoutWindow);
    Pin(); // 0044E87C
    virtual void updateLayout(); // 00232320 v08
    virtual void startIn(); // 0044D1F0 v14
    virtual void startWait(); // 0044D1EC v24
    virtual void updateWait(); // 0044D048 v28
    virtual void onHidden(); // 0044E480 v34
    void executeInvalid(); // 0044D210
    void enterMove(); // 0044D490
    void getMapPosition(sead::Vector2f* outPosition); // 0044D9D4
    void exitInvalid(s32 next); // 0044DAD8
    void enterInvalid(); // 0044DB34
    void updatePosition(); // 0044E28C
    void setPanePosition(sead::Vector2f* position); // 0044E4F8
    void executeMove(); // 0044E60C
    void enterMoveCancelBase(); // 0044E168
    void executeMoveCancelBase(); // 0044E004
    void enterMoveCancelMap(); // 0044E054
    void executeMoveCancelMap(); // 0044DF10
    void enterStick(); // 0044D8A0
    void executeStick(); // 0044D020
    void enterTouchOnL(); // 0044DD3C
    void executeTouchOnL(); // 0044D644
    void enterTouchReleaseL(); // 0044E0F0
    void executeTouchReleaseL(); // 0044DF84
    void enterTouchOnS(); // 0044DE00
    void executeTouchOnS(); // 0044D760
    void enterTouchReleaseS(); // 0044E12C
    void executeTouchReleaseS(); // 0044DFC4
    void enterPopMenu(); // 0044DB70
    void executePopMenu(); // 0044D214
    void exitPopMenu(s32 next); // 0044DAFC
    void enterBackStart(); // 0044DEC4
    void executeBackStart(); // 0044D878
    void enterBackMove(); // 0044DCC4
    void executeBackMove(); // 0044D3DC
    void enterBackBase(); // 0044DC2C
    void executeBackBase(); // 0044D334
    void take(); // 0044E590
    void setColor(PinColor color); // 0044D16C
    void setFieldMap(Widget* fieldMap); // 0044DA44
    void pickUp(f32 x, f32 y); // 0044CF70
    bool isOutsideMap(); // 00574B9C

    LayoutAnim mStateAnim; // 74
    LayoutAnim mColorAnim; // 80
    LayoutAnim mTouchAnim; // 8C
    LayoutAnim mIndicatorAnim; // 98
    LayoutAnim mSwitchAnim; // A4
    StateMachine<Pin> mStateMachine; // B0
    bool mIsOverMap; // D4
    bool mHasBeenOverMap; // D5
    u8 unkD6[0x2];
    sead::Vector2f mGrabOffset; // D8
    sead::Vector2f mPosition; // E0
    sead::Vector2f mTargetPosition; // E8
    f32 mBackSpeedX; // F0
    f32 mBackStartY; // F4
    f32 mBackEndSlope; // F8
    sead::Vector2f mSlideStart; // FC
    f32 mSlideFrames; // 104
    PinColor mColor; // 108
    u8 unk109[0x3];
    sead::Vector2f mTouchPosition; // 10C
    nw::lyt::Pane* mTouchPane; // 114
    nw::lyt::Pane* mTouchPointPane; // 118
    nw::lyt::Pane* mRootPane; // 11C
    nw::lyt::Pane* mAreaMapPane; // 120
    nw::lyt::Pane* mUsableAreaPane; // 124
    nw::lyt::Pane* mBasePane; // 128
    FieldMap* mFieldMap; // 12C
};
