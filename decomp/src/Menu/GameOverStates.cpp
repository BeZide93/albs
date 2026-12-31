#include "Menu/GameOverStates.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjKinSta.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Field/Course.hpp"
#include "Field/MapFieldParts.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/GameOver.hpp"
#include "Menu/GameOverButton.hpp"
#include "Menu/GameOverButtonText.hpp"
#include "Menu/GameOverExecute.hpp"
#include "Menu/MapMgr.hpp"
#include "Message/MessageWriter.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern u16 data_00713B2A;
extern u16 data_00713B2C;
extern u16 data_00713B2E;
extern s32 data_00713B34;
extern s32 data_00713B38;

void GameOver::playEndAnim()
{
    mEndAnim.mMode = 0;
    mEndAnim.play(1.0f);
}

void GameOver::executeBtnOutCancel()
{
    s16 index = mButtonAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_BtnIn);
}

void GameOver::enterBtnInCnt()
{
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    mButtons[1]->setText((mResult & 16) != 0 ? "BlackSmith" : "House");
    mButtons[0]->setText("Dungeon");
    GameOverButton* buttons = mButtons[1];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[0];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
}

void GameOver::enterBtnInEnd()
{
    MessageInfo message;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    mButtons[0]->setText("Cancel");
    mButtons[1]->setText("OK");
    GameOverButton* buttons = mButtons[0];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[1];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
    mWindowAnim.mMode = 0;
    mWindowAnim.play(1.0f);
    if (mWindowText) {
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        if (sMessageMgr->getMessage(&message, sGameOverLayoutName, sGameOverMessagePaneName)) {
            mMessageWriter->start(&message);
            GameTextBox* windowText = mWindowText;
            MessageWriter* messageWriter = mMessageWriter;
            messageWriter->mDrawnLineNum = 0;
            messageWriter->mDrawnPauseNum = 0;
            MessageWriter* messageWriter2 = mMessageWriter;
            windowText->setString(messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
        }
    }
}

void GameOver::enterSelectOK()
{
    GameOverButton* buttons = mButtons[1];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[0];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
}

void GameOver::executeRentItemBack()
{
    if (mIsRentItemBackDone) {
        if ((u32)(sStageMgr->mLocation.mCourse - 9) > 0xC) {
            u8 result = mResult;
            if ((result & 32) == 0) {
                mResult = result | 8;
                if (!sEventMgr->isFlagOn(data_00713B28)) goto L2C;
                sPlayerMgr->setRentItemBack(true);
                goto L2C;
            }
        }
        if (!sEventMgr->isFlagOn(data_00713B30) || sEventMgr->isFlagOn(data_00713B32)) {
            mStateMachine.change(cState_BtnInCnt);
            return;
        }
        mResult |= 4;
    L2C:;
        mStateMachine.change(cState_End);
    }
}

void GameOver::executeSelectCancel()
{
    GameOverButton* buttons = mButtons[0];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        mStateMachine.change(cState_BtnOutCancel);
        return;
    }
    if (!mButtons[0]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pushed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pushed & 3) == 0) {
            if ((s32)(pushed & 0xCC0000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectOK);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_CANCEL"), NULL);
            GameOverButton* buttons2 = mButtons[0];
            buttons2->mDecideAnim.play(1.0f);
            buttons2->mIsDecided = true;
        }
    }
}

void GameOver::enterBtnOutCnt()
{
    removeFocusWindow(sWindowFocusMgr, NULL);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    mButtonAnim.mMode = 2;
    mButtonAnim.play(1.0f);
    if (sEventMgr->isFlagOn(data_00713B2A) && (sEventMgr->isAnyFlagOn(data_00713B2C, data_00713B2E) ^ 1) != 0) mResult |= 16;
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2->mLocation.mCourse == cCourse_FieldDark && sStageMgr2->mLocation.mStage == data_00713B34 && sMapMgr->isFlagOn(data_00713B38, 0)) mResult |= 32;
}

void GameOver::enterBtnOutEnd()
{
    mButtonAnim.mMode = 2;
    mButtonAnim.play(1.0f);
}

void GameOver::enterSelectCnt()
{
    GameOverButton* buttons = mButtons[1];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[0];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
}

void GameOver::enterSelectEnd()
{
    GameOverButton* buttons = mButtons[1];
    if (buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 2;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = false;
    }
    buttons->mLoopAnim.stop();
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[0];
    if (!buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 0;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = true;
    }
    buttons2->mLoopAnim.play(1.0f);
    buttons2->mIsDecided = false;
}

void GameOver::executeSelectDungeon()
{
    GameOverButton* buttons = mButtons[0];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        mResult |= 4;
        mStateMachine.change(cState_End);
        return;
    }
    if (!mButtons[0]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pushed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pushed & 1) == 0) {
            if ((s32)(pushed & 0xCC0000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectHome);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_GAME_OVER_CONTINUE"), NULL);
            GameOverButton* buttons2 = mButtons[0];
            buttons2->mDecideAnim.play(1.0f);
            buttons2->mIsDecided = true;
        }
    }
}

void GameOver::enterSelectHome()
{
    GameOverButton* buttons = mButtons[1];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[0];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
}

void GameOver::enterBtnOutCancel()
{
    mButtonAnim.mMode = 2;
    mButtonAnim.play(1.0f);
    mWindowAnim.mMode = 2;
    mWindowAnim.play(1.0f);
}

void GameOver::enterRentItemBack()
{
    mIsRentItemBackDone = false;
}

void GameOver::enterSelectCancel()
{
    GameOverButton* buttons = mButtons[0];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[1];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
}

void GameOver::enterSelectDungeon()
{
    GameOverButton* buttons = mButtons[0];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[1];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
}

void GameOver::executeEnd()
{

}
