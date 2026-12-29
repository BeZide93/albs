#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class ItemMenu;
class ItemSlider;
struct S_C_006F0CD4_20;

// 0x4 bytes, as far as is known
struct S_C_006F0CD4_20
{
    u8 unk0[0x4];
};

// Sets how many rows of items are in the shortcut list.
// 0x7c bytes
class ItemSlider : public LayoutWidget
{
public:
    enum State {
        cState_Invalid = 0,
        cState_Open = 1,
        cState_Idle = 2,
        cState_Push = 3,
        cState_Move = 4,
        cState_Reset = 5,
        cState_Demo = 6,
    };

    SEAD_RTTI_OVERRIDE(ItemSlider, LayoutWidget);
    ItemSlider(AnimLayout* parent, const sead::SafeString& name, ItemMenu* menu); // 00425388
    virtual void startIn(); // 00424DD8 v14
    virtual void updateWait(); // 00424D60 v28
    void enterInvalid(); // 00425010
    void executeInvalid(); // 00424E10
    void enterOpen(); // 00424FAC
    void executeOpen(); // 0042533C
    void enterIdle(); // 00424F2C
    void executeIdle(); // 004251BC
    void enterPush(); // 00424FBC
    void executePush(); // 00425364
    void enterMove(); // 00424F54
    void executeMove(); // 004251EC
    void exitMove(s32 next); // 00424E98
    void enterReset(); // 00424FE4
    void executeReset(); // 00424CC4
    void enterDemo(); // 00424EF0
    void executeDemo(); // 00425054
    void exitDemo(s32 next); // 00424E14

    StateMachine<ItemSlider> mStateMachine; // 20
    ItemMenu* mMenu; // 44
    LayoutAnim mAnim; // 48
    f32 mPositions[5]; // 54
    f32 mTouchOffset; // 68
    f32 mStepWidth; // 6C
    f32 mDemoTouchX; // 70
    f32 mDemoSpeed; // 74
    u8 mIndex; // 78
    bool mIsEnabled; // 79
    u8 unk7A[0x2];
};
