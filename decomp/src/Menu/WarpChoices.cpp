#include "Menu/WarpChoicesParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/WarpBalloon.hpp"
#include "Menu/WarpButton.hpp"
#include "Menu/WarpChoices.hpp"
#include "Menu/WarpIcon.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern u8 data_006F1DBC[];

void WarpChoices::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void WarpChoices::startWait()
{
    LayoutWidget::startWait();
    setWindowFocusEnabled(sWindowFocusMgr, true);
    if (mNewPointFlag == -1) {
        AnimTouchButton* backButton = mBackButton;
        if ((u8)backButton->mState == 0 && (u8)backButton->mNextState == 0) {
            backButton->mNextState = 1;
            mBackOutAnim.stop();
            mBackInAnim.play(1.0f);
        }
    }
}

void WarpChoices::startIn()
{
    InOutWidget::startIn();
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, false);
    mSelectedIcon = -1;
    mStateMachine.change(cState_Invalid);
    mIsDecidedWithoutButton = false;
    for (s32 index = 0; index < 2; index++) {
        addWidget(mBalloons[safeIndex(index, 2)]);
    }
    s32 i = 0;
    if (mNewPointFlag != -1) {
        do {
            addWidget(mNewPointIcons[safeIndex(i, 0xD)]);
            i++;
        } while (i < 0xD);
    } else {
        do {
            addWidget(mButtons[safeIndex(i, 0xD)]);
            i++;
        } while (i < 0xD);
        addWidget(mBackButton);
        addWidget(mOKButton);
        addWidget(mCancelButton);
    }
    mInformationAnim.mLayout = mLayout;
    mInformationAnim.mIndex = 6;
    mInformationAnim.mMode = 0;
    mInformationAnim.showFirstFrame();
}

void WarpChoices::executePushed()
{
    if (!mIsDecidedWithoutButton) {
        if (mBackButton->mIsDecided) goto L8;
        if (!mOKButton->mIsDecided) {
            if (mCancelButton->mIsDecided) goto L8;
            return;
        }
    } else if (mSelectedIcon < 0) {
        goto L8;
    }
    mStateMachine.change(cState_Decided);
    return;
L8:;
    mStateMachine.change(cState_FadeOutIcon);
}

bool WarpChoices::isOutDone()
{
    s32 isDone = InOutWidget::isOutDone();
    if (mNewPointFlag == -1) {
        AnimTouchButton* backButton = mBackButton;
        s8 state = backButton->mState;
        if (state != 0 || (u8)backButton->mNextState != 0) {
            if (state == 3 && (u8)backButton->mNextState == 3) backButton->requestOut();
            isDone = 0;
        }
        AnimTouchButton* backButton2 = mBackButton;
        if ((u8)backButton2->mState != 0 || (u8)backButton2->mNextState != 0) {
            AnimTouchButton* oKButton = mOKButton;
            if ((u8)oKButton->mState == 3 && (u8)oKButton->mNextState == 3) oKButton->requestOut();
            isDone = 0;
        }
        AnimTouchButton* backButton3 = mBackButton;
        if ((u8)backButton3->mState != 0 || (u8)backButton3->mNextState != 0) {
            AnimTouchButton* cancelButton = mCancelButton;
            if ((u8)cancelButton->mState == 3 && (u8)cancelButton->mNextState == 3) cancelButton->requestOut();
            isDone = 0;
        }
        if (mBackOutAnim.isPlaying() || mOKOutAnim.isPlaying() || mCancelOutAnim.isPlaying()) isDone = 0;
    }
    return isDone;
}

void WarpChoices::startOut()
{
    InOutWidget::startOut();
    if (mNewPointFlag == -1) {
        AnimTouchButton* backButton = mBackButton;
        if ((u8)backButton->mState == 3 && (u8)backButton->mNextState == 3) {
            backButton->requestOut();
            mBackInAnim.stop();
            mBackOutAnim.play(1.0f);
        }
        AnimTouchButton* oKButton = mOKButton;
        if ((u8)oKButton->mState == 3 && (u8)oKButton->mNextState == 3) {
            oKButton->requestOut();
            mOKInAnim.stop();
            mOKOutAnim.play(1.0f);
        }
        AnimTouchButton* cancelButton = mCancelButton;
        if ((u8)cancelButton->mState == 3 && (u8)cancelButton->mNextState == 3) {
            cancelButton->requestOut();
            mCancelInAnim.stop();
            mCancelOutAnim.play(1.0f);
        }
    }
    if (mIconNum != 0) return;
    mInformationAnim.mLayout = mLayout;
    mInformationAnim.mIndex = 7;
    mInformationAnim.mMode = 0;
    mInformationAnim.play(1.0f);
}

void WarpChoices::executeDecided()
{

}

void WarpChoices::executeInvalid()
{
    if ((s32)mStateMachine.mTimer >= 0x18) {
        if (mNewPointFlag == -1) {
            mStateMachine.change(cState_Wait);
            return;
        }
        mStateMachine.change(cState_AddPoint);
    }
}

s32 WarpChoices::findNextIcon()
{
    s32 i;
    s32 nextPosition;
    s32* nextIcon;
    s32* p4;
    s16 selectedIcon = mSelectedIcon;
    if ((u32)selectedIcon >= 0xD) return -1;
    u8 padIndex = mPadIndex;
    u32 buttons = sPadMgr->mPads[padIndex].mBase.mPadHold;
    s32 next = -1;
    if ((s32)(buttons & 0x990000) == 0) {
        if ((s32)(buttons & 0x660000) == 0) return next;
        s32 j = 0;
        for (;;) {
            p4 = &mSortedIcons[safeIndex(j, 0xD)];
            if (*p4 != -1 && selectedIcon != -1) {
                s32* p5 = &mSortedIcons[safeIndex(j, 0xD)];
                if (*p5 == selectedIcon) break;
            }
            j++;
            if (j < 0xD) continue;
        L44:;
            nextPosition = mIconNum - 1;
        L46:;
            nextIcon = &mSortedIcons[0];
            if ((u32)nextPosition < 0xD) goto L2C;
            goto L49;
        }
        nextPosition = j - 1;
        if (nextPosition >= 0) goto L46;
        goto L44;
    }
    i = 0;
    for (;;) {
        s32* p = &mSortedIcons[safeIndex(i, 0xD)];
        if (*p != -1 && selectedIcon != -1) {
            s32* p2 = &mSortedIcons[safeIndex(i, 0xD)];
            if (*p2 == selectedIcon) break;
        }
        i++;
        if (i >= 0xD) {
            i = -1;
            break;
        }
    }
    nextPosition = i + 1;
    nextIcon = &mSortedIcons[0];
    if ((u32)mIconNum <= (u32)nextPosition) nextPosition = 0;
    if ((u32)nextPosition >= 0xD) goto L49;
L2C:;
    nextIcon = &nextIcon[nextPosition];
L49:;
    next = *nextIcon;
    return next;
}

void WarpChoices::playSelectSE(LayoutWidget* widget)
{
    switch (sStageMgr->mLocation.mCourse) {
    case cCourse_FieldDark: case cCourse_IndoorDark: case cCourse_CaveDark: case cCourse_DungeonDark: case cCourse_DungeonWater: case cCourse_DungeonDokuro: case cCourse_DungeonHagure: case cCourse_DungeonIce: case cCourse_DungeonKame: case cCourse_DungeonGanon: case cCourse_DungeonBoss: case cCourse_AttractionDark: case cCourse_EnemyAttackS: case cCourse_EnemyAttackM: case cCourse_EnemyAttackL:
        widget->playSE(sead::SafeString("SE_S_WARP_PINT_SELECT_DARK"), NULL);
        return;
    case cCourse_FieldLight: case cCourse_IndoorLight: case cCourse_CaveLight: case cCourse_Dummy7: case cCourse_CrossBattle: case cCourse_Demo: case cCourse_DungeonEast: case cCourse_DungeonWind: case cCourse_DungeonHera: case cCourse_DungeonCastle: case cCourse_DungeonSand: case cCourse_AttractionLight: default:
        widget->playSE(sead::SafeString("SE_S_WARP_PINT_SELECT"), NULL);
        return;
    }
}

void WarpChoices::onHidden()
{
    InOutWidget::onHidden();
    mBackOutAnim.showLastFrame();
    mOKOutAnim.showLastFrame();
    mCancelOutAnim.showLastFrame();
    removeFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    s32 index = 0;
    if (mNewPointFlag != -1) {
        do {
            WarpIcon* icon = mNewPointIcons[safeIndex(index, 0xD)];
            if ((u8)icon->mState != 0 || (u8)icon->mNextState != 0) {
                WarpIcon* shownIcon = mNewPointIcons[safeIndex(index, 0xD)];
                shownIcon->onHidden();
                shownIcon->mNextState = 0;
                shownIcon->mState = 0;
            }
            removeWidget(mNewPointIcons[safeIndex(index, 0xD)]);
            index++;
        } while (index < 0xD);
        mNewPointFlag = -1;
    } else {
        do {
            WarpButton* button = mButtons[safeIndex(index, 0xD)];
            if ((u8)button->mState != 0 || (u8)button->mNextState != 0) {
                WarpButton* shownButton = mButtons[safeIndex(index, 0xD)];
                shownButton->onHidden();
                shownButton->mNextState = 0;
                shownButton->mState = 0;
            }
            removeWidget(mButtons[safeIndex(index, 0xD)]);
            index++;
        } while (index < 0xD);
        AnimTouchButton* backButton = mBackButton;
        if ((u8)backButton->mState != 0 || (u8)backButton->mNextState != 0) {
            backButton->onHidden();
            backButton->mNextState = 0;
            backButton->mState = 0;
        }
        removeWidget(mBackButton);
        AnimTouchButton* oKButton = mOKButton;
        if ((u8)oKButton->mState != 0 || (u8)oKButton->mNextState != 0) {
            oKButton->onHidden();
            oKButton->mNextState = 0;
            oKButton->mState = 0;
        }
        removeWidget(mOKButton);
        AnimTouchButton* cancelButton = mCancelButton;
        if ((u8)cancelButton->mState != 0 || (u8)cancelButton->mNextState != 0) {
            cancelButton->onHidden();
            cancelButton->mNextState = 0;
            cancelButton->mState = 0;
        }
        removeWidget(mCancelButton);
    }
    for (s32 i = 0; i < 2; i++) {
        WarpBalloon* balloon = mBalloons[safeIndex(i, 2)];
        if ((u8)balloon->mState != 0 || (u8)balloon->mNextState != 0) {
            WarpBalloon* shownBalloon = mBalloons[safeIndex(i, 2)];
            shownBalloon->onHidden();
            shownBalloon->mNextState = 0;
            shownBalloon->mState = 0;
        }
        removeWidget(mBalloons[safeIndex(i, 2)]);
    }
}

void WarpChoices::executeWait()
{
    s32 isTouched = 0;
    s32 index = isTouched;
    s32 newTimer = isTouched;
    for (;;) {
        WarpButton** p = &mButtons[safeIndex(index, 0xD)];
        if (((*p)->mTouchArea->mFlags & 16) == 0) {
            WarpButton** p2 = &mButtons[safeIndex(index, 0xD)];
            index++;
            if (((*p2)->mTouchArea->mFlags & 8) != 0) isTouched = 1;
            if (index < 0xD) continue;
            break;
        }
        mBalloonIndex = 1 - mBalloonIndex;
        for (s32 k = 0; k < 0xD; k++) {
            if (index != k) {
                u8 balloonIndex2 = mBalloonIndex;
                mButtons[safeIndex(k, 0xD)]->mBalloon = mBalloons[safeIndex(balloonIndex2, 2)];
            }
        }
        playSelectSE(mButtons[safeIndex(index, 0xD)]);
        mSelectedIcon = index;
        s8 state = mStateMachine.mState;
        if (state != -1) {
            StateMachine<WarpChoices>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v20 = field<s32>(exit, state * 8 + 0x4);
                if ((v20 & 1) == 0 || v20 == 0) goto L62;
            }
            (mStateMachine.mOwner->*exit[state])(2);
        }
    L62:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state2 = (u8)mStateMachine.mState;
        mStateMachine.mState = 2;
        mStateMachine.mTimer = newTimer;
        mStateMachine.mPrevState = state2;
        if (events) {
            const char* stateName = ((u32)field<s32>(this, 0xD0) > 2 ? (sead::SafeString*)(field<s32>(this, 0xD4) + 0x48) : (sead::SafeString*)field<s32>(this, 0xD4))->cstr();
            mStateMachine.mEvents->start(stateName);
        }
        s8 state3 = mStateMachine.mState;
        StateMachine<WarpChoices>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v25 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v25 & 1) == 0 || v25 == 0) return;
        }
        (mStateMachine.mOwner->*enter[state3])();
        return;
    }
    AnimTouchButton* backButton = mBackButton;
    if (!backButton->mIsDecideStarted) {
        if ((backButton->mTouchArea->mFlags & 8) != 0) return;
        PadMgr* sPadMgr2 = sPadMgr;
        if ((u8)backButton->mState == 3 && (u8)backButton->mNextState == 3) {
            u8 padIndex = mPadIndex;
            if ((s32)(sPadMgr2->mPads[padIndex].mBase.mPadTrig & 2) != 0 && isTouched == 0) {
                mIsDecidedWithoutButton = true;
                goto L25;
            }
        }
        u8 padIndex2 = mPadIndex;
        s32 isMoved = sPadMgr2->mPads[padIndex2].mBase.mPadTrig & 0xFF0000;
        s32 moveButtons = isMoved;
        if (moveButtons != 0) isMoved = 1;
        if ((isMoved & ~isTouched) == 0) return;
        f32 nearestSq = 999999.0f;
        s32 nearest = -1;
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 playerX = playerPosition->x;
        f32 playerZ = playerPosition->z;
        for (s32 i = 0; i < 0xD; i++) {
            WarpButton* button = mButtons[safeIndex(i, 0xD)];
            if ((u8)button->mState == 3 && (u8)button->mNextState == 3) {
                sead::Vector2f* mapPosition = &mButtons[safeIndex(i, 0xD)]->mMapPosition;
                f32 distanceX = playerX - mapPosition->x;
                f32 distanceZ = playerZ - mapPosition->y;
                f32 distanceSq = distanceX * distanceX + distanceZ * distanceZ;
                if (distanceSq < nearestSq) {
                    nearestSq = distanceSq;
                    nearest = i;
                }
            }
        }
        if ((u32)nearest >= 0xD) return;
        mBalloonIndex = 1 - mBalloonIndex;
        for (s32 j = 0; j < 0xD; j++) {
            if (nearest != j) {
                u8 balloonIndex = mBalloonIndex;
                mButtons[safeIndex(j, 0xD)]->mBalloon = mBalloons[safeIndex(balloonIndex, 2)];
            }
        }
        mSelectedIcon = nearest;
        u8 padIndex3 = mPadIndex;
        s32 scroll = 2;
        u32 pressed = sPadMgr2->mPads[padIndex3].mBase.mPadTrig;
        if ((s32)(pressed & 0x990000) != 0) scroll = 0;
        if ((s32)(pressed & 0x660000) != 0) scroll = 1;
        WarpButton* nearestButton = mButtons[safeIndex(nearest, 0xD)];
        nearestButton->mScroll = scroll;
        nearestButton->mStateMachine.change(WarpButton::cState_KeyOn);
        mStateMachine.change(cState_Selected);
        playSelectSE(mButtons[safeIndex(nearest, 0xD)]);
        return;
    }
L25:;
    mSelectedIcon = -1;
    mStateMachine.change(cState_Pushed);
    mCancelButton->playSE(sead::SafeString("SE_S_WARP_CANCEL_DECIDE"), NULL);
}

WarpChoices::WarpChoices()
    : LayoutWindow(1)
{
    WarpBalloon* newBalloon;
    WarpButton* newButton;
    void* newIcon;
    AnimLayout* animLayout;
    mBackInAnim.mMode = 0;
    mBackInAnim.mIndex = -1;
    mBackInAnim.mFrame = 0.0f;
    mBackInAnim.mLayout = NULL;
    mOKInAnim.mMode = 0;
    mOKInAnim.mIndex = -1;
    mOKInAnim.mFrame = 0.0f;
    mOKInAnim.mLayout = NULL;
    mCancelInAnim.mMode = 0;
    mCancelInAnim.mIndex = -1;
    mCancelInAnim.mFrame = 0.0f;
    mCancelInAnim.mLayout = NULL;
    mBackOutAnim.mMode = 0;
    mBackOutAnim.mIndex = -1;
    mBackOutAnim.mFrame = 0.0f;
    mBackOutAnim.mLayout = NULL;
    mOKOutAnim.mMode = 0;
    mOKOutAnim.mIndex = -1;
    mOKOutAnim.mFrame = 0.0f;
    mOKOutAnim.mLayout = NULL;
    mCancelOutAnim.mMode = 0;
    mCancelOutAnim.mIndex = -1;
    mCancelOutAnim.mFrame = 0.0f;
    mCancelOutAnim.mLayout = NULL;
    mInformationAnim.mMode = 0;
    mInformationAnim.mIndex = -1;
    mInformationAnim.mFrame = 0.0f;
    mInformationAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mMapIcons.mPtrNum = 0;
    mMapIcons.mPtrNumMax = 0;
    mMapIcons.mPtrs = NULL;
    mIconNum = 0;
    mBalloonIndex = 0;
    mBackButton = NULL;
    mSelectedIcon = -1;
    mIsDecidedWithoutButton = false;
    mRepeatTimer = 0x14;
    mNewPointFlag = -1;
    sAreTextCommandsDynamic = true;
    init(sWarpChoicesLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(8);
    layout->addTrack(0, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Back_00"))->cstr()));
    layout->addTrack(1, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_OK_00"))->cstr()));
    layout->addTrack(2, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Cancel_00"))->cstr()));
    layout->addTrack(3, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Back_00"))->cstr()));
    layout->addTrack(4, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_OK_00"))->cstr()));
    layout->addTrack(5, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Cancel_00"))->cstr()));
    layout->addTrack(6, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Information_00"))->cstr()));
    layout->addTrack(7, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Information_00"))->cstr()));
    mBackInAnim.mLayout = layout;
    mBackInAnim.mIndex = 0;
    mBackInAnim.mMode = 0;
    mOKInAnim.mLayout = layout;
    mOKInAnim.mIndex = 1;
    mOKInAnim.mMode = 0;
    mCancelInAnim.mLayout = layout;
    mCancelInAnim.mIndex = 2;
    mCancelInAnim.mMode = 0;
    mBackOutAnim.mLayout = layout;
    mBackOutAnim.mIndex = 3;
    mBackOutAnim.mMode = 0;
    mOKOutAnim.mLayout = layout;
    mOKOutAnim.mIndex = 4;
    mOKOutAnim.mMode = 0;
    mCancelOutAnim.mLayout = layout;
    mCancelOutAnim.mIndex = 5;
    mCancelOutAnim.mMode = 0;
    mInformationAnim.mLayout = layout;
    mInformationAnim.mIndex = 6;
    mInformationAnim.mMode = 0;
    mInformationAnim.showFirstFrame();
    s32 i = 0;
    do {
        newBalloon = new WarpBalloon();
        WarpBalloon** p3 = &mBalloons[safeIndex(i, 2)];
        i++;
        *p3 = newBalloon;
    } while (i < 2);
    s32 j = 0;
    do {
        newButton = new WarpButton();
        WarpButton** p6 = &mButtons[safeIndex(j, 0xD)];
        j++;
        *p6 = newButton;
    } while (j < 0xD);
    s32 k = 0;
    do {
        void* icon = operator new(0x4C);
        if (!icon) {
            newIcon = NULL;
        } else {
            new (icon) InOutWidget();
            newIcon = icon;
            field<s32>(icon, 0x0) = (s32)data_006F1DBC;
            field<u16>(icon, 0x38) = 0;
            field<u16>(icon, 0x3A) = -1;
            field<f32>(icon, 0x3C) = 0.0f;
            field<s32>(icon, 0x40) = 0;
            field<s32>(newIcon, 0x44) = 0;
            field<s32>(newIcon, 0x48) = 0;
            Course course = sStageMgr->mLocation.mCourse;
            if (course != cCourse_DungeonWind) {
                if (course > cCourse_DungeonWind) {
                    if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L2D6;
                } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                    goto L2D6;
                }
                vcall<void>(newIcon, 0x38, (s32)&sWarpIconDarkLayoutName, 0);
                animLayout = (AnimLayout*)field<s32>(newIcon, 0x1C);
                goto L15E;
            }
        L2D6:;
            vcall<void>(newIcon, 0x38, (s32)&sWarpIconLightLayoutName, 0);
            animLayout = (AnimLayout*)field<s32>(newIcon, 0x1C);
        L15E:;
            animLayout->createTracks(3);
            animLayout->addTrack(0, "In", NULL);
            animLayout->addTrack(1, "Out", NULL);
            animLayout->addTrack(2, "Wait", NULL);
            field<s32>(newIcon, 0x28) = (s32)animLayout;
            field<u16>(newIcon, 0x22) = 0;
            field<u16>(newIcon, 0x20) = 0;
            field<s32>(newIcon, 0x34) = (s32)animLayout;
            field<u16>(newIcon, 0x2E) = 1;
            field<u16>(newIcon, 0x2C) = 0;
            field<s32>(newIcon, 0x40) = (s32)animLayout;
            field<u16>(newIcon, 0x3A) = 2;
            field<u16>(newIcon, 0x38) = 0;
        }
        WarpIcon** p9 = &mNewPointIcons[safeIndex(k, 0xD)];
        k++;
        *p9 = (WarpIcon*)newIcon;
    } while (k < 0xD);
    sead::allocatePtrArrayBuffer(&mMapIcons, 64, NULL, 4);
    s32 index = 1;
    s32 count = index;
    mSortedIcons[0] = -1;
    do {
        mSortedIcons[index] = -1;
        count += 2;
        mSortedIcons[index + 1] = -1;
        index += 2;
    } while (count < 0xD);
    void* backButton = operator new(0x70);
    void* p12 = backButton;
    if (p12) {
        new (p12) AnimTouchButton(layout, "L_BtnBack_00");
        backButton = p12;
    }
    mBackButton = (AnimTouchButton*)backButton;
    mBackOutAnim.showLastFrame();
    void* okButton = operator new(0x70);
    void* p14 = okButton;
    if (p14) {
        new (p14) AnimTouchButton(layout, "L_BtnOK_00");
        okButton = p14;
    }
    mOKButton = (AnimTouchButton*)okButton;
    mOKOutAnim.showLastFrame();
    void* cancelButton = operator new(0x70);
    void* p16 = cancelButton;
    if (p16) {
        new (p16) AnimTouchButton(layout, "L_BtnCancel_00");
        cancelButton = p16;
    }
    mCancelButton = (AnimTouchButton*)cancelButton;
    mCancelOutAnim.showLastFrame();
    mStateMachine.initialize(this, 7);
    mStateMachine.registerState(cState_Invalid, "cState_Invalid", &WarpChoices::enterInvalid, &WarpChoices::executeInvalid, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &WarpChoices::enterWait, &WarpChoices::executeWait, NULL);
    mStateMachine.registerState(cState_Selected, "cState_Selected", &WarpChoices::enterSelected, &WarpChoices::executeSelected, NULL);
    mStateMachine.registerState(cState_Pushed, "cState_Pushed", &WarpChoices::enterPushed, &WarpChoices::executePushed, NULL);
    mStateMachine.registerState(cState_FadeOutIcon, "cState_FadeOutIcon", &WarpChoices::enterFadeOutIcon, &WarpChoices::executeFadeOutIcon, NULL);
    mStateMachine.registerState(cState_Decided, "cState_Decided", &WarpChoices::enterDecided, &WarpChoices::executeDecided, NULL);
    mStateMachine.registerState(cState_AddPoint, "cState_AddPoint", &WarpChoices::enterAddPoint, &WarpChoices::executeAddPoint, NULL);
    mPriority = 0x4F;
    sAreTextCommandsDynamic = false;
}
