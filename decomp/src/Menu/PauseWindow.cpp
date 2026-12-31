#include "Menu/PauseWindow.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/BellEvent.hpp"
#include "Event/Event.hpp"
#include "Event/FadeBgmVolumeAction.hpp"
#include "Event/GetDemoEvent.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Field/Course.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/MainGameScene.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidget.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Layout/Wipe.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/FaderTaskBaseTypes.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/BottomScreen.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/GuideWindow.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PauseButton.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SelectFrame.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/FaderBase.hpp"
#include "Scene/FaderKind.hpp"
#include "Scene/LoadingFader.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/BgmMgrTalk.hpp"
#include "Sound/BgmMgrTalkRestore.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SndObjState.hpp"
#include "Sound/SoundMgrParts.hpp"
#include "Sound/SoundSourceMgrFree.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticArrays5.hpp"
#include "System/StaticInitializersNpcTreasureHunter.hpp"
#include "Types.hpp"

extern u8 data_007261D8[];

void SndObjPool::free(SndObj* sound)
{
    sead::ListNode* next = sound->mListNode.mNext;
    if (!next) {
        next = sound->mListNode.mPrev;
        if (!next) {
            sound->reset();
            ((sead::ListNode*)((u8*)sound + mUsed.mOffset))->erase();
            mUsed.mCount--;
            mFree.mStartEnd.insertFront((sead::ListNode*)((u8*)sound + mFree.mOffset));
            next = (sead::ListNode*)(mFree.mCount + 1);
            mFree.mCount = (s32)next;
        }
    }
}

void SndObjPool::stopForFileSelect(s32 fadeFrames)
{
    if (mUsed.mCount != 0) {
        s32 offset = mUsed.mOffset;
        SndObj* sndObj = (SndObj*)((u8*)mUsed.mStartEnd.mNext + -offset);
        s32 next = field<s32>(sndObj, offset + 0x4);
        s32 listEnd = (s32)((u8*)this + -offset + 0x24);
        while ((u32)(s32)sndObj != (u32)listEnd) {
            if (sndObj->isActive()) {
                u32 soundId = sndObj->getSoundId();
                s32 playerId = sSoundMgr->getPlayerId(soundId);
                if (playerId == 0x4000002 || playerId == 0x4000003) goto L26;
                sndObj->stop(fadeFrames);
                if (fadeFrames != 0) goto L26;
            }
            free(sndObj);
        L26:;
            sndObj = (SndObj*)(next - offset);
            next = field<s32>(next, 0x4);
        }
    }
}

void PauseWindow::executeBtnIn()
{
    if (!mButtonAnim.isPlaying()) mStateMachine.change(cState_SelectCnt);
}

void PauseWindow::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void PauseWindow::startIn()
{
    bool v = sMenuMgr->isItemMenuOpen();
    if (!v && sMenuMgr->isCollectMenuClosed()) sSceneMgr->setPaused(true);
    sSoundMgr->mIsPaused = true;
    InOutWidget::startIn();
    for (s32 i = 0; i < 2; i++) {
        addWidget(mButtons[safeIndex(i, 2)]);
        PauseButton* button = mButtons[safeIndex(i, 2)];
        if ((u8)button->mState == 0 && (u8)button->mNextState == 0) mButtons[safeIndex(i, 2)]->mNextState = 1;
    }
    mPauseAnim.mLayout = mLayout;
    mPauseAnim.mIndex = 2;
    mPauseAnim.mMode = 0;
    mPauseAnim.play(1.0f);
    mCautionAnim.mLayout = mLayout;
    mCautionAnim.mIndex = 4;
    mCautionAnim.mMode = 0;
    mCautionAnim.showFirstFrame();
    mStateMachine.change(cState_BtnIn);
}

void PauseWindow::startOut()
{
    InOutWidget::startOut();
    s8 state = mStateMachine.mState;
    if (state == 0 || state == 1 || state == 2 || state == 7) {
        mPauseAnim.mLayout = mLayout;
        mPauseAnim.mIndex = 3;
        mPauseAnim.mMode = 0;
        mPauseAnim.play(1.0f);
        if ((u16)mButtonAnim.mIndex != 7 || !mButtonAnim.isPlaying()) {
            mButtonAnim.mLayout = mLayout;
            mButtonAnim.mIndex = 7;
            mButtonAnim.mMode = 0;
            mButtonAnim.play(1.0f);
        }
    }
    s8 state2 = mStateMachine.mState;
    if (state2 == 3 || state2 == 4 || state2 == 5 || state2 == 6) {
        mCautionAnim.mLayout = mLayout;
        mCautionAnim.mIndex = 5;
        mCautionAnim.mMode = 0;
        mCautionAnim.play(1.0f);
        if ((u16)mButtonAnim.mIndex != 9 || !mButtonAnim.isPlaying()) {
            mButtonAnim.mLayout = mLayout;
            mButtonAnim.mIndex = 9;
            mButtonAnim.mMode = 0;
            mButtonAnim.play(1.0f);
        }
    }
}

void PauseWindow::enterEnd()
{

}

void PauseWindow::executeBtnInEnd()
{
    if (!mButtonAnim.isPlaying() && !mPauseAnim.isPlaying() && !mCautionAnim.isPlaying()) mStateMachine.change(cState_SelectCancel);
}

void PauseWindow::executeSelectOK()
{
    PauseButton* buttons = mButtons[1];
    if (buttons->mIsDecided && !buttons->mDecideAnim.isPlaying()) {
        if (!sMenuMgr->isCollectMenuPreparing()) {
            sead::FaderTaskBase* faderTaskBase = sFaderMgr->startFader(cFaderKind_Loading);
            FaderBase* faderBase = sead::DynamicCast<FaderBase>(faderTaskBase);
            if (faderBase) ((LoadingFader*)faderBase)->setFrames(0x78, 2, 0x1E);
            if (sSceneMgr->requestFileSelect()) {
                if (!sMenuMgr->isItemMenuOpen() && sMenuMgr->isCollectMenuClosed()) sSceneMgr->setPaused(false);
                sSoundMgr->mIsPaused = false;
                sSoundMgr->stopForFileSelect();
                sLayoutMgr->hideCapture();
                mStateMachine.change(cState_End);
            }
            if (faderBase) ((LoadingFader*)faderBase)->resetFrames();
        }
    } else if (!mButtons[1]->mIsDecided) {
        u8 padIndex = mPadIndex;
        u32 pressedButtons = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pressedButtons & 1) == 0) {
            if ((s32)(pressedButtons & 2) != 0) {
                mStateMachine.change(cState_SelectCancel);
                PauseButton* buttons2 = mButtons[0];
                buttons2->mDecideAnim.play(1.0f);
                buttons2->mIsDecided = true;
                sSoundMgr->playSE(sead::SafeString("SE_S_CANCEL"), NULL);
                return;
            }
            if ((s32)(pressedButtons & 0x40000) != 0 || (s32)(pressedButtons & 0x400000) != 0 || (s32)(pressedButtons & 0x80000) != 0 || (s32)(pressedButtons & 0x800000) != 0) {
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
                mStateMachine.change(cState_SelectCancel);
            }
        } else {
            sSoundMgr->playSE(sead::SafeString("SE_S_PAUSE_EXIT"), NULL);
            PauseButton* buttons3 = mButtons[1];
            buttons3->mDecideAnim.play(1.0f);
            buttons3->mIsDecided = true;
        }
    }
}

void PauseWindow::executeBtnOutEnd()
{
    if (!mButtonAnim.isPlaying()) mStateMachine.change(cState_BtnInEnd);
}

void PauseWindow::enterBtnIn()
{
    MessageInfo message;
    mButtonAnim.mLayout = mLayout;
    mButtonAnim.mIndex = 6;
    mButtonAnim.mMode = 0;
    mButtonAnim.play(1.0f);
    PauseButton* buttons = mButtons[1];
    if (!buttons->mIsSelected) {
        buttons->mSelectAnim.mMode = 0;
        buttons->mSelectAnim.play(1.0f);
        buttons->mIsSelected = true;
    }
    buttons->mLoopAnim.play(1.0f);
    buttons->mIsDecided = false;
    PauseButton* buttons2 = mButtons[0];
    if (buttons2->mIsSelected) {
        buttons2->mSelectAnim.mMode = 2;
        buttons2->mSelectAnim.play(1.0f);
        buttons2->mIsSelected = false;
    }
    buttons2->mLoopAnim.stop();
    buttons2->mIsDecided = false;
    for (s32 i = 0; i < 2; i++) {
        sead::SafeString* label = &sPauseTFirstButtonNames[i];
        PauseButton* button = mButtons[safeIndex(i, 2)];
        if (button->mTextPane) {
            message.mText = NULL;
            message.mFile = NULL;
            message.mSize = 0;
            message.mIndex = -1;
            bool message2 = sMessageMgr->getMessage(&message, sPauseWindowFileName, *label);
            if (message2) {
                sead::WFixedSafeString<32> text;
                s32 textLength = (u16)message.copyText(&text);
                GameTextBox* textPane = button->mTextPane;
                const char16* textData = text.cstr();
                textPane->setString(textData, 0, textLength);
            }
        }
    }
}

void PauseWindow::update()
{
    if ((s32)(sPadMgr->mPads[3].mBase.mPadTrig & 0x800) != 0 && PauseWindow::canPause()) {
        if ((u8)mState == 0) {
            if ((u8)mNextState != 0) goto L2C;
            sMenuMgr->enterPause();
            sSoundMgr->playSE(sead::SafeString("SE_S_PAUSE_IN"), NULL);
        }
        if ((u8)mState == 3 && (u8)mNextState == 3) {
            sMenuMgr->leavePause();
            sSoundMgr->playSE(sead::SafeString("SE_S_PAUSE_OUT"), NULL);
        }
    }
L2C:;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        Widget* widget = (Widget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)widget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if (widget->isActive()) widget->update();
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    Widget::update();
}

void PauseWindow::onHidden()
{
    bool v = sMenuMgr->isItemMenuOpen();
    if (!v && sMenuMgr->isCollectMenuClosed()) sSceneMgr->setPaused(false);
    sSoundMgr->mIsPaused = false;
    InOutWidget::onHidden();
    s32 i = 0;
    s32 v7 = i;
    do {
        PauseButton* button = mButtons[safeIndex(i, 2)];
        if ((u8)button->mState != 0 || (u8)button->mNextState != 0) {
            PauseButton* shownButton = mButtons[safeIndex(i, 2)];
            shownButton->onHidden();
            shownButton->mNextState = v7;
            shownButton->mState = v7;
        }
        removeWidget(mButtons[safeIndex(i, 2)]);
        i++;
    } while (i < 2);
}

PauseWindow::PauseWindow()
    : LayoutWindow(3)
{
    mPauseAnim.mMode = 0;
    mPauseAnim.mIndex = -1;
    mPauseAnim.mFrame = 0.0f;
    mPauseAnim.mLayout = NULL;
    mCautionAnim.mMode = 0;
    mCautionAnim.mIndex = -1;
    mCautionAnim.mFrame = 0.0f;
    mCautionAnim.mLayout = NULL;
    mButtonAnim.mMode = 0;
    mButtonAnim.mIndex = -1;
    mButtonAnim.mFrame = 0.0f;
    mButtonAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mCautionPane = NULL;
    mMessageWriter = new MessageWriter(0x400, NULL, false);
    sAreTextCommandsDynamic = true;
    init(sPauseWindowFileName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0xA);
    layout->addTrack(0, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BG_00"))->cstr()));
    layout->addTrack(1, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BG_00"))->cstr()));
    layout->addTrack(2, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Pause_00"))->cstr()));
    layout->addTrack(3, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Pause_00"))->cstr()));
    layout->addTrack(4, "In", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_CautionWindow_00"))->cstr()));
    layout->addTrack(5, "Out", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_CautionWindow_00"))->cstr()));
    layout->addTrack(6, "InBtnTB", NULL);
    layout->addTrack(7, "OutBtnTB", NULL);
    layout->addTrack(8, "InBtnLR", NULL);
    layout->addTrack(9, "OutBtnLR", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mButtons[0] = new PauseButton(layout, "L_BtnLB_00");
    mButtons[1] = new PauseButton(layout, "L_BtnRT_00");
    mPriority = 0x11;
    mFlags |= 64;
    mStateMachine.initialize(this, 9);
    mStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &PauseWindow::enterBtnIn, &PauseWindow::executeBtnIn, NULL);
    mStateMachine.registerState(cState_SelectCnt, "cState_SelectCnt", &PauseWindow::enterSelectCnt, &PauseWindow::executeSelectCnt, NULL);
    mStateMachine.registerState(cState_SelectEnd, "cState_SelectEnd", &PauseWindow::enterSelectEnd, &PauseWindow::executeSelectEnd, NULL);
    mStateMachine.registerState(cState_BtnOutEnd, "cState_BtnOutEnd", &PauseWindow::enterBtnOutEnd, &PauseWindow::executeBtnOutEnd, NULL);
    mStateMachine.registerState(cState_BtnInEnd, "cState_BtnInEnd", &PauseWindow::enterBtnInEnd, &PauseWindow::executeBtnInEnd, NULL);
    mStateMachine.registerState(cState_SelectCancel, "cState_SelectCancel", &PauseWindow::enterSelectCancel, &PauseWindow::executeSelectCancel, NULL);
    mStateMachine.registerState(cState_SelectOK, "cState_SelectOK", &PauseWindow::enterSelectOK, &PauseWindow::executeSelectOK, NULL);
    mStateMachine.registerState(cState_BtnOutCancel, "cState_BtnOutCancel", &PauseWindow::enterBtnOutCancel, &PauseWindow::executeBtnOutCancel, NULL);
    mStateMachine.registerState(cState_End, "cState_End", &PauseWindow::enterEnd, &PauseWindow::executeEnd, NULL);
    nw::lyt::Pane* cautionPane = mLayout->findPane(sPauseWindowCautionPaneName);
    if (cautionPane) {
        s32 typeInfo = cautionPane->getRuntimeTypeInfo();
        do {
            if ((u32)typeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L214;
            typeInfo = field<s32>(typeInfo, 0x0);
        } while (typeInfo != 0);
    }
    cautionPane = NULL;
L214:;
    mCautionPane = cautionPane;
    if (cautionPane) {
        MessageWriter* messageWriter7 = mMessageWriter;
        messageWriter7->mTagProcessor = (GameTagProcessor*)((u8*)cautionPane + 0x114);
        field<s32>(cautionPane, 0x128) = (s32)messageWriter7;
    }
    sAreTextCommandsDynamic = false;
}

void SoundMgr::stopForFileSelect()
{
    mBgmMgr->stopAll(0);
    mBgmMgr->freeWaiting();
    mSndObjPool->stopForFileSelect(0);
    mIsPaused = false;
    mBgmMgr->reset(0x1E);
    mSEPlayer->mIsEnabled = false;
    mSEPlayer->unk85 = 0;
    mSourceMgr->disableAll();
    mSEPlayer->mIsTalkEnabled = false;
    mBgmMgr->mCanStart = false;
}

void MenuMgr::enterPause()
{
    PauseWindow* pauseWindow = mPauseWindow;
    if ((u8)pauseWindow->mState != 0 || (u8)pauseWindow->mNextState != 0) {
        pauseWindow->requestClose();
        mPauseWindow->skipOut();
    }
    mPauseWindow->mNextState = 1;
    if ((mFlags & 0x38) == 0) {
        BottomScreen* bottomScreen = mBottomScreen;
        if ((u8)bottomScreen->mState != 0 || (u8)bottomScreen->mNextState != 0) {
            bottomScreen->requestClose();
            mBottomScreen->skipOut();
        }
        mBottomScreen->mNextState = 1;
    }
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase) mainSystemBase->mFlags &= ~64;
    MainGameScene* mainGameScene = mMainGameScene;
    if (mainGameScene) mainGameScene->mFlags &= ~64;
    GuideWindow* guideWindow = mGuideWindow;
    if (guideWindow) guideWindow->mFlags &= ~64;
    SelectFrame* selectFrame = mSelectFrame;
    if (selectFrame) selectFrame->mFlags &= ~64;
}

// No pause in most events, while the screen fades or the game saves, and in two stages of Hyrule's field.
bool PauseWindow::canPause()
{
    bool isAllowed;
    EventMgr* sEventMgr2 = sEventMgr;
    if (sEventMgr2) {
        Event* current = sEventMgr2->mCurrent;
        if (current) {
            if (!sead::IsDerivedFrom<GetDemoEvent>(current)) {
                if (!sead::IsDerivedFrom<TalkEvent>(current)) {
                    isAllowed = current->checkDerivedRuntimeTypeInfo(BellEvent::getRuntimeTypeInfoStatic());
                    if (!isAllowed) return isAllowed;
                }
            }
        }
    }
    if (!sFaderMgr->isFading() && !sMenuMgr->isWipeShown() && (u32)sSaveMgr->mState <= 1 && !sMenuMgr->isSaveIconShown() && !DemoMgr::isDemoStage()) {
        StageMgr* sStageMgr2 = sStageMgr;
        if (sStageMgr2 && sStageMgr2->mLocation.mCourse == cCourse_FieldLight) {
            s32 stage = sStageMgr2->mLocation.mStage;
            if (stage == 0x28 || stage == 0x2B) return false;
        }
        isAllowed = true;
        return isAllowed;
    }
    return false;
}

bool MenuMgr::isSaveIconShown()
{
    MessageWindow* window = mMessageSlot.mWindow;
    if (!window) return (s32)window;
    return window->isSaveIconShown();
}

bool MenuMgr::isCollectMenuPreparing()
{
    s32 isPreparing;
    if ((u16)mBottomSlot.mIndex == 3) {
        LayoutWindow* window = mBottomSlot.mWindow;
        if (window && ((u8)window->mState != 0 || (u8)window->mNextState != 0) && field<s32>(field<s32>(window, 0x78), 0x14C) != 2) {
            isPreparing = 1;
            return isPreparing;
        }
    }
    isPreparing = 0;
    return isPreparing;
}

bool MenuMgr::isWipeShown()
{
    Wipe* wipe = mWipe;
    return ((u8)wipe->mState != 0 || (u8)wipe->mNextState != 0 ? 0 : 1) ^ 1;
}
