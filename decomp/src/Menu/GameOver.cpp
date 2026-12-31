#include "Menu/GameOverParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/GameOver.hpp"
#include "Menu/GameOverButton.hpp"
#include "Menu/GameOverButtonText.hpp"
#include "Menu/GameOverStates.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void PlayerMgr::addGameOver()
{
    PlayerObject* player = mPlayer;
    s32 gameOverNum = player->mItems.mGameOverNum + 1;
    player->mItems.mGameOverNum = gameOverNum;
    if ((u32)gameOverNum > 0x1869F) gameOverNum = 0x1869F;
    player->mItems.mGameOverNum = gameOverNum;
}

void GameOver::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void GameOver::startWait()
{
    LayoutWidget::startWait();
    mIsWaiting = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
    mStateMachine.change(cState_Wait);
}

void GameOver::startIn()
{
    mResult = 0;
    mEndAnim.showFirstFrame();
    InOutWidget::startIn();
    mButtonAnim.mMode = 0;
    mButtonAnim.showFirstFrame();
    mWindowAnim.mMode = 0;
    mWindowAnim.showFirstFrame();
    mIsWaiting = false;
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, false);
    for (s32 i = 0; i < 2; i++) {
        addWidget(mButtons[safeIndex(i, 2)]);
        GameOverButton* button = mButtons[safeIndex(i, 2)];
        if ((u8)button->mState == 0 && (u8)button->mNextState == 0) mButtons[safeIndex(i, 2)]->mNextState = 1;
    }
    sSoundMgr->playSE(sead::SafeString("SE_S_GAME_OVER"), NULL);
}

bool GameOver::isOutDone()
{
    s32 isDone = InOutWidget::isOutDone();
    for (s32 i = 0; i < 2; i++) {
        GameOverButton* button = mButtons[safeIndex(i, 2)];
        if ((u8)button->mState != 0 || (u8)button->mNextState != 0) {
            isDone = 0;
            GameOverButton* shownButton = mButtons[safeIndex(i, 2)];
            if ((u8)shownButton->mState == 3 && (u8)shownButton->mNextState == 3) mButtons[safeIndex(i, 2)]->requestOut();
        }
    }
    return isDone;
}

void GameOver::startOut()
{
    InOutWidget::startOut();
    for (s32 i = 0; i < 2; i++) {
        GameOverButton* buttons = mButtons[safeIndex(i, 2)];
        if ((u8)buttons->mState == 3) {
            buttons = (GameOverButton*)(u8)buttons->mNextState;
            if ((u32)(s32)buttons == (u32)3) {
                buttons = mButtons[safeIndex(i, 2)];
                buttons->requestOut();
            }
        }
    }
}

void GameOver::enterEnd()
{
    setWindowFocusEnabled(sWindowFocusMgr, false);
}

void GameOver::executeBtnInCnt()
{
    s16 index = mButtonAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* track = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (track->mIsPlaying) return;
    }
    mButtonAnim.stop();
    mStateMachine.change(cState_SelectHome);
}

void GameOver::executeBtnInEnd()
{
    if (!mButtonAnim.isPlaying()) mStateMachine.change(cState_SelectCancel);
}

void GameOver::enterWait()
{
    mResult = 0;
}

void GameOver::onHidden()
{
    InOutWidget::onHidden();
    mIsWaiting = false;
    mResult = 0;
    removeFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    for (s32 i = 0; i < 2; i++) {
        GameOverButton* button = mButtons[safeIndex(i, 2)];
        if ((u8)button->mState != 0 || (u8)button->mNextState != 0) {
            GameOverButton* shownButton = mButtons[safeIndex(i, 2)];
            shownButton->onHidden();
            shownButton->mNextState = 0;
            shownButton->mState = 0;
        }
        removeWidget(mButtons[safeIndex(i, 2)]);
    }
}

void GameOver::executeWait()
{
    if (mStateMachine.mTimer > 0xA) {
        sPlayerMgr->addGameOver();
        mStateMachine.change(cState_BtnIn);
    }
}

GameOver::GameOver()
    : LayoutWindow(3)
{
    mButtonAnim.mMode = 0;
    mButtonAnim.mIndex = -1;
    mButtonAnim.mFrame = 0.0f;
    mButtonAnim.mLayout = NULL;
    mWindowAnim.mMode = 0;
    mWindowAnim.mIndex = -1;
    mWindowAnim.mFrame = 0.0f;
    mWindowAnim.mLayout = NULL;
    mEndAnim.mMode = 0;
    mEndAnim.mIndex = -1;
    mEndAnim.mFrame = 0.0f;
    mEndAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mResult = 0;
    mIsWaiting = false;
    mIsRentItemBackDone = false;
    mWindowText = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    sAreTextCommandsDynamic = true;
    init(sGameOverLayoutName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(4);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "InOutBtn", NULL);
    layout->addTrack(2, "InOutWin", NULL);
    layout->addTrack(3, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mButtonAnim.mLayout = layout;
    mButtonAnim.mIndex = 1;
    mButtonAnim.mMode = 0;
    mWindowAnim.mLayout = layout;
    mWindowAnim.mIndex = 2;
    mWindowAnim.mMode = 0;
    mEndAnim.mLayout = layout;
    mEndAnim.mIndex = 3;
    mEndAnim.mMode = 0;
    mButtons[0] = new GameOverButton(layout, "L_BtnL_00");
    mButtons[1] = new GameOverButton(layout, "L_BtnR_00");
    mStateMachine.initialize(this, 15);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &GameOver::enterWait, &GameOver::executeWait, NULL);
    mStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &GameOver::enterBtnIn, &GameOver::executeBtnIn, NULL);
    mStateMachine.registerState(cState_SelectCnt, "cState_SelectCnt", &GameOver::enterSelectCnt, &GameOver::executeSelectCnt, NULL);
    mStateMachine.registerState(cState_SelectEnd, "cState_SelectEnd", &GameOver::enterSelectEnd, &GameOver::executeSelectEnd, NULL);
    mStateMachine.registerState(cState_BtnOutCnt, "cState_BtnOutCnt", &GameOver::enterBtnOutCnt, &GameOver::executeBtnOutCnt, NULL);
    mStateMachine.registerState(cState_RentItemBack, "cState_RentItemBack", &GameOver::enterRentItemBack, &GameOver::executeRentItemBack, NULL);
    mStateMachine.registerState(cState_BtnInCnt, "cState_BtnInCnt", &GameOver::enterBtnInCnt, &GameOver::executeBtnInCnt, NULL);
    mStateMachine.registerState(cState_SelectDungeon, "cState_SelectDungeon", &GameOver::enterSelectDungeon, &GameOver::executeSelectDungeon, NULL);
    mStateMachine.registerState(cState_SelectHome, "cState_SelectHome", &GameOver::enterSelectHome, &GameOver::executeSelectHome, NULL);
    mStateMachine.registerState(cState_BtnOutEnd, "cState_BtnOutEnd", &GameOver::enterBtnOutEnd, &GameOver::executeBtnOutEnd, NULL);
    mStateMachine.registerState(cState_BtnInEnd, "cState_BtnInEnd", &GameOver::enterBtnInEnd, &GameOver::executeBtnInEnd, NULL);
    mStateMachine.registerState(cState_SelectOK, "cState_SelectOK", &GameOver::enterSelectOK, &GameOver::executeSelectOK, NULL);
    mStateMachine.registerState(cState_SelectCancel, "cState_SelectCancel", &GameOver::enterSelectCancel, &GameOver::executeSelectCancel, NULL);
    mStateMachine.registerState(cState_BtnOutCancel, "cState_BtnOutCancel", &GameOver::enterBtnOutCancel, &GameOver::executeBtnOutCancel, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &GameOver::enterEnd, &GameOver::executeEnd, NULL);
    mStateMachine.change(cState_Wait);
    nw::lyt::Pane* textPane = mLayout->findPane(sGameOverMessagePaneName);
    if (textPane) {
        s32 typeInfo = textPane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L255;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    textPane = NULL;
L255:;
    mWindowText = (GameTextBox*)textPane;
    if (textPane) {
        MessageWriter* messageWriter7 = mMessageWriter;
        messageWriter7->mTagProcessor = (GameTagProcessor*)((u8*)textPane + 0x114);
        field<s32>(textPane, 0x128) = (s32)messageWriter7;
    }
    mPriority = 0x11;
    sAreTextCommandsDynamic = false;
}
