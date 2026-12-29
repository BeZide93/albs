#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class ItemPanel;
struct S_C_006F0BC4_38;

// 0x4 bytes, as far as is known
struct S_C_006F0BC4_38
{
    u8 unk0[0x4];
};

// One item on the lower screen.
// 0xe4 bytes
class ItemPanel : public InOutWidget
{
public:
    enum State {
        cState_Idle = 0,
        cState_Push = 1,
        cState_Off = 2,
        cState_Hide = 3,
        cState_On = 4,
    };

    SEAD_RTTI_OVERRIDE(ItemPanel, InOutWidget);
    ItemPanel(AnimLayout* parent, const sead::SafeString& partName); // 00422298
    virtual void startIn(); // 0042210C v14
    virtual void startWait(); // 004220F0 v24
    virtual void updateWait(); // 00421D88 v28
    virtual void startOut(); // 00422178 v2C
    void enterIdle(); // 0031BE60
    void executeIdle(); // 00422244
    void enterPush(); // 004221EC
    void executePush(); // 00422274
    void enterOff(); // 004221A4
    void executeOff(); // 00422218
    void enterHide(); // 004221C8
    void executeHide(); // 00422240
    void enterOn(); // 00422144
    void executeOn(); // 004221F0

    StateMachine<ItemPanel> mStateMachine; // 38
    sead::FixedSafeString<16> mPartName; // 5C
    ItemIcon mIcon; // 78
    LayoutAnim mEmptyAnim; // C8
    LayoutAnim mStateAnim; // D4
    s8 mItem; // E0
    bool mHasItem; // E1
    bool mSkipsInOutAnim; // E2
    bool mIsSelected; // E3
};
