#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/PinColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class FieldMap;
namespace nw { namespace lyt { class Pane; } }

// A pin that is stuck on the map.
// 0xc0 bytes
class PinSticked : public InOutWidget
{
public:
    enum State {
        cState_Invalid = 0,
        cState_Stick = 1,
        cState_StandS = 2,
        cState_StandL = 3,
        cState_SwitchToL = 4,
        cState_SwitchToS = 5,
    };

    SEAD_RTTI_OVERRIDE(PinSticked, InOutWidget);
    PinSticked(FieldMap* fieldMap); // 00456468
    virtual void startIn(); // 004558BC v14
    virtual void startWait(); // 00455818 v24
    virtual void updateWait(); // 00455728 v28
    virtual void startOut(); // 00455BA8 v2C
    virtual void onHidden(); // 00456354 v34
    void executeStick(); // 004556B4
    void executeInvalid(); // 00455CBC
    void enterStick(); // 00456024
    void exitInvalid(s32 next); // 00456138
    void enterInvalid(); // 0045613C
    void enterStandS(); // 004560D4
    void executeStandS(); // 00455ABC
    void enterStandL(); // 002C0044
    void executeStandL(); // 00455A1C
    void enterSwitchToL(); // 004561AC
    void executeSwitchToL(); // 00456084
    void enterSwitchToS(); // 00456218
    void executeSwitchToS(); // 004560AC
    void place(f32 x, f32 y); // 00455564
    void setColor(PinColor color); // 004557A0
    void stick(f32 x, f32 y); // 00456284
    void setDisabled(bool isDisabled); // 00455620
    void updatePlace(); // 004562C8
    void setPanePosition(sead::Vector2f* position); // 004563D0
    void updateFade(); // 00455CC0
    void standLarge(); // 00455C80
    void standSmall(); // 00455FE8
    void remove(); // 00455B5C

    LayoutAnim mStateAnim; // 38
    LayoutAnim mDisableAnimL; // 44
    LayoutAnim mDisableAnimS; // 50
    LayoutAnim mColorAnim; // 5C
    StateMachine<PinSticked> mStateMachine; // 68
    bool mIsDisabled; // 8C
    u8 unk8D[0x3];
    sead::Vector2f mPosition; // 90
    PinColor mColor; // 98
    u8 unk99[0x3];
    nw::lyt::Pane* mTouchPaneS; // 9C
    nw::lyt::Pane* mTouchPaneL; // A0
    nw::lyt::Pane* mRootPane; // A4
    nw::lyt::Pane* mPaneS; // A8
    nw::lyt::Pane* mPaneL; // AC
    nw::lyt::Pane* mPicturePaneL; // B0
    nw::lyt::Pane* mAreaMapPane; // B4
    nw::lyt::Pane* mUsableAreaPane; // B8
    FieldMap* mFieldMap; // BC
};
