#include "Layout/ToggleButton.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/DungeonMapArrowButton.hpp"
#include "Menu/DungeonMapFloorButton.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void DungeonMap::exitFloorUp(s32 next)
{
    s32 v16;
    u16* p3;
    s32 i = 0;
    s32 v = (s8)((u8)mSelectedFloor + 1);
    mSelectedFloor = v;
    if (v == 0) mSelectedFloor = 1;
    s32 v2 = (s8)((u8)mShownTopFloor + 1);
    mShownTopFloor = v2;
    if (v2 == 0) mShownTopFloor = 1;
    s32 v3 = (s8)((u8)mShownBottomFloor + 1);
    mShownBottomFloor = v3;
    if (v3 == 0) mShownBottomFloor = 1;
    do {
        DungeonMapFloorButton** p = &mFloorButtons[safeIndex(i, 4)];
        if (*p) {
            s8 shownBottomFloor = mShownBottomFloor;
            if (shownBottomFloor >= 0 || shownBottomFloor + i < 0) {
                DungeonMapFloorButton* button = mFloorButtons[safeIndex(i, 4)];
                button->mFloor = shownBottomFloor + i;
                button->updateFloorText();
            } else {
                DungeonMapFloorButton* button2 = mFloorButtons[safeIndex(i, 4)];
                button2->mFloor = shownBottomFloor + i + 1;
                button2->updateFloorText();
            }
        }
        i++;
    } while (i < 4);
    updateFloorIcons();
    showSelectedFloor();
    for (s32 j = 0; j < 4; j++) {
        DungeonMapFloorButton** p2 = &mFloorButtons[safeIndex(j, 4)];
        if (*p2) {
            s8 selectedFloor = mSelectedFloor;
            s32 floor = (s8)mFloorButtons[safeIndex(j, 4)]->mFloor;
            if (selectedFloor != floor) {
                if (selectedFloor + 1 != floor && (floor != 1 || selectedFloor != -1)) goto L78;
                DungeonMapFloorButton* nextButton = mFloorButtons[safeIndex(j, 4)];
                nextButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOff);
                if (nextButton->mIsTouchDisabled) goto L78;
                TouchArea* touchArea = nextButton->mTouchArea;
                touchArea->mFlags |= 64;
                nextButton->mTouchArea->reset();
                TouchArea* touchArea2 = nextButton->mTouchArea;
                p3 = &touchArea2->mFlags;
                v16 = touchArea2->mFlags | 2;
            } else {
                DungeonMapFloorButton* selectedButton = mFloorButtons[safeIndex(j, 4)];
                selectedButton->mStateMachine.change(DungeonMapFloorButton::cState_CheckOn);
                TouchArea* touchArea3 = selectedButton->mTouchArea;
                touchArea3->mFlags &= ~64;
                selectedButton->mTouchArea->reset();
                TouchArea* touchArea4 = selectedButton->mTouchArea;
                p3 = &touchArea4->mFlags;
                v16 = touchArea4->mFlags & ~2;
            }
            *p3 = v16;
        }
    L78:;
    }
    mDownButton->enable(!mIsTouchDisabled ? 1 : 0);
}
