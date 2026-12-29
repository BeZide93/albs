#include "Menu/MainSystemBaseParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcHintGhost.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AnimTouchButton.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/TouchButton.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/BButtonIcon.hpp"
#include "Menu/DungeonMap.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/GuideWindow.hpp"
#include "Menu/ItemButtonTypes.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/ItemLevel.hpp"
#include "Menu/ItemMenu.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MainSystemBaseDelegate.hpp"
#include "Menu/MapKinStaButton.hpp"
#include "Menu/MapScopeButton.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/Fader.hpp"
#include "Sound/GameAudio3DMgr.hpp"
#include "Sound/GameSound3DEngine.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern f32 data_006A6254;
extern f32 data_006A6258;
extern f32 data_006A625C;
extern f32 data_006A6260;
extern f32 data_006A6264;
extern f32 data_006A6268;
extern f32 data_006A626C;
extern f32 data_006A6270;
extern f32 data_006A6274;
extern f32 data_006A6278;
extern f32 data_006A627C;
extern f32 data_006A6280;
extern f32 data_006A6284;
extern f32 data_006A6288;
extern f32 data_006A628C;
extern f32 data_006A6290;
extern f32 data_006A6294;
extern f32 data_006A6298;
extern f32 data_006A629C;
extern f32 data_006A62A0;
extern f32 data_006A62A4;
extern f32 data_006A62A8;
extern f32 data_006A62AC;
extern f32 data_006A62B0;
extern f32 data_006A62B4;
extern f32 data_006A62B8;
extern f32 data_006A62BC;
extern f32 data_006A62C0;
extern f32 data_006A62C4;
extern f32 data_006A62C8;
extern f32 data_006A62CC;
extern f32 data_006A62D0;
extern f32 data_006A62D4;
extern f32 data_006A62D8;
extern f32 data_006A62DC;
extern f32 data_006A62E0;
extern f32 data_006A62E4;
extern f32 data_006A62E8;
extern f32 data_006A62EC;
extern f32 data_006A62F0;
extern f32 data_006A62F4;
extern f32 data_006A62F8;
extern f32 data_006A62FC;
extern f32 data_006A6300;
extern f32 data_006A6304;
extern f32 data_006A6308;
extern f32 data_006A630C;
extern f32 data_006A6310;
extern f32 data_006A6314;
extern f32 data_006A6318;
extern f32 data_006A631C;
extern f32 data_006A6320;
extern f32 data_006A6324;
extern f32 data_006A6328;
extern f32 data_006A632C;
extern f32 data_006A6330;
extern f32 data_006A6334;
extern f32 data_006A6338;
extern f32 data_006A633C;
extern f32 data_006A6340;
extern f32 data_006A6344;
extern f32 data_006A6348;
extern f32 data_006A634C;
extern f32 data_006A6350;
extern f32 data_006A6354;
extern f32 data_006A6358;
extern f32 data_006A635C;
extern s32 data_006A6360;
extern f32 data_006A6364;
extern f32 data_006A6368;
extern f32 data_006A636C;
extern f32 data_006A6370;
extern f32 data_006A6374;
extern f32 data_006A6378;
extern f32 data_006A637C;
extern s32 data_006A6380;
extern f32 data_006A6384;
extern s32 data_006A6388;
extern f32 data_006A638C;
extern f32 data_006A6390;
extern f32 data_006A6394;
extern f32 data_006A6398;
extern s32 data_006A639C;
extern s32 data_006A63A0;
extern s32 data_006A63A4;
extern s32 data_006A63A8;
extern s32 data_006A63AC;
extern s32 data_006A63B0;
extern s32 data_006A63B4;
extern s32 data_006A63B8;
extern s32 data_006A63BC;
extern s32 data_006A63C0;
extern s32 data_006A63C4;
extern s32 data_006A63C8;
extern s32 data_006A63CC;
extern s32 data_006A63D0;
extern s32 data_006A63D4;
extern s32 data_006A63D8;
extern s32 data_006A63E4;
extern s32 data_006A63E8;
extern s32 data_006A6404;
extern s32 data_006A6408;
extern const char* data_00713D58;
extern s32 data_00713D5C;

bool NpcHintGhost::isTalking()
{
    return sIsHintGhostTalking;
}

void GameAudio3DMgr::setFxSend(s32 frames, f32 send)
{
    mEngine->setFxSend(frames, send);
}

void GameAudio3DMgr::restoreFxSend(s32 frames)
{
    mEngine->restoreFxSend(frames);
}

bool PlayerMgr::startBell(s32 a1, s32 a2, s32 a3)
{
    return mStateMgr->startBell(a1, a2, a3);
}

void BgmMgr::restoreAfterMenu()
{
    (mVolumeNodes.mPtrNum != 0 ? (Fader*)*mVolumeNodes.ptrs() : NULL)->set(0x1E, 1.0f);
}

void BgmMgr::lowerForMenu()
{
    (mVolumeNodes.mPtrNum != 0 ? (Fader*)*mVolumeNodes.ptrs() : NULL)->set(0xF, 0.4f);
}

// The value to go back to stays as it was, so that restoreAfterMenu can set it again.
void SoundSourceMgr::setFaderForMenu(s32 frames, f32 value)
{
    mFxSendFader.set(frames, value);
}

void TouchButton::enable(bool enablesTouch)
{
    mTouchArea->reset();
    if (enablesTouch) mIsTouchEnabled = true;
    mStateMachine.change(cState_Idle);
}

void MainSystemBase::enterStepMap()
{
    AnimTouchButton* itemButton = mItemButton;
    mIsButtonPressed = false;
    itemButton->enableTouch();
    mCollectButton->enableTouch();
}

// Watches the B button's icon and the four touch buttons.
void MainSystemBase::executeStepMap(s32 a1, s32 a2, s32 a3)
{
    bool isGuideOnButton;
    s32 v21;
    AnimTouchButton* otherButton;
    s32 icon;
    s16 index = mIconAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        a2 = layout->mTrackNum;
        AnimLayoutTrack* animLayoutTrack = (u32)a2 > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) goto L55;
    }
    if (!mIsIconOut) {
        if (unk19E == 0 && mItemMenu->mNewPanel < 0) {
            PlayerMgr* sPlayerMgr2 = sPlayerMgr;
            bool v = sPlayerMgr2->isSwimming();
            if (v) {
                icon = 5;
            } else {
                s32 itemLevel = sPlayerMgr2->getItemLevel(0);
                if (itemLevel == 0) {
                    icon = 0;
                } else {
                    s32 swordLevel = sPlayerMgr2->getSwordLevel();
                    if (swordLevel != 0) {
                        if (swordLevel == 1) {
                            icon = 2;
                            goto L48;
                        }
                        if (swordLevel == 2) {
                            icon = 3;
                            goto L48;
                        }
                        if (swordLevel == 3) {
                            icon = 4;
                            goto L48;
                        }
                    }
                    icon = 1;
                }
            }
        L48:;
            if (mBButtonIcon != icon) {
                mIconAnim.mLayout = mLayout;
                mIconAnim.mIndex = 1;
                mIconAnim.mMode = 0;
                mIconAnim.play(1.0f);
                mIsIconOut = true;
            }
        }
    } else {
        updateBButtonIcon();
        mIconAnim.mLayout = mLayout;
        mIconAnim.mIndex = 0;
        mIconAnim.mMode = 0;
        mIconAnim.play(1.0f);
        mIsIconOut = false;
    }
L55:;
    AnimTouchButton* pressedButton = mPressedButton;
    if (pressedButton) {
        if (pressedButton->mIsPopInside) goto L6F;
        AnimTouchButton* itemButton = mItemButton;
        mPressedButton = NULL;
        mIsButtonPressed = false;
        itemButton->enableTouch();
        mCollectButton->enableTouch();
        if (mPressedButton) goto L6F;
    }
    isGuideOnButton = mItemMenu->isGuideOnButton();
    if (isGuideOnButton) {
        mStepMachine.change(1);
        return;
    }
L6F:;
    if ((u8)mStateMachine.mState == 0) {
        if (mItemButton->mIsDecided || mShortCutButton->mIsDecided) {
            bool v12 = sMenuMgr->isPinMenuClosed();
            if (v12 && !NpcHintGhost::isTalking() && mItemMenu->startOpen()) mStateMachine.change(4);
            if ((u8)mStateMachine.mState != 0) goto LDB;
        }
        if (mCollectButton->mIsDecided) {
            bool v16 = sMenuMgr->isPinMenuClosed();
            if (v16 && sMenuMgr->openCollectMenu()) mStateMachine.change(3);
            if ((u8)mStateMachine.mState != 0) goto LDB;
        }
        if (mBellButton->mIsDecided) {
            bool v20 = sMenuMgr->isPinMenuClosed();
            if (v20 && sPlayerMgr->startBell(v21, a2, a3)) mStateMachine.change(1);
            if ((u8)mStateMachine.mState != 0) goto LDB;
        }
        AnimTouchButton* itemButton2 = mItemButton;
        if (!itemButton2->mIsDecideStarted) {
            AnimTouchButton* collectButton = mCollectButton;
            if (collectButton->mIsDecideStarted) {
                mPressedButton = collectButton;
                mIsButtonPressed = true;
                itemButton2->disableTouch();
                mBellButton->disableTouch();
                goto LDB;
            }
            AnimTouchButton* bellButton = mBellButton;
            if (!bellButton->mIsDecideStarted) goto LDB;
            mPressedButton = bellButton;
            mIsButtonPressed = true;
            itemButton2->disableTouch();
            otherButton = mCollectButton;
        } else {
            mPressedButton = itemButton2;
            mIsButtonPressed = true;
            mCollectButton->disableTouch();
            otherButton = mBellButton;
        }
        otherButton->disableTouch();
    }
LDB:;
    if ((mShownFlags & 1) != 0) {
        PlayerMgr* sPlayerMgr3 = sPlayerMgr;
        s32 bellLevel = sPlayerMgr3->getItemLevel(0xF);
        if (bellLevel == 0 || !sPlayerMgr3->canRingBell()) {
            AnimTouchButton* bellButton2 = mBellButton;
            bool isBellEnabled = bellButton2->isTouchEnabled();
            if (isBellEnabled) mBellButton->disable();
        } else {
            AnimTouchButton* bellButton3 = mBellButton;
            bool v38 = bellButton3->isTouchEnabled();
            if (!v38 && !mBellAnim.isPlaying() && !mIsButtonPressed) mBellButton->enable(true);
        }
    }
}

void MainSystemBase::updateWait()
{
    MainSystemBaseDelegate* animDelegate;
    if (mRupeeWriter && mRupeePane) {
        s32 shownRupeeNum = sMenuMgr->mShownRupeeNum;
        if (mRupeeNum != shownRupeeNum) {
            mRupeeNum = shownRupeeNum;
            mRupeeWriter->mNumbers[0] = shownRupeeNum;
            mRupeeWriter->start(&mRupeeMessage);
            MessageWriter* rupeeWriter = mRupeeWriter;
            nw::lyt::Pane* rupeePane = mRupeePane;
            rupeeWriter->mDrawnLineNum = 0;
            rupeeWriter->mDrawnPauseNum = 0;
            MessageWriter* rupeeWriter2 = mRupeeWriter;
            vcall<void>(rupeePane, 0x60, (s32)rupeeWriter2->mText, 0, rupeeWriter2->mTextSize >> 1);
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
        }
    }
    u8 animStep = mAnimStep;
    if (animStep == 1) {
        LayoutAnim* showAnim = mShowAnim;
        if (showAnim && showAnim->isPlaying()) goto L46;
        animDelegate = mShowDelegate;
        mAnimStep = 2;
        if (!animDelegate) goto L46;
    } else {
        if (animStep != 3) goto L46;
        LayoutAnim* hideAnim = mHideAnim;
        if (hideAnim && hideAnim->isPlaying()) goto L46;
        animDelegate = mHideDelegate;
        mAnimStep = 0;
        if (!animDelegate) goto L46;
    }
    animDelegate->invoke();
L46:;
    mStateMachine.execute();
}

bool MainSystemBase::isInDone()
{
    bool v = InOutWidget::isInDone();
    InOutWidget* contents = mContents;
    if (contents && ((u8)contents->mState != 3 || (u8)contents->mNextState != 3)) v = false;
    ItemMenu* itemMenu = mItemMenu;
    if ((u8)itemMenu->mState != 3 || (u8)itemMenu->mNextState != 3) v = false;
    return v;
}

void MainSystemBase::startWait()
{
    LayoutWidget::startWait();
    addFocusWindow(sWindowFocusMgr, this);
}

void MainSystemBase::startIn()
{
    InOutWidget::startIn();
    InOutWidget* contents = mContents;
    if (contents && (u8)contents->mState == 0 && (u8)contents->mNextState == 0) {
        contents->mNextState = 1;
        addWidget(mContents);
    }
    addWidget(mItemMenu);
    mItemMenu->mNextState = 1;
    addWidget(mBellButton);
    mBellButton->mNextState = 1;
    addWidget(mCollectButton);
    mCollectButton->mNextState = 1;
    addWidget(mItemButton);
    mItemButton->mNextState = 1;
    mShortCutButton->requestClose();
    mRupeeNum = -1;
    if (mRupeeWriter && mRupeePane) {
        s32 shownRupeeNum = sMenuMgr->mShownRupeeNum;
        if (shownRupeeNum != -1) {
            mRupeeNum = shownRupeeNum;
            mRupeeWriter->mNumbers[0] = shownRupeeNum;
            mRupeeWriter->start(&mRupeeMessage);
            MessageWriter* rupeeWriter = mRupeeWriter;
            nw::lyt::Pane* rupeePane = mRupeePane;
            rupeeWriter->mDrawnLineNum = 0;
            rupeeWriter->mDrawnPauseNum = 0;
            MessageWriter* rupeeWriter2 = mRupeeWriter;
            vcall<void>(rupeePane, 0x60, (s32)rupeeWriter2->mText, 0, rupeeWriter2->mTextSize >> 1);
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
        }
    }
}

void MainSystemBase::storePins()
{
    FieldMap* fieldMap = mFieldMap;
    if (!fieldMap) return;
    fieldMap->storePins();
}

void MainSystemBase::executeNormal()
{
    mStepMachine.execute();
}

bool MainSystemBase::isOutDone()
{
    bool v = InOutWidget::isOutDone();
    InOutWidget* contents = mContents;
    if (contents && ((u8)contents->mState != 0 || (u8)contents->mNextState != 0)) v = false;
    ItemMenu* itemMenu = mItemMenu;
    if ((u8)itemMenu->mState != 0 || (u8)itemMenu->mNextState != 0) v = false;
    return v;
}

void MainSystemBase::startOut()
{
    InOutWidget::startOut();
    mItemMenu->requestClose();
    InOutWidget* contents = mContents;
    if (!contents) return;
    contents->requestClose();
}

void MainSystemBase::executeCollect()
{
    mStepMachine.execute();
}

void MainSystemBase::exitItemViewer()
{
    InOutWidget* contents = mContents;
    if (contents) contents->requestIn();
    mItemMenu->hide(false);
    showButtons();
}

void MainSystemBase::hideButtons()
{
    mBellButton->requestClose();
    mCollectButton->requestClose();
    mItemButton->requestClose();
    mCollectAnim.stop();
    mItemAnim.stop();
    if ((mShownFlags & 1) == 0) {
        mCollectAnim.mLayout = mLayout;
        mCollectAnim.mIndex = 0xA;
        mCollectAnim.mMode = 0;
        mItemAnim.mLayout = mLayout;
        mItemAnim.mIndex = 0xE;
        mItemAnim.mMode = 0;
    } else {
        mBellAnim.stop();
        mBellAnim.mLayout = mLayout;
        mBellAnim.mIndex = 6;
        mBellAnim.mMode = 0;
        mBellAnim.play(1.0f);
        mCollectAnim.mLayout = mLayout;
        mCollectAnim.mIndex = 8;
        mCollectAnim.mMode = 0;
        mItemAnim.mLayout = mLayout;
        mItemAnim.mIndex = 0xC;
        mItemAnim.mMode = 0;
    }
    mCollectAnim.play(1.0f);
    mItemAnim.play(1.0f);
    if (!mItemMenu->isGuideOnButton()) return;
    mItemMenu->hideGuides();
}

void MainSystemBase::executeStepBellOpen()
{
    s32 stepTimer = (s16)((u16)mStepTimer + 1);
    mStepTimer = stepTimer;
    if (stepTimer >= 0x3C) {
        setButtonWidth(132.0f);
        showButtons();
        mStepMachine.change(0);
    }
}

void MainSystemBase::exitItem()
{
    mPadIndex = 0;
    mFlags &= ~64;
    sSceneMgr->setPaused(false);
    sSoundMgr->resumeAfterMenu();
    showButtons();
    showRupeesAndBButton();
}

void MainSystemBase::enterItem()
{
    sSoundMgr->pauseForMenu();
    sSceneMgr->setPaused(true);
    mFlags |= 64;
    mPadIndex = 3;
    if (!mItemMenu->isSelectionDone()) {
        mItemMenu->cancelSelection();
        s32 v8 = data_006A63CC;
        s32 v9 = data_006A63D0;
        mAnimDelegate.mOwner = this;
        mAnimDelegate.mFunction[0] = v8;
        mAnimDelegate.mFunction[1] = v9;
    } else {
        if ((mShownFlags & 8) != 0) {
            mBButtonAnim.stop();
            mBButtonAnim.mLayout = mLayout;
            mBButtonAnim.mIndex = 2;
            mBButtonAnim.mMode = 0;
            mBButtonAnim.play(1.0f);
            mShownFlags &= ~8;
        }
        hideButtons();
    }
    mStepMachine.change(5);
}

void MainSystemBase::enterWarp()
{
    hideButtons();
    hideRupeesAndBButton();
    mItemMenu->hideForMap();
    mStepMachine.change(8);
}

void MainSystemBase::executeStepItemOpen()
{
    if (!mItemAnim.isPlaying() && mItemMenu->isSelectionDone()) mStepMachine.change(6);
}

void MainSystemBase::executeStepTutorial()
{
    if (mItemButton->mIsDecided && sMenuMgr->isPinMenuClosed() && mItemMenu->startOpen()) mStateMachine.change(4);
}

void MainSystemBase::executeStepWarpOpen()
{
    s16 stepTimer = mStepTimer;
    if (stepTimer < 1) {
        mStepTimer = stepTimer + 1;
    } else if (!sPlayerMgr->isCameraEventRunning()) {
        mStepMachine.change(9);
    }
}

void MainSystemBase::hideRupeesAndBButton()
{
    if ((mShownFlags & 4) != 0) {
        mRupeeAnim.stop();
        mRupeeAnim.mLayout = mLayout;
        mRupeeAnim.mIndex = 4;
        mRupeeAnim.mMode = 0;
        mRupeeAnim.play(1.0f);
        mShownFlags &= ~4;
    }
    if ((mShownFlags & 8) != 0) {
        mBButtonAnim.stop();
        mBButtonAnim.mLayout = mLayout;
        mBButtonAnim.mIndex = 2;
        mBButtonAnim.mMode = 0;
        mBButtonAnim.play(1.0f);
        mShownFlags &= ~8;
    }
}

void MainSystemBase::showRupeesAndBButton()
{
    u8 shownFlags = mShownFlags;
    if (shownFlags << 0x1D >= 0) {
        mRupeeAnim.stop();
        mRupeeAnim.mLayout = mLayout;
        mRupeeAnim.mIndex = 5;
        mRupeeAnim.mMode = 0;
        mRupeeAnim.play(1.0f);
        mShownFlags |= 4;
    }
    u8 shownFlags2 = mShownFlags;
    if (shownFlags2 << 0x1C >= 0) {
        mBButtonAnim.stop();
        mBButtonAnim.mLayout = mLayout;
        mBButtonAnim.mIndex = 3;
        mBButtonAnim.mMode = 0;
        mBButtonAnim.play(1.0f);
        mShownFlags |= 8;
    }
}

void MainSystemBase::openWarpMap()
{
    ItemMenu* itemMenu = mItemMenu;
    s8 state = itemMenu->mStateMachine.mState;
    if (state == 1 || state == 3) itemMenu->hide(false);
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap) {
        fieldMap->mIsWarpRequested = true;
        fieldMap->mIsWarpEndRequested = false;
    }
}

void MainSystemBase::enterNormal()
{
    mStepMachine.change(0);
}

void MainSystemBase::executeStepItemSelect()
{
    ItemMenu* itemMenu = mItemMenu;
    s8 state = itemMenu->mStateMachine.mState;
    if (state == 1 || state == 3) {
        InOutWidget* contents = mContents;
        if (contents && (u8)contents->mState == 3 && (u8)contents->mNextState == 3) {
            itemMenu = (ItemMenu*)itemMenu->isReady();
            if (itemMenu) mContents->requestClose();
        }
    } else {
        mStepMachine.change(7);
    }
}

// Ends by itself after 160 frames, except for kind 2.
void MainSystemBase::executeItemViewer()
{
    if (mGetItemKind != 2) {
        PlayerMgr* sPlayerMgr2 = sPlayerMgr;
        if (!sPlayerMgr2->isGameOverRunning() && !sPlayerMgr2->isGetDemoRunning()) {
            s32 stepTimer = (s16)((u16)mStepTimer + 1);
            mStepTimer = stepTimer;
            if (stepTimer >= 0xA0) mStateMachine.change(0);
        }
    }
}

void MainSystemBase::showRupees()
{
    u8 shownFlags = mShownFlags;
    if (shownFlags << 0x1D >= 0) {
        mRupeeAnim.stop();
        mRupeeAnim.mLayout = mLayout;
        mRupeeAnim.mIndex = 5;
        mRupeeAnim.mMode = 0;
        mRupeeAnim.play(1.0f);
        mShownFlags |= 4;
    }
}

void MainSystemBase::exitCollect()
{
    showButtons();
    showRupeesAndBButton();
    mItemMenu->showAfterMap();
    mFlags &= ~64;
    sSceneMgr->setPaused(false);
    sSoundMgr->resumeAfterMenu();
}

void MainSystemBase::enterCollect()
{
    sSoundMgr->pauseForMenu();
    sSceneMgr->setPaused(true);
    mFlags |= 64;
    hideButtons();
    hideRupeesAndBButton();
    mItemMenu->hideForMap();
    mStepMachine.change(0xA);
}

void MainSystemBase::executeWarpPointAdd()
{
    mStepMachine.execute();
}

// Called with the screen for a new item: the map makes room for the item panels.
void MainSystemBase::enterItemViewer()
{
    InOutWidget* contents = mContents;
    if (contents) contents->requestClose();
    mItemMenu->openForGetItem(mGetItemKind);
    if (!mItemMenu->isSelectionDone()) {
        s32 v5 = data_006A63D4;
        s32 v6 = data_006A63D8;
        mAnimDelegate.mOwner = this;
        mAnimDelegate.mFunction[0] = v5;
        mAnimDelegate.mFunction[1] = v6;
    } else {
        hideButtons();
    }
    mStepTimer = 0;
}

void MainSystemBase::enterStepCollectOpen()
{

}

void MainSystemBase::enterStepCollectWait()
{
    InOutWidget* contents = mContents;
    if (!contents || ((u8)contents->mState == 0 && (u8)contents->mNextState == 0)) return;
    contents->requestClose();
    mContents->skipOut();
}

void MainSystemBase::endItemShortCut()
{
    mShortCutButton->requestClose();
    mItemAnim.mLayout = mLayout;
    mItemAnim.mIndex = 16;
    mItemAnim.mMode = 0;
    s32 v2 = data_006A63E4;
    s32 v3 = data_006A63E8;
    mAnimDelegate.mOwner = this;
    mAnimDelegate.mFunction[0] = v2;
    mAnimDelegate.mFunction[1] = v3;
    mShowAnim = &mItemAnim;
    mShowDelegate = &mAnimDelegate;
    if (&mItemAnim) mItemAnim.play(1.0f);
    mAnimStep = 1;
}

void MainSystemBase::exitWarpPointAdd()
{
    showButtons();
    showRupeesAndBButton();
    mItemMenu->showAfterMap();
    mPadIndex = 0;
    u16* p = &sMenuMgr->mFlags;
    *p |= 8;
}

void MainSystemBase::enterStepCollectClose()
{
    sMenuMgr->closeCollectMenu();
}

void MainSystemBase::enterWarpPointAdd()
{
    hideButtons();
    hideRupeesAndBButton();
    mItemMenu->hideForMap();
    mPadIndex = 1;
    u16* p = &sMenuMgr->mFlags;
    *p &= ~8;
    mStepMachine.change(8);
}

void MainSystemBase::enableMapTouch()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && mContents == fieldMap) {
        fieldMap->enableTouch();
        return;
    }
    DungeonMap* dungeonMap = mDungeonMap;
    if (!dungeonMap || mContents != dungeonMap) return;
    dungeonMap->enableTouch();
}

void MainSystemBase::exitStepTutorialKinsta()
{
    sMenuMgr->enableMapTouchForKinsta();
    mCollectButton->enableTouch();
    mBellButton->enableTouch();
    mItemButton->enableTouch();
    mPadIndex = 0;
}

void MainSystemBase::enterStepTutorialKinsta()
{
    sMenuMgr->disableMapTouchForKinsta();
    mCollectButton->disableTouch();
    mBellButton->disableTouch();
    mItemButton->disableTouch();
    mPadIndex = 1;
}

// The dungeon map is locked again here, not unlocked: it seems to be a mistake of the game.
void MainSystemBase::enableMapTouchForKinsta()
{
    FieldMap* fieldMap = mFieldMap;
    if (fieldMap && mContents == fieldMap) {
        fieldMap->enableTouchForKinsta();
        return;
    }
    DungeonMap* dungeonMap = mDungeonMap;
    if (!dungeonMap || mContents != dungeonMap) return;
    dungeonMap->disableTouch();
}

void MainSystemBase::onHidden()
{
    removeFocusWindow(sWindowFocusMgr, this);
    mFlags |= 3;
    AnimTouchButton* bellButton = mBellButton;
    bellButton->onHidden();
    bellButton->mNextState = 0;
    bellButton->mState = 0;
    AnimTouchButton* collectButton = mCollectButton;
    collectButton->onHidden();
    collectButton->mNextState = 0;
    collectButton->mState = 0;
    AnimTouchButton* itemButton = mItemButton;
    itemButton->onHidden();
    itemButton->mNextState = 0;
    itemButton->mState = 0;
    AnimTouchButton* shortCutButton = mShortCutButton;
    shortCutButton->onHidden();
    shortCutButton->mNextState = 0;
    shortCutButton->mState = 0;
    removeWidget(mBellButton);
    removeWidget(mCollectButton);
    removeWidget(mItemButton);
    mItemMenu->requestClose();
    mItemMenu->skipOut();
    removeWidget(mItemMenu);
    InOutWidget* contents = mContents;
    if (contents) {
        if ((u8)contents->mState != 0 || (u8)contents->mNextState != 0) {
            contents->requestClose();
            mContents->skipOut();
        }
        removeWidget(mContents);
        mContents = NULL;
    }
    InOutWidget::onHidden();
}

void MainSystemBase::exitStage()
{
    mItemMenu->cancelSelection();
    if (((u8)mState == 3 && (u8)mNextState == 3 && (u8)mStateMachine.mState == 4) || (u8)mStateMachine.mState == 5) {
        mItemMenu->hide(true);
        mStateMachine.change(0);
    }
    InOutWidget* contents = mContents;
    if (contents) {
        FieldMap* fieldMap = mFieldMap;
        if (contents == fieldMap) fieldMap->exitStage();
    }
}

void MainSystemBase::updateBButtonIcon()
{
    s32 icon;
    nw::lyt::Pane* swordPane;
    nw::lyt::Pane* swordPane2;
    s32 isSwimShown;
    nw::lyt::Pane* swimPane;
    nw::lyt::Pane* newSwordPane;
    AnimLayout* layout;
    nw::lyt::Pane* swordPane3;
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    if (sPlayerMgr2->isSwimming()) {
        icon = 5;
    } else {
        icon = sPlayerMgr2->getItemLevel(0);
        if (icon != 0) {
            s32 swordLevel = sPlayerMgr2->getSwordLevel();
            icon = 1;
            if (swordLevel != 0) {
                if (swordLevel == 1) {
                    icon = 2;
                } else if (swordLevel == 2) {
                    icon = 3;
                } else if (swordLevel == 3) {
                    icon = 4;
                }
            }
        }
    }
    mBButtonIcon = (BButtonIcon)icon;
    switch (icon) {
    case 0:
        swordPane = mSwordPane;
        if (swordPane) mLayout->setPaneVisible(swordPane, 0);
        mLayout->setPaneVisible(mSwimPane, 0);
        return;
    case 1: case 2: case 3: case 4:
        swordPane2 = mSwordPane;
        if (swordPane2) mLayout->setPaneVisible(swordPane2, 0);
        newSwordPane = findSwordPane(mBButtonIcon);
        mSwordPane = newSwordPane;
        mLayout->setPaneVisible(newSwordPane, 1);
        layout = mLayout;
        isSwimShown = 0;
        swimPane = mSwimPane;
        break;
    case 5:
        swordPane3 = mSwordPane;
        if (swordPane3) mLayout->setPaneVisible(swordPane3, 0);
        layout = mLayout;
        isSwimShown = 1;
        swimPane = mSwimPane;
        break;
    default:
        return;
    }
    layout->setPaneVisible(swimPane, isSwimShown);
}

void MainSystemBase::executeItem()
{
    mStepMachine.execute();
}

void MainSystemBase::executeWarp()
{
    mStepMachine.execute();
}

MainSystemBase::MainSystemBase(MenuSaveData* a1)
    : LayoutWindow(0)
{
    s32 b64[5];
    s32 b50[6];
    s32 string[3];
    f32 x;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mStepMachine.mOwner = NULL;
    mStepMachine.mEnter = NULL;
    mStepMachine.mExecute = NULL;
    mStepMachine.mExit = NULL;
    mBaseAnim.mMode = 0;
    mBaseAnim.mIndex = -1;
    mBaseAnim.mFrame = 0.0f;
    mBaseAnim.mLayout = NULL;
    mRupeeAnim.mMode = 0;
    mRupeeAnim.mIndex = -1;
    mRupeeAnim.mFrame = 0.0f;
    mRupeeAnim.mLayout = NULL;
    mRupeeMessage.mText = NULL;
    mRupeeMessage.mFile = NULL;
    mRupeeMessage.mIndex = -1;
    mRupeeMessage.mSize = 0;
    mRupeeWriter = new MessageWriter(0x400, NULL, false);
    mRupeePane = NULL;
    mIconAnim.mMode = 0;
    mIconAnim.mIndex = -1;
    mIconAnim.mFrame = 0.0f;
    mIconAnim.mLayout = NULL;
    mBButtonAnim.mMode = 0;
    mBButtonAnim.mIndex = -1;
    mBButtonAnim.mFrame = 0.0f;
    mBButtonAnim.mLayout = NULL;
    mSwordPane = NULL;
    mSwimPane = NULL;
    mBButtonPane = NULL;
    mBButtonIcon = cBButtonIcon_None;
    mBellAnim.mMode = 0;
    mBellAnim.mIndex = -1;
    mBellAnim.mFrame = 0.0f;
    mBellAnim.mLayout = NULL;
    mBellButton = NULL;
    mCollectAnim.mMode = 0;
    mCollectAnim.mIndex = -1;
    mCollectAnim.mFrame = 0.0f;
    mCollectAnim.mLayout = NULL;
    mCollectButton = NULL;
    mItemAnim.mMode = 0;
    mItemAnim.mIndex = -1;
    mItemAnim.mFrame = 0.0f;
    mItemAnim.mLayout = NULL;
    mItemButton = NULL;
    mContents = NULL;
    mPressedButton = NULL;
    mDungeonMap = NULL;
    mFieldMap = NULL;
    mItemMenu = new ItemMenu(0x14, (s32)a1->mItemOrder);
    mMapSlits = NULL;
    mPlayerPosition.x = 0.0f;
    mPlayerPosition.y = 0.0f;
    mPlayerPosition.z = 0.0f;
    mIsRaceGoalShown = false;
    mIsButtonPressed = false;
    mRupeeNum = -1;
    mShownFlags = 0;
    mShowAnim = NULL;
    mHideAnim = NULL;
    mShowDelegate = NULL;
    mHideDelegate = NULL;
    mAnimStep = 0;
    mAnimDelegate.mOwner = NULL;
    s32 v3 = data_006A6408;
    mAnimDelegate.mFunction[0] = data_006A6404;
    mAnimDelegate.mFunction[1] = v3;
    mGetItemKind = 0;
    mIsIconOut = false;
    unk19E = 0;
    new (((sead::SafeString*)string)) sead::SafeString(data_00713D58);
    init((*(sead::SafeString*)string), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0x13);
    layout->addTrack(0, "InIcon", NULL);
    layout->addTrack(1, "OutIcon", NULL);
    field<s32>(b50, 0xC) = 2;
    const char* p3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Bbtn_00"))->cstr();
    nw::lyt::Group* group = layout->mLayout->mGroupContainer->findGroupByName(p3);
    layout->addTrack(field<s32>(b50, 0xC), "Out", group);
    field<s32>(b50, 0xC) = 3;
    const char* p4 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Bbtn_00"))->cstr();
    nw::lyt::Group* group2 = layout->mLayout->mGroupContainer->findGroupByName(p4);
    layout->addTrack(field<s32>(b50, 0xC), "In", group2);
    field<s32>(b50, 0xC) = 4;
    const char* p5 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Rupee_00"))->cstr();
    nw::lyt::Group* group3 = layout->mLayout->mGroupContainer->findGroupByName(p5);
    layout->addTrack(field<s32>(b50, 0xC), "Out", group3);
    field<s32>(b50, 0xC) = 5;
    const char* p6 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Rupee_00"))->cstr();
    nw::lyt::Group* group4 = layout->mLayout->mGroupContainer->findGroupByName(p6);
    layout->addTrack(field<s32>(b50, 0xC), "In", group4);
    field<s32>(b50, 0xC) = 6;
    const char* p7 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Warp_00"))->cstr();
    nw::lyt::Group* group5 = layout->mLayout->mGroupContainer->findGroupByName(p7);
    layout->addTrack(field<s32>(b50, 0xC), "Out", group5);
    field<s32>(b50, 0xC) = 7;
    const char* p8 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Warp_00"))->cstr();
    nw::lyt::Group* group6 = layout->mLayout->mGroupContainer->findGroupByName(p8);
    layout->addTrack(field<s32>(b50, 0xC), "In", group6);
    field<s32>(b50, 0xC) = 8;
    const char* p9 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Collect_00"))->cstr();
    nw::lyt::Group* group7 = layout->mLayout->mGroupContainer->findGroupByName(p9);
    layout->addTrack(field<s32>(b50, 0xC), "Out", group7);
    field<s32>(b50, 0xC) = 9;
    const char* p10 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Collect_00"))->cstr();
    nw::lyt::Group* group8 = layout->mLayout->mGroupContainer->findGroupByName(p10);
    layout->addTrack(field<s32>(b50, 0xC), "In", group8);
    field<s32>(b50, 0xC) = 0xA;
    const char* p11 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Collect_00"))->cstr();
    nw::lyt::Group* group9 = layout->mLayout->mGroupContainer->findGroupByName(p11);
    layout->addTrack(field<s32>(b50, 0xC), "Out2Btn", group9);
    field<s32>(b50, 0xC) = 0xB;
    const char* p12 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Collect_00"))->cstr();
    nw::lyt::Group* group10 = layout->mLayout->mGroupContainer->findGroupByName(p12);
    layout->addTrack(field<s32>(b50, 0xC), "In2Btn", group10);
    field<s32>(b50, 0xC) = 0xC;
    const char* p13 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_00"))->cstr();
    nw::lyt::Group* group11 = layout->mLayout->mGroupContainer->findGroupByName(p13);
    layout->addTrack(field<s32>(b50, 0xC), "Out", group11);
    field<s32>(b50, 0xC) = 0xD;
    const char* p14 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_00"))->cstr();
    nw::lyt::Group* group12 = layout->mLayout->mGroupContainer->findGroupByName(p14);
    layout->addTrack(field<s32>(b50, 0xC), "In", group12);
    field<s32>(b50, 0xC) = 0xE;
    const char* p15 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_00"))->cstr();
    nw::lyt::Group* group13 = layout->mLayout->mGroupContainer->findGroupByName(p15);
    layout->addTrack(field<s32>(b50, 0xC), "Out2Btn", group13);
    field<s32>(b50, 0xC) = 0xF;
    const char* p16 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_00"))->cstr();
    nw::lyt::Group* group14 = layout->mLayout->mGroupContainer->findGroupByName(p16);
    layout->addTrack(field<s32>(b50, 0xC), "In2Btn", group14);
    field<s32>(b50, 0xC) = 16;
    const char* p17 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_01"))->cstr();
    nw::lyt::Group* group15 = layout->mLayout->mGroupContainer->findGroupByName(p17);
    layout->addTrack(field<s32>(b50, 0xC), "Out", group15);
    field<s32>(b50, 0xC) = 0x11;
    const char* p18 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_01"))->cstr();
    nw::lyt::Group* group16 = layout->mLayout->mGroupContainer->findGroupByName(p18);
    layout->addTrack(field<s32>(b50, 0xC), "In", group16);
    field<s32>(b50, 0xC) = 0x12;
    const char* p19 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Base_00"))->cstr();
    nw::lyt::Group* group17 = layout->mLayout->mGroupContainer->findGroupByName(p19);
    layout->addTrack(field<s32>(b50, 0xC), "Base", group17);
    nw::lyt::Pane* pane = findSwordPane(1);
    mLayout->setPaneVisible(pane, 0);
    nw::lyt::Pane* pane2 = findSwordPane(2);
    mLayout->setPaneVisible(pane2, 0);
    nw::lyt::Pane* pane3 = findSwordPane(3);
    mLayout->setPaneVisible(pane3, 0);
    nw::lyt::Pane* pane4 = findSwordPane(4);
    mLayout->setPaneVisible(pane4, 0);
    mSwimPane = layout->findPane("P_Swim_00");
    mBButtonPane = layout->findPane("P_Bbtn_00");
    nw::lyt::Pane* pane5 = mLayout->findPane((const char*)data_00713D5C);
    if (pane5) {
        s32 runtimeTypeInfo = pane5->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sTextBoxTypeInfo) goto L267;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane5 = NULL;
L267:;
    mRupeePane = pane5;
    sMessageMgr->getMessage(&mRupeeMessage, data_00713D58, (const char*)data_00713D5C);
    void* p20 = operator new(0x70);
    void* p21 = p20;
    if (p21) {
        new (p21) AnimTouchButton(mLayout, "L_Warp_00");
        p20 = p21;
    }
    mBellButton = (AnimTouchButton*)p20;
    void* p22 = operator new(0x70);
    void* p23 = p22;
    if (p23) {
        new (p23) AnimTouchButton(mLayout, "L_Collect_00");
        p22 = p23;
    }
    mCollectButton = (AnimTouchButton*)p22;
    void* p24 = operator new(0x70);
    void* p25 = p24;
    if (p25) {
        new (p25) AnimTouchButton(mLayout, "L_Item_00");
        p24 = p25;
    }
    mItemButton = (AnimTouchButton*)p24;
    field<u8>(field<s32>(p24, 0x14), 0x14) = 0x7F;
    mItemButton->mShortcutButtons = 0x1000;
    void* p26 = operator new(0x70);
    void* p27 = p26;
    if (p27) {
        new (p27) AnimTouchButton(mLayout, "L_Item_01");
        p26 = p27;
    }
    mShortCutButton = (AnimTouchButton*)p26;
    field<s32>(p26, 0x6C) = 0x1000;
    addWidget(mShortCutButton);
    mItemAnim.mLayout = mLayout;
    mItemAnim.mIndex = 16;
    mItemAnim.mMode = 0;
    mItemAnim.play(1.0f);
    mItemAnim.finish();
    mShownFlags |= 0xC;
    field<u8>(b64, 0x0) = 0xD;
    mStepMachine.initialize(this, *(u8*)b64);
    ((StateMachineBase*)&mStepMachine)->setName(0, "cStep_Map");
    f32 x154 = data_006A6254;
    f32 x155 = data_006A6258;
    f32 x156 = data_006A625C;
    f32 x157 = data_006A6260;
    f32 x158 = data_006A6264;
    f32 x159 = data_006A6268;
    field<u8>(b64, 0x0) = 0;
    StateMachine<MainSystemBase>::Enter* enter = mStepMachine.mEnter;
    field<f32>(enter, 0x0) = x154;
    field<f32>(enter, 0x4) = x155;
    StateMachine<MainSystemBase>::Execute* execute = mStepMachine.mExecute;
    field<f32>(execute, 0x0) = x156;
    field<f32>(execute, 0x4) = x157;
    StateMachine<MainSystemBase>::Exit* exit = mStepMachine.mExit;
    field<f32>(exit, 0x0) = x158;
    field<f32>(exit, 0x4) = x159;
    ((StateMachineBase*)&mStepMachine)->setName(1, "cStep_Tutorial");
    f32 x164 = data_006A626C;
    f32 x165 = data_006A6270;
    f32 x166 = data_006A6274;
    f32 x167 = data_006A6278;
    f32 x168 = data_006A627C;
    f32 x169 = data_006A6280;
    field<u8>(b64, 0x0) = 1;
    StateMachine<MainSystemBase>::Enter* enter2 = mStepMachine.mEnter;
    field<f32>(enter2, 0x8) = x164;
    field<f32>(enter2, 0xC) = x165;
    StateMachine<MainSystemBase>::Execute* execute2 = mStepMachine.mExecute;
    field<f32>(execute2, 0x8) = x166;
    field<f32>(execute2, 0xC) = x167;
    StateMachine<MainSystemBase>::Exit* exit2 = mStepMachine.mExit;
    field<f32>(exit2, 0x8) = x168;
    field<f32>(exit2, 0xC) = x169;
    ((StateMachineBase*)&mStepMachine)->setName(2, "cStep_BellGet");
    f32 x174 = data_006A6288;
    f32 x175 = data_006A628C;
    f32 x176 = data_006A6284;
    f32 x177 = data_006A6264;
    f32 x178 = data_006A6290;
    f32 x179 = data_006A6268;
    field<u8>(b64, 0x0) = 2;
    StateMachine<MainSystemBase>::Enter* enter3 = mStepMachine.mEnter;
    field<f32>(enter3, 0x10) = x176;
    field<f32>(enter3, 0x14) = x174;
    StateMachine<MainSystemBase>::Execute* execute3 = mStepMachine.mExecute;
    field<f32>(execute3, 0x10) = x175;
    field<f32>(execute3, 0x14) = x178;
    StateMachine<MainSystemBase>::Exit* exit3 = mStepMachine.mExit;
    field<f32>(exit3, 0x10) = x177;
    field<f32>(exit3, 0x14) = x179;
    ((StateMachineBase*)&mStepMachine)->setName(3, "cStep_BellOpen");
    f32 x184 = data_006A6294;
    f32 x185 = data_006A6298;
    f32 x186 = data_006A629C;
    f32 x187 = data_006A62A0;
    field<u8>(b64, 0x0) = 3;
    StateMachine<MainSystemBase>::Enter* enter4 = mStepMachine.mEnter;
    field<f32>(enter4, 0x18) = x184;
    field<f32>(enter4, 0x1C) = x185;
    StateMachine<MainSystemBase>::Execute* execute4 = mStepMachine.mExecute;
    field<f32>(execute4, 0x18) = x186;
    field<f32>(execute4, 0x1C) = x187;
    StateMachine<MainSystemBase>::Exit* exit4 = mStepMachine.mExit;
    field<f32>(exit4, 0x18) = x177;
    field<f32>(exit4, 0x1C) = x179;
    ((StateMachineBase*)&mStepMachine)->setName(4, "cStep_TutorialKinsta");
    f32 x192 = data_006A62A4;
    f32 x193 = data_006A62A8;
    f32 x194 = data_006A62AC;
    f32 x195 = data_006A62B0;
    f32 x196 = data_006A62B4;
    f32 x197 = data_006A62B8;
    field<u8>(b64, 0x0) = 4;
    StateMachine<MainSystemBase>::Enter* enter5 = mStepMachine.mEnter;
    field<f32>(enter5, 0x20) = x192;
    field<f32>(enter5, 0x24) = x193;
    StateMachine<MainSystemBase>::Execute* execute5 = mStepMachine.mExecute;
    field<f32>(execute5, 0x20) = x194;
    field<f32>(execute5, 0x24) = x195;
    StateMachine<MainSystemBase>::Exit* exit5 = mStepMachine.mExit;
    field<f32>(exit5, 0x20) = x196;
    field<f32>(exit5, 0x24) = x197;
    ((StateMachineBase*)&mStepMachine)->setName(5, "cStep_ItemOpen");
    f32 x202 = data_006A62BC;
    f32 x203 = data_006A62C4;
    f32 x204 = data_006A62C0;
    f32 x205 = data_006A6264;
    f32 x206 = data_006A62C8;
    f32 x207 = data_006A6268;
    field<u8>(b64, 0x0) = 5;
    StateMachine<MainSystemBase>::Enter* enter6 = mStepMachine.mEnter;
    field<f32>(enter6, 0x28) = x202;
    field<f32>(enter6, 0x2C) = x204;
    StateMachine<MainSystemBase>::Execute* execute6 = mStepMachine.mExecute;
    field<f32>(execute6, 0x28) = x203;
    field<f32>(execute6, 0x2C) = x206;
    StateMachine<MainSystemBase>::Exit* exit6 = mStepMachine.mExit;
    field<f32>(exit6, 0x28) = x205;
    field<f32>(exit6, 0x2C) = x207;
    ((StateMachineBase*)&mStepMachine)->setName(6, "cStep_ItemSelect");
    f32 x212 = data_006A62CC;
    f32 x213 = data_006A62D0;
    f32 x214 = data_006A62D4;
    f32 x215 = data_006A62D8;
    f32 x216 = data_006A62DC;
    f32 x217 = data_006A62E0;
    field<u8>(b64, 0x0) = 6;
    StateMachine<MainSystemBase>::Enter* enter7 = mStepMachine.mEnter;
    field<f32>(enter7, 0x30) = x212;
    field<f32>(enter7, 0x34) = x213;
    StateMachine<MainSystemBase>::Execute* execute7 = mStepMachine.mExecute;
    field<f32>(execute7, 0x30) = x214;
    field<f32>(execute7, 0x34) = x215;
    StateMachine<MainSystemBase>::Exit* exit7 = mStepMachine.mExit;
    field<f32>(exit7, 0x30) = x216;
    field<f32>(exit7, 0x34) = x217;
    ((StateMachineBase*)&mStepMachine)->setName(7, "cStep_ItemClose");
    f32 x222 = data_006A62E4;
    f32 x223 = data_006A62E8;
    f32 x224 = data_006A62EC;
    f32 x225 = data_006A62F0;
    f32 x226 = data_006A6264;
    f32 x227 = data_006A6268;
    field<u8>(b64, 0x0) = 7;
    StateMachine<MainSystemBase>::Enter* enter8 = mStepMachine.mEnter;
    field<f32>(enter8, 0x38) = x222;
    field<f32>(enter8, 0x3C) = x223;
    StateMachine<MainSystemBase>::Execute* execute8 = mStepMachine.mExecute;
    field<f32>(execute8, 0x38) = x224;
    field<f32>(execute8, 0x3C) = x225;
    StateMachine<MainSystemBase>::Exit* exit8 = mStepMachine.mExit;
    field<f32>(exit8, 0x38) = x226;
    field<f32>(exit8, 0x3C) = x227;
    ((StateMachineBase*)&mStepMachine)->setName(8, "cStep_WarpOpen");
    f32 x232 = data_006A62F4;
    f32 x233 = data_006A62F8;
    f32 x234 = data_006A62FC;
    f32 x235 = data_006A6300;
    field<u8>(b64, 0x0) = 8;
    StateMachine<MainSystemBase>::Enter* enter9 = mStepMachine.mEnter;
    field<f32>(enter9, 0x40) = x232;
    field<f32>(enter9, 0x44) = x233;
    StateMachine<MainSystemBase>::Execute* execute9 = mStepMachine.mExecute;
    field<f32>(execute9, 0x40) = x234;
    field<f32>(execute9, 0x44) = x235;
    StateMachine<MainSystemBase>::Exit* exit9 = mStepMachine.mExit;
    field<f32>(exit9, 0x40) = x226;
    field<f32>(exit9, 0x44) = x227;
    ((StateMachineBase*)&mStepMachine)->setName(9, "cStep_WarpClose");
    f32 x240 = data_006A6304;
    f32 x241 = data_006A6308;
    f32 x242 = data_006A630C;
    f32 x243 = data_006A6310;
    field<u8>(b64, 0x0) = 9;
    StateMachine<MainSystemBase>::Enter* enter10 = mStepMachine.mEnter;
    field<f32>(enter10, 0x48) = x240;
    field<f32>(enter10, 0x4C) = x241;
    StateMachine<MainSystemBase>::Execute* execute10 = mStepMachine.mExecute;
    field<f32>(execute10, 0x48) = x242;
    field<f32>(execute10, 0x4C) = x243;
    StateMachine<MainSystemBase>::Exit* exit10 = mStepMachine.mExit;
    field<f32>(exit10, 0x48) = x226;
    field<f32>(exit10, 0x4C) = x227;
    ((StateMachineBase*)&mStepMachine)->setName(0xA, "cStep_CollectOpen");
    f32 x248 = data_006A6314;
    f32 x249 = data_006A6318;
    f32 x250 = data_006A631C;
    f32 x251 = data_006A6320;
    field<u8>(b64, 0x0) = 0xA;
    StateMachine<MainSystemBase>::Enter* enter11 = mStepMachine.mEnter;
    field<f32>(enter11, 0x50) = x248;
    field<f32>(enter11, 0x54) = x249;
    StateMachine<MainSystemBase>::Execute* execute11 = mStepMachine.mExecute;
    field<f32>(execute11, 0x50) = x250;
    field<f32>(execute11, 0x54) = x251;
    StateMachine<MainSystemBase>::Exit* exit11 = mStepMachine.mExit;
    field<f32>(exit11, 0x50) = x226;
    field<f32>(exit11, 0x54) = x227;
    ((StateMachineBase*)&mStepMachine)->setName(0xB, "cStep_CollectWait");
    f32 x256 = data_006A6324;
    f32 x257 = data_006A6328;
    f32 x258 = data_006A632C;
    f32 x259 = data_006A6330;
    field<u8>(b64, 0x0) = 0xB;
    StateMachine<MainSystemBase>::Enter* enter12 = mStepMachine.mEnter;
    field<f32>(enter12, 0x58) = x256;
    field<f32>(enter12, 0x5C) = x257;
    StateMachine<MainSystemBase>::Execute* execute12 = mStepMachine.mExecute;
    field<f32>(execute12, 0x58) = x258;
    field<f32>(execute12, 0x5C) = x259;
    StateMachine<MainSystemBase>::Exit* exit12 = mStepMachine.mExit;
    field<f32>(exit12, 0x58) = x226;
    field<f32>(exit12, 0x5C) = x227;
    ((StateMachineBase*)&mStepMachine)->setName(0xC, "cStep_CollectClose");
    StateMachine<MainSystemBase>::Enter* enter13 = mStepMachine.mEnter;
    f32 x264 = data_006A6338;
    f32 x265 = data_006A633C;
    f32 x266 = data_006A6340;
    field<f32>(enter13, 0x60) = data_006A6334;
    field<f32>(enter13, 0x64) = x264;
    StateMachine<MainSystemBase>::Execute* execute13 = mStepMachine.mExecute;
    field<f32>(execute13, 0x60) = x265;
    field<f32>(execute13, 0x64) = x266;
    StateMachine<MainSystemBase>::Exit* exit13 = mStepMachine.mExit;
    field<f32>(exit13, 0x60) = x226;
    field<f32>(exit13, 0x64) = x227;
    field<u8>(b64, 0x0) = 6;
    mStateMachine.initialize(this, *(u8*)b64);
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Normal");
    f32 x275 = data_006A6344;
    f32 x276 = data_006A634C;
    f32 x277 = data_006A6348;
    f32 x278 = data_006A6350;
    field<u8>(b64, 0x0) = 0;
    StateMachine<MainSystemBase>::Enter* enter14 = mStateMachine.mEnter;
    field<f32>(enter14, 0x0) = x275;
    field<f32>(enter14, 0x4) = x277;
    StateMachine<MainSystemBase>::Execute* execute14 = mStateMachine.mExecute;
    field<f32>(execute14, 0x0) = x276;
    field<f32>(execute14, 0x4) = x278;
    StateMachine<MainSystemBase>::Exit* exit14 = mStateMachine.mExit;
    field<f32>(exit14, 0x0) = x226;
    field<f32>(exit14, 0x4) = x227;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_Warp");
    f32 x283 = data_006A6354;
    f32 x284 = data_006A6358;
    s32 v100 = data_006A6360;
    f32 x285 = data_006A635C;
    f32 x286 = data_006A6364;
    f32 x287 = data_006A6368;
    field<u8>(b64, 0x0) = 1;
    StateMachine<MainSystemBase>::Enter* enter15 = mStateMachine.mEnter;
    field<f32>(enter15, 0x8) = x283;
    field<f32>(enter15, 0xC) = x284;
    StateMachine<MainSystemBase>::Execute* execute15 = mStateMachine.mExecute;
    field<f32>(execute15, 0x8) = x285;
    field<s32>(execute15, 0xC) = v100;
    StateMachine<MainSystemBase>::Exit* exit15 = mStateMachine.mExit;
    field<f32>(exit15, 0x8) = x286;
    field<f32>(exit15, 0xC) = x287;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_WarpPointAdd");
    s32 v103 = data_006A6380;
    f32 x292 = data_006A6374;
    f32 x293 = data_006A6378;
    f32 x294 = data_006A637C;
    f32 x295 = data_006A636C;
    f32 x296 = data_006A6370;
    field<u8>(b64, 0x0) = 2;
    StateMachine<MainSystemBase>::Enter* enter16 = mStateMachine.mEnter;
    field<f32>(enter16, 0x10) = x295;
    field<f32>(enter16, 0x14) = x296;
    StateMachine<MainSystemBase>::Execute* execute16 = mStateMachine.mExecute;
    field<f32>(execute16, 0x10) = x292;
    field<f32>(execute16, 0x14) = x293;
    StateMachine<MainSystemBase>::Exit* exit16 = mStateMachine.mExit;
    field<f32>(exit16, 0x10) = x294;
    field<s32>(exit16, 0x14) = v103;
    ((StateMachineBase*)&mStateMachine)->setName(3, "cState_Collect");
    s32 v106 = data_006A6388;
    f32 x301 = data_006A638C;
    f32 x302 = data_006A6390;
    f32 x303 = data_006A6394;
    f32 x304 = data_006A6398;
    f32 x305 = data_006A6384;
    field<u8>(b64, 0x0) = 3;
    StateMachine<MainSystemBase>::Enter* enter17 = mStateMachine.mEnter;
    field<f32>(enter17, 0x18) = x305;
    field<s32>(enter17, 0x1C) = v106;
    StateMachine<MainSystemBase>::Execute* execute17 = mStateMachine.mExecute;
    field<f32>(execute17, 0x18) = x301;
    field<f32>(execute17, 0x1C) = x302;
    StateMachine<MainSystemBase>::Exit* exit17 = mStateMachine.mExit;
    field<f32>(exit17, 0x18) = x303;
    field<f32>(exit17, 0x1C) = x304;
    ((StateMachineBase*)&mStateMachine)->setName(4, "cState_Item");
    s32 v109 = data_006A639C;
    s32 v110 = data_006A63A0;
    s32 v111 = data_006A63AC;
    s32 v112 = data_006A63B0;
    s32 v114 = data_006A63A4;
    s32 v113 = data_006A63A8;
    field<u8>(b64, 0x0) = 4;
    StateMachine<MainSystemBase>::Enter* enter18 = mStateMachine.mEnter;
    field<s32>(enter18, 0x20) = v109;
    field<s32>(enter18, 0x24) = v110;
    StateMachine<MainSystemBase>::Execute* execute18 = mStateMachine.mExecute;
    field<s32>(execute18, 0x20) = v114;
    field<s32>(execute18, 0x24) = v113;
    StateMachine<MainSystemBase>::Exit* exit18 = mStateMachine.mExit;
    field<s32>(exit18, 0x20) = v111;
    field<s32>(exit18, 0x24) = v112;
    ((StateMachineBase*)&mStateMachine)->setName(5, "cState_ItemViewer");
    s32 v117 = data_006A63C4;
    s32 v118 = data_006A63C8;
    s32 v119 = data_006A63BC;
    s32 v120 = data_006A63C0;
    s32 v121 = data_006A63B4;
    s32 v122 = data_006A63B8;
    field<u8>(b64, 0x0) = 5;
    StateMachine<MainSystemBase>::Enter* enter19 = mStateMachine.mEnter;
    field<s32>(enter19, 0x28) = v121;
    field<s32>(enter19, 0x2C) = v122;
    StateMachine<MainSystemBase>::Execute* execute19 = mStateMachine.mExecute;
    field<s32>(execute19, 0x28) = v119;
    field<s32>(execute19, 0x2C) = v120;
    StateMachine<MainSystemBase>::Exit* exit19 = mStateMachine.mExit;
    field<s32>(exit19, 0x28) = v117;
    field<s32>(exit19, 0x2C) = v118;
    mStateMachine.change(0);
}

void FieldMap::enableTouch()
{
    mIsTouchDisabled = false;
    if (!mKinStaButton->mIsOn) {
        mScopeButton->setTouchable(true);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 mapTouchPane = (s32)mMapTouchPane;
        touchArea->mPane = (nw::lyt::Pane*)mapTouchPane;
        if (mapTouchPane != 0) mapTouchPane = 1;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = mapTouchPane != 0 ? flags | 64 : flags & ~64;
        bool v4 = sEventMgr->isFlagOn(0x20A);
        if (v4) mMapSwitch->setTouchable(true);
        if ((u8)mPinStockNum != 0) {
            TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
            pinBaseTouchArea->mFlags |= 64;
        }
    }
    mKinStaButton->setTouchable(true, false);
}

void FieldMap::enableTouchForKinsta()
{
    mIsTouchDisabled = false;
    mIsDisabledForKinsta = false;
    if (!mKinStaButton->mIsOn) {
        mScopeButton->setTouchable(true);
        mTouchArea->reset();
        TouchArea* touchArea = mTouchArea;
        s32 mapTouchPane = (s32)mMapTouchPane;
        touchArea->mPane = (nw::lyt::Pane*)mapTouchPane;
        if (mapTouchPane != 0) mapTouchPane = 1;
        u16 flags = touchArea->mFlags;
        touchArea->mFlags = mapTouchPane != 0 ? flags | 64 : flags & ~64;
        bool v4 = sEventMgr->isFlagOn(0x20A);
        if (v4) mMapSwitch->setTouchable(true);
        if ((u8)mPinStockNum != 0) {
            TouchArea* pinBaseTouchArea = mPinBaseTouchArea;
            pinBaseTouchArea->mFlags |= 64;
        }
    }
}

void ItemMenu::cancelSelection()
{
    s32 v;
    StateMachine<ItemMenu>* stateMachine;
    if ((u8)mStateMachine.mState == 2) {
        v = 0xB;
        stateMachine = &mStepMachine;
    } else {
        if ((u32)(mButtonX->mStateMachine.mState - 1) >= 5 && (u32)(mButtonY->mStateMachine.mState - 1) >= 5) return;
        mStepMachine.change(0xB);
        v = 2;
        stateMachine = &mStateMachine;
    }
    stateMachine->change(v);
}

void ItemMenu::hide(bool isInstant)
{
    s8 state = mStateMachine.mState;
    if (state == 3) {
        mStateMachine.change(0);
        if (isInstant) {
            unk1B8.finish();
            ((LayoutAnim*)((u8*)this + 0x1C4))->finish();
        }
    } else if (state == 1 && (u8)mStepMachine.mState == 0) {
        mStateMachine.change(0);
        playSE(sead::SafeString("SE_S_ITEM_SELECT_DISAPPEAR"), NULL);
    }
}

void ItemMenu::hideForMap()
{
    if ((u8)mStateMachine.mState != 0) return;
    mStateMachine.change(4);
}

void SoundMgr::resumeAfterMenu()
{
    mBgmMgr->restoreAfterMenu();
    m3DMgr->restoreFxSend(0x1E);
    mSourceMgr->restoreAfterMenu(0x1E);
    mAreSndObjsPaused = false;
}

void SoundMgr::pauseForMenu()
{
    mBgmMgr->lowerForMenu();
    m3DMgr->setFxSend(0, 0.0f);
    mSourceMgr->setFaderForMenu(0, 0.0f);
    mAreSndObjsPaused = true;
}

bool MenuMgr::openCollectMenu()
{
    GuideWindow* guideWindow;
    if (!sEventMgr->mCurrent && !sFaderMgr->isFading() && !sSceneMgr->mIsPaused) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if ((u16)mBottomSlot.mIndex == 3) {
            if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) return false;
            window->mNextState = 1;
            guideWindow = mGuideWindow;
            if (!guideWindow) return true;
        } else {
            if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0)) {
                window->requestClose();
                mBottomSlot.mWindow->skipOut();
            }
            LayoutWindow* layoutWindow = mBottomSlot.create(3);
            if (layoutWindow) layoutWindow->mNextState = 1;
            guideWindow = mGuideWindow;
            if (!guideWindow) return true;
        }
        guideWindow->show(1);
        return true;
    }
    return false;
}

void MenuMgr::closeCollectMenu()
{
    if ((u16)mBottomSlot.mIndex == 3) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window) window->requestClose();
    }
    LayoutWindow* window2 = mTopSlot.mWindow;
    if (window2 && ((u8)window2->mState != 0 || (u8)window2->mNextState != 0) && (u16)mTopSlot.mIndex == 2) {
        window2->requestClose();
        mTopSlot.mWindow->skipOut();
    }
    GuideWindow* guideWindow = mGuideWindow;
    if (!guideWindow) return;
    guideWindow->hide();
}

void MenuMgr::disableMapTouchForKinsta()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->disableMapTouchForKinsta();
}

void MenuMgr::enableMapTouchForKinsta()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->enableMapTouchForKinsta();
}

bool PlayerMgr::isSwimming()
{
    return mStateMgr->isSwimming();
}

bool PlayerMgr::canRingBell()
{
    return mStateMgr->mCanRingBell;
}

nw::lyt::Pane* MainSystemBase::findSwordPane(s32 icon)
{
    if (icon == 2) return mLayout->findPane("P_MSword_00");
    if (icon == 3) return mLayout->findPane("P_MSword_01");
    if (icon == 4) return mLayout->findPane("P_MSword_02");
    return mLayout->findPane("P_Sword_00");
}

// Rupees, B button and item button are all in and still.
bool MainSystemBase::areButtonsShown()
{
    s32 v3;
    if ((mShownFlags & 4) != 0 && !mRupeeAnim.isPlaying() && (mShownFlags & 8) != 0 && !mBButtonAnim.isPlaying()) {
        AnimTouchButton* itemButton = mItemButton;
        if ((u8)itemButton->mState == 3 && (u8)itemButton->mNextState == 3) {
            v3 = 1;
            return v3;
        }
    }
    v3 = 0;
    return v3;
}

bool MainSystemBase::isTutorialKinsta()
{
    return (u8)mStepMachine.mState == 4 ? 1 : 0;
}

bool MainSystemBase::isItemMenuReady()
{
    s32 v2;
    s8 state = mStateMachine.mState;
    if ((((u8)mState == 3 && (u8)mNextState == 3 && state == 4) || state == 5) && mItemMenu->isReady()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool MainSystemBase::isItemMenuOpen()
{
    return (u8)mState == 3 && (u8)mNextState == 3 && (u8)mStateMachine.mState == 4 ? 1 : 0;
}

bool MainSystemBase::isWarpMapOpen()
{
    FieldMap* fieldMap = mFieldMap;
    return fieldMap && (u8)fieldMap->mState == 3 && (u8)fieldMap->mNextState == 3 && (u8)fieldMap->mStateMachine.mState == 0xA ? 1 : 0;
}
