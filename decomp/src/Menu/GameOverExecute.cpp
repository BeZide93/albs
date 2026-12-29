#include "Menu/GameOverExecute.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Event/LMS_Color.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/GameOver.hpp"
#include "Menu/GameOverButton.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void GameOver::executeSelectOK()
{
    GameOverButton* buttons = mButtons[1];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        mResult |= 2;
        mStateMachine.change(cState_End);
        return;
    }
    if (!mButtons[1]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pushed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pushed & 1) == 0) {
            if ((s32)(pushed & 2) != 0) {
                mStateMachine.change(cState_SelectCancel);
                GameOverButton* buttons2 = mButtons[0];
                buttons2->mDecideAnim.play(1.0f);
                buttons2->mIsDecided = true;
                sSoundMgr->playSE(sead::SafeString("SE_S_CANCEL"), NULL);
                return;
            }
            if ((s32)(pushed & 0xCC0000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectCancel);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_GAME_OVER_FINISH"), NULL);
            GameOverButton* buttons3 = mButtons[1];
            buttons3->mDecideAnim.play(1.0f);
            buttons3->mIsDecided = true;
        }
    }
}

void GameOver::executeBtnOutCnt()
{
    s16 index = mButtonAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mResult |= 1;
    mStateMachine.change(cState_RentItemBack);
}

void GameOver::executeBtnOutEnd()
{
    s16 index = mButtonAnim.mIndex;
    AnimLayout* layout = mLayout;
    if (index >= 0) {
        AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
        if (animLayoutTrack->mIsPlaying) return;
    }
    mStateMachine.change(cState_BtnInEnd);
}

void GameOver::enterBtnIn()
{
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    mButtons[0]->setText("Quit");
    mButtons[1]->setText("Continue");
    GameOverButton* buttons = mButtons[0];
    if (buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 2;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = false;
    }
    buttons->mLoopAnim.stop();
    buttons->mIsDecided = false;
    GameOverButton* buttons2 = mButtons[1];
    if (!buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 0;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = true;
    }
    buttons2->mLoopAnim.play(1.0f);
    buttons2->mIsDecided = false;
}

void GameOver::executeSelectCnt()
{
    GameOverButton* buttons = mButtons[1];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        mStateMachine.change(cState_BtnOutCnt);
        return;
    }
    if (!mButtons[1]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pushed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pushed & 1) == 0) {
            if ((s32)(pushed & 0xCC0000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectEnd);
            }
        } else {
            if ((u32)(sStageMgr->mLocation.mCourse - 9) > 0xC || (sEventMgr->isFlagOn(data_00713B30) && !sEventMgr->isFlagOn(data_00713B32))) {
                sSoundMgr->playSE(sead::SafeString("SE_S_GAME_OVER_CONTINUE"), NULL);
            } else {
                sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE_S"), NULL);
            }
            GameOverButton* buttons2 = mButtons[1];
            buttons2->mDecideAnim.play(1.0f);
            buttons2->mIsDecided = true;
        }
    }
}

void GameOver::executeSelectEnd()
{
    GameOverButton* buttons = mButtons[0];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        mStateMachine.change(cState_BtnOutEnd);
        return;
    }
    if (!mButtons[0]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pushed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pushed & 1) == 0) {
            if ((s32)(pushed & 0xCC0000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectCnt);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE_S"), NULL);
            GameOverButton* buttons2 = mButtons[0];
            buttons2->mDecideAnim.play(1.0f);
            buttons2->mIsDecided = true;
        }
    }
}

void GameOver::executeSelectHome()
{
    GameOverButton* buttons = mButtons[1];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        mResult |= 8;
        if (sEventMgr->isFlagOn(data_00713B28)) sPlayerMgr->setRentItemBack(true);
        mStateMachine.change(cState_End);
        return;
    }
    if (!mButtons[1]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pushed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pushed & 1) == 0) {
            if ((s32)(pushed & 0xCC0000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectDungeon);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_GAME_OVER_CONTINUE"), NULL);
            GameOverButton* buttons2 = mButtons[1];
            buttons2->mDecideAnim.play(1.0f);
            buttons2->mIsDecided = true;
        }
    }
}
