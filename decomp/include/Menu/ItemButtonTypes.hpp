#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/ItemIconTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class ItemButton;
class ItemMenu;
struct S_C_006F0C90_38;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_C_006F0C90_38
{
    u8 unk0[0x4];
};

// The X or the Y button on the lower screen with the item that is set to it.
// 0xf8 bytes
class ItemButton : public InOutWidget
{
public:
    enum State {
        cState_OffIdle = 0,
        cState_BarIn = 1,
        cState_BarTap = 2,
        cState_BarDecide = 3,
        cState_Slot = 4,
        cState_BarWait = 5,
        cState_BarOut = 6,
        cState_PushOn = 7,
        cState_OnIdle = 8,
        cState_OnPush = 9,
        cState_Hide = 10,
        cState_Set = 11,
        cState_Disable = 12,
        cState_Open = 13,
        cState_Change = 14,
    };

    SEAD_RTTI_OVERRIDE(ItemButton, InOutWidget);
    ItemButton(AnimLayout* parent, const sead::SafeString& name, ItemMenu* menu, bool isY); // 00423F68
    virtual void updateWait(); // 00423480 v28
    void executeChange(); // 00423684
    void executeOffIdle(); // 00423790
    void enterOffIdle(); // 00423CFC
    void enterBarIn(); // 004239F0
    void executeBarIn(); // 004233C0
    void enterBarTap(); // 00423AE4
    void executeBarTap(); // 00423520
    void enterBarDecide(); // 00423DAC
    void executeBarDecide(); // 00423958
    void enterSlot(); // 00423934
    void executeSlot(); // 00423E30
    void enterBarWait(); // 00423C9C
    void executeBarWait(); // 00423734
    void enterBarOut(); // 00423AA8
    void executeBarOut(); // 004234F8
    void enterPushOn(); // 00423C78
    void executePushOn(); // 0042370C
    void enterOnIdle(); // 00423C00
    void executeOnIdle(); // 004236AC
    void enterOnPush(); // 00423C74
    void executeOnPush(); // 004236E8
    void enterHide(); // 00423868
    void executeHide(); // 00423DFC
    void exitHide(s32 next); // 0042383C
    void enterSet(); // 0042376C
    void executeSet(); // 00423DD4
    void exitSet(s32 next); // 0042373C
    void enterDisable(); // 00423CA0
    void executeDisable(); // 00423738
    void enterOpen(); // 004238C0
    void executeOpen(); // 00423E00
    void enterChange(); // 00423BDC

    StateMachine<ItemButton> mStateMachine; // 38
    ItemMenu* mMenu; // 5C
    ItemIcon mIcon; // 60
    LayoutAnim mAnim; // B0
    LayoutAnim mModeAnim; // BC
    LayoutAnim mScrollTopAnim; // C8
    LayoutAnim mScrollBottomAnim; // D4
    nw::lyt::Pane* mButtonPane; // E0
    s8 mItem; // E4
    u8 unkE5[0x3];
    f32 unkE8; // E8
    f32 unkEC; // EC
    f32 mTouchStartY; // F0
    s16 mTapFrames; // F4
    bool mIsY; // F6
    bool mIsEnabled; // F7
};
