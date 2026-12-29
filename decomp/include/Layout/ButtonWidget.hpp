#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ButtonWidget;
class LayoutTextSearcher;
struct S_C_006C632C_68;

// 0x4 bytes, as far as is known
struct S_C_006C632C_68
{
    u8 unk0[0x4];
};

// A button of a menu, for pen and pad: Stanby (waits), Select (under the pen or chosen with the pad), Decide (pressed).
// 0x90 bytes
class ButtonWidget : public InOutWidget
{
public:
    enum State {
        cState_Stanby = 0,
        cState_Select = 1,
        cState_Decide = 2,
    };

    SEAD_RTTI_OVERRIDE(ButtonWidget, InOutWidget);
    ButtonWidget(); // 0012CE90
    virtual void updateWait(); // 0012CA04 v28
    virtual void onHidden(); // 0012CE68 v34
    virtual void init(const sead::SafeString& name, LayoutTextSearcher* textSearcher); // 0012CCB4 v38
    void executeStanby(); // 0012CB60
    void connectTouchArea(); // 0012CBA4
    void enterStanby(); // 0012CC9C
    void enterSelect(); // 0012CC2C
    void executeSelect(); // 0012CAD8
    void enterDecide(); // 0012CBC4
    void executeDecide(); // 0012CA7C

    LayoutAnim mReleaseAnim; // 38
    LayoutAnim mTouchAnim; // 44
    LayoutAnim mSelectAnim; // 50
    LayoutAnim mDecideAnim; // 5C
    StateMachine<ButtonWidget> mStateMachine; // 68
    bool mIsDecided; // 8C
    u8 unk8D[0x3];
};
