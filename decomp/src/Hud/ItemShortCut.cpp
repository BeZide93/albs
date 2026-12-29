#include "Hud/ItemShortCut.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/ItemShortCutPanel.hpp"
#include "Hud/MainGameScene.hpp"
#include "Hud/ShortCutInput.hpp"
#include "Hud/ShortCutItem.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundHandle.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern f32 sPitchTable[721];
extern f32 sShortCutMovePitches[5];
extern s32 data_006A63DC;
extern s32 data_006A63E0;
extern s32 data_006A63F4;
extern s32 data_006A63F8;

// From a table with ten steps per semitone, three octaves up and down.
f32 semitonesToPitch(f32 semitones)
{
    s32 v = (s16)toInt(semitones * 10.0f) + 0x168;
    if (v < 0) {
        v = 0;
    } else if (v > 0x2D0) {
        v = 0x2D0;
    }
    return sPitchTable[v];
}

void SoundHandle::setPitch(f32 semitones)
{
    if (!mSndObj) return;
    f32 x = semitonesToPitch(semitones);
    mSndObj->setPitch(x);
}

// Once the item buttons are gone, their place is taken by what is shown while the bar is open.
void MainSystemBase::playShortCutIn()
{
    mItemAnim.mLayout = mLayout;
    mItemAnim.mIndex = 0x11;
    mItemAnim.mMode = 0;
    s32 v = data_006A63F4;
    s32 v2 = data_006A63F8;
    mAnimDelegate.mOwner = this;
    mAnimDelegate.mFunction[0] = v;
    mAnimDelegate.mFunction[1] = v2;
    mShowAnim = &mItemAnim;
    mShowDelegate = &mAnimDelegate;
    if (&mItemAnim) mItemAnim.play(1.0f);
    mAnimStep = 1;
}

void MainSystemBase::startItemShortCut()
{
    hideButtons();
    hideRupeesAndBButton();
    s32 v5 = data_006A63DC;
    s32 v6 = data_006A63E0;
    mAnimDelegate.mOwner = this;
    mAnimDelegate.mFunction[0] = v5;
    mAnimDelegate.mFunction[1] = v6;
    mShowAnim = &mItemAnim;
    mShowDelegate = &mAnimDelegate;
    if (&mItemAnim) mItemAnim.play(1.0f);
    mAnimStep = 1;
}

void ItemShortCut::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mInput = cShortCutInput_None;
}

void ItemShortCut::startIn()
{
    InOutWidget::startIn();
    mScrollAnim.showFirstFrame();
    mDecideAnim.showLastFrame();
}

void ItemShortCut::setInput(ShortCutInput input, bool isRolling)
{
    mInput = input;
    mIsRolling = isRolling;
    if (input == cShortCutInput_Up) {
        if (mQueuedSteps <= 0) return;
    } else if (input != cShortCutInput_Down || mQueuedSteps >= 0) {
        return;
    }
    mQueuedSteps = 0;
    mIsFast = false;
}

void ItemShortCut::queueStep(ShortCutInput input)
{
    s32 v;
    s8 queuedSteps = mQueuedSteps;
    if (input == cShortCutInput_Up) {
        if ((u16)mPanels[4]->mStateAnim.mIndex != 2) goto L13;
        v = queuedSteps - 1;
    } else {
        if (input != cShortCutInput_Down || (u16)mPanels[6]->mStateAnim.mIndex != 2) goto L13;
        v = queuedSteps + 1;
    }
    mQueuedSteps = v;
L13:;
    s8 queuedSteps2 = mQueuedSteps;
    if ((queuedSteps2 ^ queuedSteps2 >> 0x1F) - (queuedSteps2 >> 0x1F) > 1) mIsFast = true;
    mInput = (ShortCutInput)0;
    mIsRolling = false;
}

void ItemShortCut::updatePanels()
{
    ShortCutItem* items;
    ShortCutItem* items3;
    s32 i = 0;
    s32 j = mSelectedItem - 5;
    if (j < 0) j += mItemNum;
    do {
        s32 itemNum = mItemNum;
        ItemShortCutPanel** p = &mPanels[i];
        if ((u32)itemNum <= (u32)j) {
            items = mItems;
        } else {
            s32 itemNumMax = mItemNumMax;
            ShortCutItem* items2 = mItems;
            s32 position = mFirstItem + j;
            if (itemNumMax <= position) position -= itemNumMax;
            items = &items2[position];
        }
        if ((u32)itemNum <= (u32)j) {
            items3 = mItems;
        } else {
            s32 itemNumMax2 = mItemNumMax;
            ShortCutItem* items4 = mItems;
            s32 position2 = mFirstItem + j;
            if (itemNumMax2 <= position2) position2 -= itemNumMax2;
            items3 = &items4[position2];
        }
        ItemShortCutPanel* panel = *p;
        s8 item = items->mItem;
        bool isValid = items3->mIsValid;
        panel->mIcon.setItem(item, 0);
        panel->mItem = item;
        panel->mStateAnim.mLayout = panel->mLayout;
        panel->mStateAnim.mIndex = item != -1 || isValid ? 2 : 3;
        panel->mStateAnim.mMode = 0;
        panel->mStateAnim.play(1.0f);
        panel->mScrollAnim.stop();
        panel->mScrollAnim.mLayout = panel->mLayout;
        panel->mScrollAnim.mIndex = 0;
        panel->mScrollAnim.mMode = 2;
        panel->mScrollAnim.play(1.0f);
        panel->mScrollAnim.finish();
        j++;
        i++;
        if (j >= mItemNum) j = 0;
    } while (i != 0xB);
}

void ItemShortCut::executeDecide()
{

}

void ItemShortCut::enterUp()
{
    mScrollAnim.stop();
    f32 x5 = 1.0f;
    if (!mIsRolling && !mIsFast) {
        mRepeatDelay = 5;
        mScrollAnim.mLayout = mLayout;
        mScrollAnim.mIndex = 1;
        mScrollAnim.mMode = 0;
        mScrollAnim.play(x5);
        ItemShortCutPanel* panels = mPanels[4];
        panels->mScrollAnim.stop();
        panels->mScrollAnim.mLayout = panels->mLayout;
        panels->mScrollAnim.mIndex = 0;
        panels->mScrollAnim.mMode = 0;
        panels->mScrollAnim.play(x5);
        ItemShortCutPanel* panels2 = mPanels[5];
        panels2->mScrollAnim.stop();
        panels2->mScrollAnim.mLayout = panels2->mLayout;
        panels2->mScrollAnim.mIndex = 0;
        panels2->mScrollAnim.mMode = 2;
        panels2->mScrollAnim.play(x5);
    } else {
        mRepeatDelay = 0;
        mScrollAnim.mLayout = mLayout;
        mScrollAnim.mIndex = 3;
        mScrollAnim.mMode = 0;
        if (mIsFast) x5 = 3.0f;
        mScrollAnim.play(x5);
        ItemShortCutPanel* panels3 = mPanels[4];
        panels3->mScrollAnim.stop();
        panels3->mScrollAnim.mLayout = panels3->mLayout;
        panels3->mScrollAnim.mIndex = 1;
        panels3->mScrollAnim.mMode = 0;
        panels3->mScrollAnim.play(x5);
        ItemShortCutPanel* panels4 = mPanels[5];
        panels4->mScrollAnim.stop();
        panels4->mScrollAnim.mLayout = panels4->mLayout;
        panels4->mScrollAnim.mIndex = 1;
        panels4->mScrollAnim.mMode = 2;
        panels4->mScrollAnim.play(x5);
    }
    s8 queuedSteps = mQueuedSteps;
    if (queuedSteps < 0) mQueuedSteps = queuedSteps + 1;
}

void ItemShortCut::enterDown()
{
    mScrollAnim.stop();
    f32 x5 = 1.0f;
    if (!mIsRolling && !mIsFast) {
        mRepeatDelay = 5;
        mScrollAnim.mLayout = mLayout;
        mScrollAnim.mIndex = 2;
        mScrollAnim.mMode = 0;
        mScrollAnim.play(x5);
        ItemShortCutPanel* panels = mPanels[6];
        panels->mScrollAnim.stop();
        panels->mScrollAnim.mLayout = panels->mLayout;
        panels->mScrollAnim.mIndex = 0;
        panels->mScrollAnim.mMode = 0;
        panels->mScrollAnim.play(x5);
        ItemShortCutPanel* panels2 = mPanels[5];
        panels2->mScrollAnim.stop();
        panels2->mScrollAnim.mLayout = panels2->mLayout;
        panels2->mScrollAnim.mIndex = 0;
        panels2->mScrollAnim.mMode = 2;
        panels2->mScrollAnim.play(x5);
    } else {
        mRepeatDelay = 0;
        mScrollAnim.mLayout = mLayout;
        mScrollAnim.mIndex = 4;
        mScrollAnim.mMode = 0;
        if (mIsFast) x5 = 3.0f;
        mScrollAnim.play(x5);
        ItemShortCutPanel* panels3 = mPanels[6];
        panels3->mScrollAnim.stop();
        panels3->mScrollAnim.mLayout = panels3->mLayout;
        panels3->mScrollAnim.mIndex = 1;
        panels3->mScrollAnim.mMode = 0;
        panels3->mScrollAnim.play(x5);
        ItemShortCutPanel* panels4 = mPanels[5];
        panels4->mScrollAnim.stop();
        panels4->mScrollAnim.mLayout = panels4->mLayout;
        panels4->mScrollAnim.mIndex = 1;
        panels4->mScrollAnim.mMode = 2;
        panels4->mScrollAnim.play(x5);
    }
    s8 queuedSteps = mQueuedSteps;
    if (queuedSteps > 0) mQueuedSteps = queuedSteps - 1;
}

void ItemShortCut::enterHold()
{
    field<u16>(this, 0x120) = 0;
}

void ItemShortCut::enterDecide()
{
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    s8 item = mPanels[5]->mItem;
    sPlayerMgr2->setButtonItem(mButton, item);
    s8 otherButtonItem = mOtherButtonItem;
    if (otherButtonItem == item && item != -1) otherButtonItem = mButtonItem;
    sPlayerMgr2->setButtonItem(mOtherButton, otherButtonItem);
    mDecideAnim.play(1.0f);
    sMenuMgr->mCounterDisplay->mStateMachine.change(2);
    sMenuMgr->onItemShortCutClose();
    playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_DECIDE"), NULL);
}

void ItemShortCut::playMoveSE()
{
    ShortCutItem* items;
    ShortCutItem* items2;
    f32 pitch;
    SoundHandle handle;
    if (playSE(sead::SafeString("SE_S_ITEM_SHORT_CUT_MOVE"), &handle) != 0) {
        s32 itemNum = mItemNum;
        s8 selectedItem = mSelectedItem;
        if ((u32)itemNum <= (u32)selectedItem) {
            items = mItems;
        } else {
            s32 itemNumMax = mItemNumMax;
            s32 position = mFirstItem + selectedItem;
            if (itemNumMax <= position) position -= itemNumMax;
            items = &mItems[position];
        }
        s8 item = items->mItem;
        if ((u32)itemNum <= (u32)selectedItem) {
            items2 = mItems;
        } else {
            s32 itemNumMax2 = mItemNumMax;
            s32 position2 = mFirstItem + selectedItem;
            if (itemNumMax2 <= position2) position2 -= itemNumMax2;
            items2 = &mItems[position2];
        }
        if (items2->mIsValid && item >= 0) {
            s32 v4 = (s32)(((s64)0x66666667 * selectedItem) >> 32);
            s32 v5 = -((v4 >> 1) - (v4 >> 0x1F));
            pitch = sShortCutMovePitches[selectedItem + v5 * 5];
        } else {
            pitch = -5.0f;
        }
        handle.setPitch(pitch);
    }
}

void ItemShortCut::startClose()
{
    requestClose();
    sMenuMgr->endItemShortCut();
}

void ItemShortCut::onHidden()
{
    mStateMachine.change(cState_Hold);
    InOutWidget::onHidden();
}

void ItemShortCut::open(s8 button)
{
    nw::lyt::Pane* buttonPane;
    ShortCutItem* items;
    ShortCutItem* items2;
    nw::lyt::Pane* oldButtonPane;
    if ((u8)mState != 0 || (u8)mNextState != 0) return;
    s32 itemNum = mItemNum;
    s32 index = itemNum - 1;
    if (itemNum - 1 >= 0) {
        do {
            s32 itemNum2 = mItemNum;
            if ((u32)itemNum2 <= (u32)index) {
                items = mItems;
            } else {
                s32 itemNumMax = mItemNumMax;
                s32 position = mFirstItem + index;
                if (itemNumMax <= position) position -= itemNumMax;
                items = &mItems[position];
            }
            if (items->mItem != -1) {
                if ((u32)itemNum2 <= (u32)index) {
                    items2 = mItems;
                } else {
                    s32 itemNumMax2 = mItemNumMax;
                    s32 position2 = mFirstItem + index;
                    if (itemNumMax2 <= position2) position2 -= itemNumMax2;
                    items2 = &mItems[position2];
                }
                if (getItemLevel(items2->mItem) == 0) {
                    s32 itemNum3 = mItemNum;
                    if (itemNum3 > 0) {
                        s32 to = index;
                        if (index >= 0 && itemNum3 > index) {
                            if (itemNum3 - 1 > to) {
                                do {
                                    s32 firstItem = mFirstItem;
                                    s32 itemNumMax3 = mItemNumMax;
                                    s32 from = to + 1;
                                    s32 toPosition = firstItem + to;
                                    if (itemNumMax3 <= toPosition) toPosition -= itemNumMax3;
                                    s32 fromPosition = firstItem + from;
                                    if (itemNumMax3 <= fromPosition) fromPosition -= itemNumMax3;
                                    ShortCutItem* items3 = mItems;
                                    to++;
                                    field<u16>(items3, toPosition * 2) = field<u16>(items3, fromPosition * 2);
                                } while (mItemNum - 1 > to);
                            }
                            mItemNum--;
                        }
                    }
                }
            }
            index--;
        } while (index >= 0);
    }
    s8 button2 = mButton;
    if (button2 != button) {
        if (button2 == 2) {
            oldButtonPane = mLayout->findPane("P_XbtnIcon_00");
        } else {
            if (button2 != 1) goto L6C;
            oldButtonPane = mLayout->findPane("P_YbtnIcon_00");
        }
        if (oldButtonPane) {
            u8 flags = oldButtonPane->mFlags;
            if ((flags & 1) != 0) oldButtonPane->mFlags = flags & 0xFE;
        }
    L6C:;
        if (button == 2) {
            buttonPane = mLayout->findPane("P_XbtnIcon_00");
        } else {
            if (button != 1) goto L86;
            buttonPane = mLayout->findPane("P_YbtnIcon_00");
        }
        if (buttonPane) {
            u8 flags2 = buttonPane->mFlags;
            AnimLayout* layout = mLayout;
            if ((flags2 & 1) == 0) {
                buttonPane->mFlags = flags2 & 0xFE | 1;
                layout->mFlags |= 2;
            }
        }
    L86:;
        mButton = button;
        if (button != 2) {
            mOtherButton = 2;
        } else {
            mOtherButton = 1;
        }
    }
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    mButtonItem = sPlayerMgr2->getButtonItem(mButton);
    mOtherButtonItem = sPlayerMgr2->getButtonItem(mOtherButton);
    sPlayerMgr2->setButtonItem(mButton, -1);
    sPlayerMgr2->setButtonItem(mOtherButton, -1);
    s32 i = 0;
    mSelectedItem = mItemNum - 1;
    s32 itemNum4 = mItemNum;
    if (itemNum4 != 0) {
        s32 firstItem2 = mFirstItem;
        s8 buttonItem3 = mButtonItem;
        for (;;) {
            s32 itemNumMax4 = mItemNumMax;
            s32 position3 = firstItem2 + i;
            if (itemNumMax4 <= position3) position3 -= itemNumMax4;
            if (mItems[position3].mItem == buttonItem3) break;
            i++;
            if (&mItems == &mItems && i == itemNum4) goto LBF;
        }
        mSelectedItem = i;
    }
LBF:;
    updatePanels();
    ItemShortCutPanel* middlePanel = mPanels[5];
    middlePanel->mScrollAnim.stop();
    middlePanel->mScrollAnim.mLayout = middlePanel->mLayout;
    middlePanel->mScrollAnim.mIndex = 0;
    middlePanel->mScrollAnim.mMode = 0;
    middlePanel->mScrollAnim.play(1.0f);
    middlePanel->mScrollAnim.finish();
    field<u16>(this, 0x122) = 0x12C;
    mQueuedSteps = 0;
    mIsFast = false;
    requestIn();
    sMenuMgr->mCounterDisplay->mStateMachine.change(1);
    sMenuMgr->onItemShortCutOpen();
    sMenuMgr->startItemShortCut();
}

void ItemShortCut::executeDown()
{
    AnimLayout* layout = mLayout;
    s16 index = mScrollAnim.mIndex;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    if (!tracks->mIsLoop) {
        if (!(tracks->mRate >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        s32 v = (s8)((u8)mSelectedItem + 1);
        mSelectedItem = v;
        if (v >= mItemNum) mSelectedItem = 0;
        updatePanels();
        ItemShortCutPanel* panels = mPanels[6];
        panels->mScrollAnim.stop();
        panels->mScrollAnim.mLayout = panels->mLayout;
        panels->mScrollAnim.mIndex = 0;
        panels->mScrollAnim.mMode = 2;
        panels->mScrollAnim.play(1.0f);
        panels->mScrollAnim.finish();
        ItemShortCutPanel* panels2 = mPanels[5];
        panels2->mScrollAnim.stop();
        panels2->mScrollAnim.mLayout = panels2->mLayout;
        panels2->mScrollAnim.mIndex = 0;
        panels2->mScrollAnim.mMode = 0;
        panels2->mScrollAnim.play(1.0f);
        panels2->mScrollAnim.finish();
        mScrollAnim.showFirstFrame();
        if ((u16)mPanels[6]->mStateAnim.mIndex != 2 && mQueuedSteps > 0) {
            mQueuedSteps = 0;
        } else if ((u8)mQueuedSteps != 0) {
            goto L55;
        }
        mIsFast = false;
    L55:;
        playMoveSE();
        if ((mInput != cShortCutInput_Down || (u16)mRepeatDelay != 0 || (u16)mPanels[6]->mStateAnim.mIndex != 2) && mQueuedSteps <= 0) {
            mStateMachine.change(cState_Hold);
            return;
        }
        mStateMachine.change(cState_Down);
    }
}

void ItemShortCut::executeHold()
{
    if ((s32)(mStateMachine.mTimer & 1) != 0) {
        for (s32 i = 0; i != 0xB; i++) {
            ItemShortCutPanel* panels = mPanels[i];
            s8 item = panels->mItem;
            if ((u32)(item - 0x12) <= 4) panels->mIcon.setItem(item, 0);
        }
    }
    LayoutAnim* index = &mScrollAnim;
    s8 v3 = field<s8>(index, 0x25);
    if (v3 != 0) field<u16>(index, 0x1E) = 0;
    s16 v4 = field<s16>(index, 0x1E);
    if (v4 > 0) {
        field<u16>(index, 0x1E) = v4 - 1;
    } else {
        ShortCutInput input = mInput;
        index = (LayoutAnim*)&mPanels[4];
        if (input != cShortCutInput_Up || field<u16>(field<s32>(index, 0x0), 0x7E) != 2) {
            if (input != cShortCutInput_Down || (u16)mPanels[6]->mStateAnim.mIndex != 2) {
                if (v3 < 0) {
                    index = (LayoutAnim*)field<u16>(field<s32>(index, 0x0), 0x7E);
                    if ((u32)(s32)index == (u32)2) {
                        mIsRolling = false;
                        goto L29;
                    }
                }
                if (v3 <= 0) return;
                index = (LayoutAnim*)(u16)mPanels[6]->mStateAnim.mIndex;
                if ((u32)(s32)index != (u32)2) return;
                mIsRolling = false;
            }
            mStateMachine.change(cState_Down);
            return;
        }
    L29:;
        mStateMachine.change(cState_Up);
    }
}

ItemShortCut::ItemShortCut()
    : LayoutWindow(0)
{
    s32 b70[4];
    s32 b50[7];
    s32 i = 0;
    mStateMachine.mOwner = (ItemShortCut*)i;
    mStateMachine.mEnter = (StateMachine<ItemShortCut>::Enter*)i;
    mStateMachine.mExecute = (StateMachine<ItemShortCut>::Execute*)i;
    mStateMachine.mExit = (StateMachine<ItemShortCut>::Exit*)i;
    mItems = (ShortCutItem*)i;
    mItemNumMax = i;
    mFirstItem = i;
    mItemNum = i;
    if (mItemBuffer) {
        mItems = &mItemBuffer[0];
        mItemNumMax = 0x15;
    }
    mScrollAnim.mMode = i;
    mScrollAnim.mIndex = -1;
    mScrollAnim.mFrame = 0.0f;
    mScrollAnim.mLayout = (AnimLayout*)i;
    mDecideAnim.mMode = i;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = (AnimLayout*)i;
    mButtonItem = -1;
    mOtherButtonItem = -1;
    mButton = 1;
    mOtherButton = 2;
    mInput = cShortCutInput_None;
    mRepeatDelay = i;
    field<u16>(this, 0x120) = i;
    field<u16>(this, 0x122) = 0x12C;
    mSelectedItem = i;
    mQueuedSteps = i;
    mIsRolling = i;
    mIsFast = i;
    new (b70) sead::SafeString("Gm_MainSystemItemT");
    init(*(sead::SafeString*)b70, (LayoutTextSearcher*)i);
    AnimLayout* layout = mLayout;
    layout->createTracks(7);
    layout->addTrack(i, "In", NULL);
    layout->addTrack(1, "ScrollT", NULL);
    layout->addTrack(2, "ScrollB", NULL);
    layout->addTrack(3, "RollT", NULL);
    layout->addTrack(4, "RollB", NULL);
    layout->addTrack(5, "Decide", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Panel_00"))->cstr()));
    layout->addTrack(6, "Out", NULL);
    mInLayout = layout;
    mInAnim = i;
    mInMode = i;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = layout;
    mOutAnim = 6;
    mOutMode = i;
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 5;
    mDecideAnim.mMode = i;
    field<s32>(b50, 0x4) = (s32)b50 + 0xC;
    field<s32>(b50, 0x8) = 16;
    field<u8>(b50, 0x1B) = i;
    field<u8>(b50, 0xC) = i;
    field<s32>(b50, 0x0) = (s32)data_006F5B94;
    do {
        ((sead::BufferedSafeString*)b50)->format("L_Panel_%02d", i);
        void* p = operator new(0x8C);
        field<s32>(b70, 0xC) = (s32)p;
        if (p) {
            const char* p2 = ((sead::SafeString*)b50)->cstr();
            ItemShortCutPanel* itemShortCutPanel = (ItemShortCutPanel*)field<s32>(b70, 0xC);
            new (itemShortCutPanel) ItemShortCutPanel(layout, p2);
            p = itemShortCutPanel;
        }
        mPanels[i] = (ItemShortCutPanel*)p;
        addWidget((Widget*)p);
        i++;
    } while (i != 0xB);
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Hold, "cState_Hold", &ItemShortCut::enterHold, &ItemShortCut::executeHold, NULL);
    mStateMachine.registerState(cState_Up, "cState_Up", &ItemShortCut::enterUp, &ItemShortCut::executeUp, NULL);
    mStateMachine.registerState(cState_Down, "cState_Down", &ItemShortCut::enterDown, &ItemShortCut::executeDown, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &ItemShortCut::enterDecide, &ItemShortCut::executeDecide, NULL);
    mStateMachine.change(cState_Hold);
}

void MenuMgr::onItemShortCutOpen()
{
    MainGameScene* mainGameScene = mMainGameScene;
    if (mainGameScene) mainGameScene->mGaugeFlags |= 1;
}

void MenuMgr::startItemShortCut()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->startItemShortCut();
}
