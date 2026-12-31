#pragma once

#include "Layout/ItemIconKind.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SelectButtonBase.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class AnimLayout;
class ItemIcon;

// A button of the window in which one sets up the own Shadow Link: it shows an item, and Up and Down go through the items the player has.
// 0x148 bytes
class ShadowLinkItemButton : public SelectButtonBase
{
public:
    enum State {
        cState_Idle = 0,
        cState_PlayAnim = 1,
        cState_SelectItem = 2,
        cState_Scroll = 3,
    };

    SEAD_RTTI_OVERRIDE(ShadowLinkItemButton, SelectButtonBase);
    ShadowLinkItemButton(); // 003B68CC
    virtual bool isInDone(); // 003B5FF0 v18
    virtual void startWait(); // 003B609C v24
    virtual void updateWait(); // 003B5F78 v28
    virtual void onHidden(); // 003B68B0 v34
    virtual bool isPressed(); // 0055FB10 v3C
    virtual bool isReady(); // 0055F8F4 v40
    virtual void setSelected(s32 isSelected); // 003B6174 v44
    virtual void select(); // 003B6214 v48
    virtual void deselect(); // 003B633C v4C
    virtual void press(); // 003B60E0 v50
    virtual bool isIdle(); // 0051D5C4 v54
    virtual bool isFixed(); // 0051D5BC v58
    void enterIdle(); // 003B6290
    void executeIdle(); // 003B68C8
    void enterPlayAnim(); // 003B6668
    void executePlayAnim(); // 003B6294
    void enterSelectItem(); // 003B6694
    void executeSelectItem(); // 003B638C
    void enterScroll(); // 003B637C
    void executeScroll(); // 003B60B8
    void setItems(ItemIconLevels* levels); // 003B672C
    void selectItem(ItemIconKind iconKind); // 0031B390
    void updateTouch(); // 003B5FF8
    void setVisible(s32 isVisible); // 003B62F0
    bool isChanged(); // 0055F908
    void create(AnimLayout* parent, const sead::SafeString& name, bool isShoulderButton, u8 priority); // 003B5E14

    StateMachine<ShadowLinkItemButton> mStateMachine; // 20
    ItemIcon* mItemIcon; // 44
    LayoutAnim mButtonAnim; // 48
    LayoutAnim mLoopAnim; // 54
    LayoutAnim mScrollAnim; // 60
    ItemIconLevels mItemLevels; // 6C
    u8 mItems[32]; // 120
    s8 mItemNum; // 140
    s8 mPrevItemIndex; // 141
    s8 mItemIndex; // 142
    s8 mOtherItemIndex; // 143
    u8 mButtonState; // 144
    bool mIsItemChangeable; // 145
    u8 unk146[0x2];
};
