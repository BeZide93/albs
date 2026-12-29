#pragma once

#include "Hud/ShortCutInput.hpp"
#include "Hud/ShortCutItem.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ItemShortCut;
class ItemShortCutPanel;
struct S_0045F6F8_A8;
struct S_0045F6F8_B0;
struct S_00460710;

// 0x80 bytes, as far as is known
struct S_0045F6F8_A8
{
    u8 unk0[0x7e];
    u16 unk7E; // 7E
};

// 0x80 bytes, as far as is known
struct S_0045F6F8_B0
{
    u8 unk0[0x7e];
    u16 unk7E; // 7E
};

// 0x28 bytes, as far as is known
struct S_00460710
{
    ItemShortCutPanel* unk0; // 0
    u8 unk4[0x1a];
    u16 unk1E; // 1E
    u8 unk20[0x5];
    s8 unk25; // 25
    u8 unk26[0x2];
};

// The bar in which an item for X or Y can be picked during play without opening the item screen.
// 0x128 bytes
class ItemShortCut : public LayoutWindow
{
public:
    enum State {
        cState_Hold = 0,
        cState_Up = 1,
        cState_Down = 2,
        cState_Decide = 3,
    };

    SEAD_RTTI_OVERRIDE(ItemShortCut, LayoutWindow);
    ItemShortCut(); // 0046081C
    virtual void startIn(); // 0045F690 v14
    virtual void updateWait(); // 0045F614 v28
    virtual void onHidden(); // 0046017C v34
    void enterHold(); // 0045FBC0
    void executeHold(); // 00460710
    void enterUp(); // 0045F8B8
    void executeUp(); // 0045FE0C
    void enterDown(); // 0045FA3C
    void executeDown(); // 00460554
    void enterDecide(); // 0045FBD0
    void executeDecide(); // 0045F8B4
    bool decide(); // 0045FCA4
    void close(); // 0045F574
    void setInput(ShortCutInput input, bool isRolling); // 0045F6B0
    void queueStep(ShortCutInput input); // 0045F6F8
    void updatePanels(); // 0045F76C
    void playMoveSE(); // 0045FCE4
    void startClose(); // 0045FDF0
    void open(s8 button); // 0046019C
    void setItems(sead::PtrArrayImpl* items, bool isLong); // 0045FFD4

    StateMachine<ItemShortCut> mStateMachine; // 74
    ItemShortCutPanel* mPanels[11]; // 98
    ShortCutItem* mItems; // C4
    s32 mItemNumMax; // C8
    s32 mFirstItem; // CC
    s32 mItemNum; // D0
    ShortCutItem mItemBuffer[21]; // D4
    u8 unkFE[0x2];
    LayoutAnim mScrollAnim; // 100
    LayoutAnim mDecideAnim; // 10C
    s8 mButtonItem; // 118
    s8 mOtherButtonItem; // 119
    s8 mButton; // 11A
    s8 mOtherButton; // 11B
    ShortCutInput mInput; // 11C
    u8 unk11D[0x1];
    s16 mRepeatDelay; // 11E
    u8 unk120[0x4];
    s8 mSelectedItem; // 124
    s8 mQueuedSteps; // 125
    bool mIsRolling; // 126
    bool mIsFast; // 127
};

f32 semitonesToPitch(f32 semitones); // 0014A124
