#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PauseButton.hpp"
#include "Menu/PauseWindow.hpp"
#include "Menu/PinParts.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

void PauseWindow::executeSelectCnt()
{
    PauseButton* continueButton = mButtons[1];
    if (continueButton->mIsDecided && !continueButton->mDecideAnim.isPlaying()) {
        sMenuMgr->leavePause();
        return;
    }
    if (!mButtons[1]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pressed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pressed & 1) == 0 && (s32)(pressed & 2) == 0) {
            if ((s32)(pressed & 0x10000) != 0 || (s32)(pressed & 0x100000) != 0 || (s32)(pressed & 0x20000) != 0 || (s32)(pressed & 0x200000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectEnd);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_PAUSE_OUT"), NULL);
            PauseButton* decidedButton = mButtons[1];
            decidedButton->mDecideAnim.play(1.0f);
            decidedButton->mIsDecided = true;
        }
    }
}

void PauseWindow::executeSelectEnd()
{
    PauseButton** button;
    PauseButton* endButton = mButtons[0];
    if (endButton->mIsDecided && !endButton->mDecideAnim.isPlaying()) {
        mStateMachine.change(cState_BtnOutEnd);
    } else if (!mButtons[0]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pressed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pressed & 1) == 0) {
            if ((s32)(pressed & 2) == 0) {
                if ((s32)(pressed & 0x10000) == 0 && (s32)(pressed & 0x100000) == 0 && (s32)(pressed & 0x20000) == 0 && (s32)(pressed & 0x200000) == 0) return;
                playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectCnt);
                return;
            }
            sSoundMgr->playSE(sead::SafeString("SE_S_PAUSE_OUT"), NULL);
            mStateMachine.change(cState_SelectCnt);
            button = &mButtons[1];
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE_S"), NULL);
            button = &mButtons[0];
        }
        PauseButton* decidedButton = *button;
        decidedButton->mDecideAnim.play(1.0f);
        decidedButton->mIsDecided = true;
    }
}

void PauseWindow::executeBtnOutCancel()
{
    if (!mButtonAnim.isPlaying() && !mPauseAnim.isPlaying() && !mCautionAnim.isPlaying()) mStateMachine.change(cState_BtnIn);
}

void PauseWindow::enterBtnInEnd()
{
    MessageInfo message;
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 8;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    PauseButton* okButton = mButtons[1];
    if (okButton->mIsSelected) {
        okButton->mSelectAnim.mMode = 2;
        okButton->mSelectAnim.play(1.0f);
        okButton->mIsSelected = false;
    }
    okButton->mLoopAnim.stop();
    okButton->mIsDecided = false;
    PauseButton* cancelButton = mButtons[0];
    if (!cancelButton->mIsSelected) {
        cancelButton->mSelectAnim.mMode = 0;
        cancelButton->mSelectAnim.play(1.0f);
        cancelButton->mIsSelected = true;
    }
    cancelButton->mLoopAnim.play(1.0f);
    cancelButton->mIsDecided = false;
    for (s32 i = 0; i < 2; i++) {
        sead::SafeString* label = &sPauseTSecondButtonNames[i];
        PauseButton* button = mButtons[safeIndex(i, 2)];
        if (button->mTextPane) {
            message.mText = NULL;
            message.mFile = NULL;
            message.mSize = 0;
            message.mIndex = -1;
            bool message2 = sMessageMgr->getMessage(&message, sPauseWindowFileName, *label);
            if (message2) {
                sead::WFixedSafeString<32> text;
                s32 length = (u16)message.copyText(&text);
                GameTextBox* textPane = button->mTextPane;
                const char16* string = text.cstr();
                textPane->setString(string, 0, length);
            }
        }
    }
}

void PauseWindow::enterSelectOK()
{
    PauseButton* okButton = mButtons[1];
    if (!okButton->mIsSelected) {
        okButton->mSelectAnim.mMode = 0;
        okButton->mSelectAnim.play(1.0f);
        okButton->mIsSelected = true;
    }
    okButton->mLoopAnim.play(1.0f);
    okButton->mIsDecided = false;
    PauseButton* cancelButton = mButtons[0];
    if (cancelButton->mIsSelected) {
        cancelButton->mSelectAnim.mMode = 2;
        cancelButton->mSelectAnim.play(1.0f);
        cancelButton->mIsSelected = false;
    }
    cancelButton->mLoopAnim.stop();
    cancelButton->mIsDecided = false;
}

void PauseWindow::executeSelectCancel()
{
    PauseButton* cancelButton = mButtons[0];
    if (cancelButton->mIsDecided && !cancelButton->mDecideAnim.isPlaying()) {
        mStateMachine.change(cState_BtnOutCancel);
        return;
    }
    if (!mButtons[0]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pressed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pressed & 1) == 0 && (s32)(pressed & 2) == 0) {
            if ((s32)(pressed & 0x40000) != 0 || (s32)(pressed & 0x400000) != 0 || (s32)(pressed & 0x80000) != 0 || (s32)(pressed & 0x800000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectOK);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_CANCEL"), NULL);
            PauseButton* decidedButton = mButtons[0];
            decidedButton->mDecideAnim.play(1.0f);
            decidedButton->mIsDecided = true;
        }
    }
}

void PauseWindow::enterBtnOutEnd()
{
    MessageInfo message;
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 7;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    mPauseAnim.mLayout = mLayout;
    mPauseAnim.mIndex = 3;
    mPauseAnim.mMode = 0;
    mPauseAnim.play(1.0f);
    mCautionAnim.mLayout = mLayout;
    mCautionAnim.mIndex = 4;
    mCautionAnim.mMode = 0;
    mCautionAnim.play(1.0f);
    if (mCautionPane) {
        message.mIndex = -1;
        message.mText = NULL;
        message.mFile = NULL;
        message.mSize = 0;
        if (sMessageMgr->getMessage(&message, sPauseWindowFileName, sPauseWindowCautionPaneName)) {
            mMessageWriter->start(&message);
            nw::lyt::Pane* cautionPane = mCautionPane;
            MessageWriter* messageWriter = mMessageWriter;
            messageWriter->mDrawnLineNum = 0;
            messageWriter->mDrawnPauseNum = 0;
            MessageWriter* messageWriter2 = mMessageWriter;
            vcall<void>(cautionPane, 0x60, (s32)messageWriter2->mText, 0, messageWriter2->mTextSize >> 1);
        }
    }
}

void PauseWindow::enterSelectCnt()
{
    PauseButton* continueButton = mButtons[1];
    if (!continueButton->mIsSelected) {
        continueButton->mSelectAnim.mMode = 0;
        continueButton->mSelectAnim.play(1.0f);
        continueButton->mIsSelected = true;
    }
    continueButton->mLoopAnim.play(1.0f);
    continueButton->mIsDecided = false;
    PauseButton* endButton = mButtons[0];
    if (endButton->mIsSelected) {
        endButton->mSelectAnim.mMode = 2;
        endButton->mSelectAnim.play(1.0f);
        endButton->mIsSelected = false;
    }
    endButton->mLoopAnim.stop();
    endButton->mIsDecided = false;
}

void PauseWindow::enterSelectEnd()
{
    PauseButton* continueButton = mButtons[1];
    if (continueButton->mIsSelected) {
        continueButton->mSelectAnim.mMode = 2;
        continueButton->mSelectAnim.play(1.0f);
        continueButton->mIsSelected = false;
    }
    continueButton->mLoopAnim.stop();
    continueButton->mIsDecided = false;
    PauseButton* endButton = mButtons[0];
    if (!endButton->mIsSelected) {
        endButton->mSelectAnim.mMode = 0;
        endButton->mSelectAnim.play(1.0f);
        endButton->mIsSelected = true;
    }
    endButton->mLoopAnim.play(1.0f);
    endButton->mIsDecided = false;
}

void PauseWindow::enterBtnOutCancel()
{
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 9;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    mPauseAnim.mLayout = mLayout;
    mPauseAnim.mIndex = 2;
    mPauseAnim.mMode = 0;
    mPauseAnim.play(1.0f);
    mCautionAnim.mLayout = mLayout;
    mCautionAnim.mIndex = 5;
    mCautionAnim.mMode = 0;
    mCautionAnim.play(1.0f);
}

void PauseWindow::enterSelectCancel()
{
    PauseButton* okButton = mButtons[1];
    if (okButton->mIsSelected) {
        okButton->mSelectAnim.mMode = 2;
        okButton->mSelectAnim.play(1.0f);
        okButton->mIsSelected = false;
    }
    okButton->mLoopAnim.stop();
    okButton->mIsDecided = false;
    PauseButton* cancelButton = mButtons[0];
    if (!cancelButton->mIsSelected) {
        cancelButton->mSelectAnim.mMode = 0;
        cancelButton->mSelectAnim.play(1.0f);
        cancelButton->mIsSelected = true;
    }
    cancelButton->mLoopAnim.play(1.0f);
    cancelButton->mIsDecided = false;
}

void PauseWindow::executeEnd()
{

}
