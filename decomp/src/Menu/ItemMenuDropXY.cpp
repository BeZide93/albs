#include "Menu/ItemMenuDropXY.hpp"

#include "Layout/InOutWidget.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemDragTypes.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/ItemPanelTypes.hpp"
#include "Menu/ItemSliderTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ItemMenu::executeStepConfig()
{
    if ((u8)mSlider->mStateMachine.mState != 4) {
        updateShortCut();
        mStepMachine.change(0);
    }
}

// The dragged item has reached X or Y: the button takes it, and what was on that button goes to the other one or back to its panel.
void ItemMenu::executeStepDropXY()
{
    ItemDrag* drag = mDrag;
    if ((u8)drag->mStateMachine.mState == 4) {
        s32 isYSet = 0;
        s8 selected = mSelected;
        s32 isXSet = isYSet;
        s32 oldItemPanel = -1;
        if (selected == 0x14) {
            s8 item = drag->mItem;
            s8 item2 = mButtonX->mItem;
            if (item2 != item) {
                ItemButton* buttonY3 = mButtonY;
                if (buttonY3->mItem != item) {
                    if (item2 != -1) oldItemPanel = (s8)getItemPanelIndex(item2);
                } else {
                    buttonY3->mIcon.setItem(item2, 1);
                    buttonY3->mItem = item2;
                }
                ItemButton* buttonX2 = mButtonX;
                s8 item6 = mDrag->mItem;
                buttonX2->mIcon.setItem(item6, 0);
                buttonX2->mItem = item6;
                ItemButton* buttonX3 = mButtonX;
                if (buttonX3->mStateMachine.mState >= 8) buttonX3->mStateMachine.change(ItemButton::cState_Set);
                isXSet = 1;
                goto L59;
            }
        }
        if (selected == 0x15) {
            s8 item3 = drag->mItem;
            s8 item4 = mButtonY->mItem;
            if (item4 != item3) {
                ItemButton* buttonX = mButtonX;
                if (buttonX->mItem != item3) {
                    if (item4 != -1) oldItemPanel = (s8)getItemPanelIndex(item4);
                } else {
                    buttonX->mIcon.setItem(item4, 1);
                    buttonX->mItem = item4;
                }
                ItemButton* buttonY = mButtonY;
                s8 item5 = mDrag->mItem;
                buttonY->mIcon.setItem(item5, 0);
                buttonY->mItem = item5;
                ItemButton* buttonY2 = mButtonY;
                if (buttonY2->mStateMachine.mState >= 8) buttonY2->mStateMachine.change(ItemButton::cState_Set);
                isYSet = 1;
            }
        }
    L59:;
        s32 i = mGrabbed;
        if (i == 0x14 || i == 0x15) {
            s8 item7 = mDrag->mItem;
            if (item7 != -1) {
                for (i = 0; i < 0x14; i++) {
                    ItemPanel** panels = &mPanels[safeIndex(i, 0x14)];
                    if ((*panels)->mItem == item7) goto L6D;
                }
            }
            i = -1;
        }
    L6D:;
        mSelected = i;
        setCursorPane(-1);
        mGrabbed = oldItemPanel;
        if ((isXSet | isYSet) == 0) {
            mStepMachine.change(5);
            return;
        }
        mDrag->mStateMachine.change(ItemDrag::cState_Idle);
        mStepMachine.change(4);
    }
}
