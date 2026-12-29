#pragma once

#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class DungeonMapFloorButton;
class GameTextBox;
struct S_C_006F3424_80;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_C_006F3424_80
{
    u8 unk0[0x4];
};

// A floor in the list next to the map of a dungeon.
// 0xb8 bytes
class DungeonMapFloorButton : public LayoutWidget
{
public:
    enum State {
        cState_CheckOff = 0,
        cState_CheckOnAnim = 1,
        cState_CheckOn = 2,
        cState_CheckOffAnim = 3,
    };

    SEAD_RTTI_OVERRIDE(DungeonMapFloorButton, LayoutWidget);
    DungeonMapFloorButton(AnimLayout* parent, const sead::SafeString& name, s32 floor, s32 isOn); // 004764BC
    virtual void startIn(); // 00475FD4 v14
    virtual void startWait(); // 00475F78 v24
    virtual void updateWait(); // 00475F00 v28
    virtual void onHidden(); // 00476484 v34
    void executeCheckOff(); // 00475FDC
    void enterCheckOff(); // 00476180
    void updateFloorText(); // 004762C4
    void enterCheckOnAnim(); // 004761F8
    void executeCheckOnAnim(); // 00476078
    void enterCheckOn(); // 004760EC
    void executeCheckOn(); // 00475FD8
    void enterCheckOffAnim(); // 00476290
    void executeCheckOffAnim(); // 00476138

    LayoutAnim mDecideAnim; // 20
    LayoutAnim mTouchDecideAnim; // 2C
    LayoutAnim mCheckOffAnim; // 38
    LayoutAnim mTouchOnAnim; // 44
    LayoutAnim mTouchOffAnim; // 50
    LayoutAnim mIconAnim; // 5C
    LayoutAnim mSelectedLoopAnim; // 68
    LayoutAnim mLinkColorAnim; // 74
    StateMachine<DungeonMapFloorButton> mStateMachine; // 80
    GameTextBox* mFloorText; // A4
    nw::lyt::Pane* mTouchPane; // A8
    nw::lyt::Pane* mIconPane; // AC
    s32 mFloor; // B0
    bool mIsDecided; // B4
    bool mIsTouchDisabled; // B5
    u8 unkB6[0x2];
};

extern sead::SafeString sFloorButtonTextPaneName;
