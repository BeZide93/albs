#include "Menu/WarpChoicesIcons.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionShapeTransform.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/MapIcon.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpChoices.hpp"
#include "Menu/WarpIcon.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void WarpChoices::enterPushed()
{
    setWindowFocusEnabled(sWindowFocusMgr, false);
    u8 balloonIndex = mBalloonIndex;
    mBalloons[safeIndex(balloonIndex, 2)]->requestClose();
}

void WarpChoices::executeFadeOutIcon()
{
    WarpBalloon* nextState;
    s32 isDone = 1;
    s32 i = 0;
    if (mNewPointFlag == -1) {
        do {
            WarpButton* button = mButtons[safeIndex(i, 0xD)];
            if ((u8)button->mState == 0 && (u8)button->mNextState == 0) {
                WarpButton** p = &mButtons[safeIndex(i, 0xD)];
                if ((*p)->mIndex > -1) mButtons[safeIndex(i, 0xD)]->mIndex = -1;
            } else {
                WarpButton* activeButton = mButtons[safeIndex(i, 0xD)];
                if ((u8)activeButton->mState == 3 && (u8)activeButton->mNextState == 3) mButtons[safeIndex(i, 0xD)]->requestOut();
                isDone = 0;
            }
            i++;
        } while (i < 0xD);
    } else {
        do {
            WarpIcon* icon = mNewPointIcons[safeIndex(i, 0xD)];
            if ((u8)icon->mState != 0 || (u8)icon->mNextState != 0) {
                WarpIcon* activeIcon = mNewPointIcons[safeIndex(i, 0xD)];
                if ((u8)activeIcon->mState == 3 && (u8)activeIcon->mNextState == 3) mNewPointIcons[safeIndex(i, 0xD)]->requestOut();
                isDone = 0;
            }
            i++;
        } while (i < 0xD);
    }
    for (s32 j = 0; j < 2; j++) {
        WarpBalloon* balloon = mBalloons[safeIndex(j, 2)];
        if ((u8)balloon->mState == 0) {
            nextState = (WarpBalloon*)(u8)balloon->mNextState;
            if (!nextState) goto L66;
        }
        nextState = mBalloons[safeIndex(j, 2)];
        if ((u8)nextState->mState == 3) {
            nextState = (WarpBalloon*)(u8)nextState->mNextState;
            if ((u32)(s32)nextState == (u32)3) {
                nextState = mBalloons[safeIndex(j, 2)];
                nextState->requestOut();
            }
        }
        isDone = 0;
    L66:;
    }
    if (isDone == 0) return;
    requestOut();
}

void WarpChoices::enterDecided()
{
    removeFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void WarpChoices::enterInvalid()
{

}

void WarpChoices::enterAddPoint()
{
    if ((u8)mStateMachine.mPrevState != cState_Invalid) return;
    showIcons();
}

void WarpChoices::enterSelected()
{
    AnimTouchButton* backButton = mBackButton;
    if ((u8)backButton->mState == 3 && (u8)backButton->mNextState == 3) {
        mBackInAnim.stop();
        mBackOutAnim.play(1.0f);
        mBackButton->requestOut();
    }
    AnimTouchButton* oKButton = mOKButton;
    if ((u8)oKButton->mState == 0 && (u8)oKButton->mNextState == 0) {
        mOKOutAnim.stop();
        mOKInAnim.play(1.0f);
        mOKButton->mNextState = 1;
    }
    AnimTouchButton* cancelButton = mCancelButton;
    if ((u8)cancelButton->mState == 0 && (u8)cancelButton->mNextState == 0) {
        mCancelOutAnim.stop();
        mCancelInAnim.play(1.0f);
        mCancelButton->mNextState = 1;
    }
    if ((u32)mIconNum <= 1) sMenuMgr->closeWarpPointArrows();
    mRepeatTimer = 0x14;
}

void WarpChoices::enterFadeOutIcon()
{
    s32 i = 0;
    if (mNewPointFlag != -1) {
        do {
            WarpIcon* icon = mNewPointIcons[safeIndex(i, 0xD)];
            if ((u8)icon->mState == 3 && (u8)icon->mNextState == 3) mNewPointIcons[safeIndex(i, 0xD)]->requestOut();
            i++;
        } while (i < 0xD);
    } else {
        do {
            WarpButton* button = mButtons[safeIndex(i, 0xD)];
            if ((u8)button->mState == 3 && (u8)button->mNextState == 3) mButtons[safeIndex(i, 0xD)]->requestOut();
            i++;
        } while (i < 0xD);
    }
    for (s32 j = 0; j < 2; j++) {
        WarpBalloon* balloon = mBalloons[safeIndex(j, 2)];
        if ((u8)balloon->mState == 3) {
            balloon = (WarpBalloon*)(u8)balloon->mNextState;
            if ((u32)(s32)balloon == (u32)3) {
                balloon = mBalloons[safeIndex(j, 2)];
                balloon->requestOut();
            }
        }
    }
}

void WarpChoices::showIcons()
{
    sead::PtrArrayImpl buttons;
    s32 buttonBuffer[14];
    WarpBalloon* balloon;
    WarpIcon* newIcon;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        s32 index = 1;
        mIconNum = 0;
        s32 count = index;
        mSortedIcons[0] = -1;
        do {
            mSortedIcons[index] = -1;
            count += 2;
            mSortedIcons[index + 1] = -1;
            index += 2;
        } while (count < 0xD);
        s32 hasIcons = sMapMgr2->getIcons(&mMapIcons, 1);
        if (hasIcons != 0) {
            void** ptrs = mMapIcons.mPtrs;
            s32 ptrNum = mMapIcons.mPtrNum;
            buttons.mPtrNum = 0;
            buttons.mPtrNumMax = 0;
            void** end = &ptrs[ptrNum];
            buttons.mPtrs = NULL;
            buttons.setBuffer(0xD, buttonBuffer);
            void** ptrs2 = mMapIcons.mPtrs;
            while (ptrs2 != end) {
                void* mapIcon = *ptrs2;
                if ((field<s32>(mapIcon, 0x14) & 0x200000) != 0) {
                    s32 newPointFlag = mNewPointFlag;
                    s32 iconNum = mIconNum;
                    if (newPointFlag == -1) {
                        WarpButton* button = mButtons[safeIndex(iconNum, 0xD)];
                        if ((u8)button->mState == 0 && (u8)button->mNextState == 0) {
                            f32 mapX = field<f32>(mapIcon, 0x0);
                            f32 mapZ = field<f32>(mapIcon, 0x8);
                            f32 paneX = 20.0f + mapX * 0.671875f;
                            WarpButton* newButton = mButtons[safeIndex(iconNum, 0xD)];
                            newButton->mMapPosition.x = mapX;
                            newButton->mMapPosition.y = mapZ;
                            s32 roundedX = toInt(paneX);
                            if ((f32)roundedX != paneX && !(0.0f <= paneX)) roundedX--;
                            newButton->mPosition.x = (f32)roundedX;
                            f32 paneY = 17.0f - mapZ * 0.671875f;
                            s32 roundedY = toInt(paneY);
                            if ((f32)roundedY != paneY && !(0.0f <= paneY)) roundedY--;
                            newButton->mPosition.y = (f32)roundedY;
                            newButton->mIndex = field<s32>(mapIcon, 0x1C);
                            copy<3>(&newButton->mLocation, (u8*)mapIcon + 0x24);
                            ((MapIcon*)mapIcon)->getMessageFile(&newButton->mMessageFile);
                            ((MapIcon*)mapIcon)->getMessageLabel(&newButton->mMessageLabel);
                            s32 iconNum2 = mIconNum;
                            mButtons[safeIndex(iconNum2, 0xD)]->mNextState = 1;
                            s32 iconNum3 = mIconNum;
                            u8 balloonIndex = mBalloonIndex;
                            mButtons[safeIndex(iconNum3, 0xD)]->mBalloon = mBalloons[safeIndex(balloonIndex, 2)];
                        }
                    } else {
                        WarpIcon* icon = mNewPointIcons[safeIndex(iconNum, 0xD)];
                        if ((u8)icon->mState == 0 && (u8)icon->mNextState == 0) {
                            if (field<u16>(mapIcon, 0x32) != newPointFlag) {
                                newIcon = mNewPointIcons[safeIndex(iconNum, 0xD)];
                                balloon = NULL;
                            } else {
                                u8 balloonIndex2 = mBalloonIndex;
                                balloon = mBalloons[safeIndex(balloonIndex2, 2)];
                                newIcon = mNewPointIcons[safeIndex(iconNum, 0xD)];
                            }
                            newIcon->setPoint((MapIcon*)mapIcon, balloon);
                            s32 iconNum4 = mIconNum;
                            mNewPointIcons[safeIndex(iconNum4, 0xD)]->mNextState = 1;
                        }
                    }
                    s32 iconNum5 = mIconNum;
                    s32 ptrNum2 = buttons.mPtrNum;
                    WarpButton* shownButton = mButtons[safeIndex(iconNum5, 0xD)];
                    if (ptrNum2 < buttons.mPtrNumMax) {
                        buttons.mPtrs[ptrNum2] = shownButton;
                        buttons.mPtrNum++;
                    }
                    mIconNum++;
                }
                ptrs2 = &ptrs2[1];
            }
            sortPtrArray(&buttons, (void*)&compareWarpButtons);
            void** sorted = buttons.mPtrs;
            s32 i = 0;
            void** sortedEnd = &sorted[buttons.mPtrNum];
            while (sorted != sortedEnd) {
                s32* sortedIcon = &mSortedIcons[i];
                for (s32 j = 0; j < 0xD; j++) {
                    WarpButton** p4 = &mButtons[safeIndex(j, 0xD)];
                    if ((s32)*p4 == (s32)*sorted) *((u32)i < 0xD ? sortedIcon : &mSortedIcons[0]) = j;
                }
                sorted = &sorted[1];
                i++;
            }
        }
    }
}
