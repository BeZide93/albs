#pragma once

#include "Layout/ItemIconTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class ItemDrag;
struct S_C_006F0C08_20;

// 0x4 bytes, as far as is known
struct S_C_006F0C08_20
{
    u8 unk0[0x4];
};

// The picture of an item while it is moved.
// 0xb8 bytes
class ItemDrag : public LayoutWidget
{
public:
    enum State {
        cState_Idle = 0,
        cState_Pick = 1,
        cState_Drag = 2,
        cState_Drop = 3,
        cState_End = 4,
    };

    SEAD_RTTI_OVERRIDE(ItemDrag, LayoutWidget);
    ItemDrag(AnimLayout* parent, const sead::SafeString& partName); // 00422CC4
    virtual void startIn(); // 00422934 v14
    virtual void updateWait(); // 004228BC v28
    virtual void onHidden(); // 002324FC v34
    void enterIdle(); // 0042299C
    void executeIdle(); // 00422B88
    void enterPick(); // 004229B8
    void executePick(); // 00422B8C
    void enterDrag(); // 00422954
    void executeDrag(); // 00422A48
    void enterDrop(); // 00422978
    void executeDrop(); // 00422AB4
    void enterEnd(); // 00422950
    void executeEnd(); // 00422A44

    StateMachine<ItemDrag> mStateMachine; // 20
    ItemIcon mIcon; // 44
    LayoutAnim mStateAnim; // 94
    LayoutAnim mTouchAnim; // A0
    f32 mTargetX; // AC
    f32 mTargetY; // B0
    s8 mItem; // B4
    u8 unkB5[0x3];
};
