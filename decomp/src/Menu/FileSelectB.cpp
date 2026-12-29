#include "Menu/FileSelectBParts.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Input/ControllerBase.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/GxCommands.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBBackButton.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/FileSelectBStartButton.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/FileSelectBtnSelected.hpp"
#include "Menu/FileStateOne.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveMgrFile.hpp"
#include "Scene/TaskFileSelect.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays16.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "System/StaticInitializersObjIceBlock.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

extern f32 data_006A5B4C;
extern s32 data_006A5B50;
extern f32 data_006A5B54;
extern s32 data_006A5B58;
extern f32 data_006A5B5C;
extern f32 data_006A5B60;
extern f32 data_006A5B64;
extern f32 data_006A5B68;
extern f32 data_006A5B6C;
extern f32 data_006A5B70;
extern f32 data_006A5B74;
extern f32 data_006A5B78;
extern f32 data_006A5B7C;
extern f32 data_006A5B80;
extern f32 data_006A5B84;
extern f32 data_006A5B88;
extern f32 data_006A5B8C;
extern f32 data_006A5B90;
extern f32 data_006A5B94;
extern f32 data_006A5B98;
extern f32 data_006A5B9C;
extern f32 data_006A5BA0;
extern f32 data_006A5BA4;
extern f32 data_006A5BA8;
extern f32 data_006A5BAC;
extern f32 data_006A5BB0;
extern f32 data_006A5BB4;
extern f32 data_006A5BB8;
extern f32 data_006A5BBC;
extern f32 data_006A5BC0;
extern f32 data_006A5BC4;
extern f32 data_006A5BC8;
extern f32 data_006A5BCC;
extern f32 data_006A5BD0;
extern f32 data_006A5BD4;
extern f32 data_006A5BD8;
extern f32 data_006A5BDC;
extern f32 data_006A5BE0;
extern f32 data_006A5BE4;
extern f32 data_006A5BE8;
extern f32 data_006A5BEC;
extern f32 data_006A5BF0;
extern f32 data_006A5BF4;
extern f32 data_006A5BF8;
extern f32 data_006A5BFC;
extern f32 data_006A5C00;
extern f32 data_006A5C04;
extern f32 data_006A5C08;
extern f32 data_006A5C0C;
extern f32 data_006A5C10;
extern f32 data_006A5C14;
extern f32 data_006A5C18;
extern f32 data_006A5C1C;
extern f32 data_006A5C20;
extern f32 data_006A5C24;
extern f32 data_006A5C28;
extern f32 data_006A5C2C;
extern f32 data_006A5C30;
extern f32 data_006A5C34;
extern f32 data_006A5C38;
extern f32 data_006A5C3C;
extern f32 data_006A5C40;
extern f32 data_006A5C44;
extern f32 data_006A5C48;
extern f32 data_006A5C4C;
extern f32 data_006A5C50;
extern f32 data_006A5C54;
extern f32 data_006A5C58;
extern f32 data_006A5C5C;
extern f32 data_006A5C60;
extern f32 data_006A5C64;
extern f32 data_006A5C68;
extern f32 data_006A5C6C;
extern f32 data_006A5C70;
extern f32 data_006A5C74;
extern f32 data_006A5C78;
extern f32 data_006A5C7C;
extern f32 data_006A5C80;
extern f32 data_006A5C84;
extern f32 data_006A5C88;
extern f32 data_006A5C8C;
extern f32 data_006A5C90;
extern f32 data_006A5C94;
extern f32 data_006A5C98;
extern f32 data_006A5C9C;
extern f32 data_006A5CA0;
extern f32 data_006A5CA4;
extern f32 data_006A5CA8;
extern f32 data_006A5CAC;
extern f32 data_006A5CB0;
extern f32 data_006A5CB4;
extern f32 data_006A5CB8;
extern f32 data_006A5CBC;
extern f32 data_006A5CC0;
extern f32 data_006A5CC4;
extern f32 data_006A5CC8;
extern f32 data_006A5CCC;
extern f32 data_006A5CD0;
extern f32 data_006A5CD4;
extern f32 data_006A5CD8;
extern f32 data_006A5CDC;
extern f32 data_006A5CE0;
extern f32 data_006A5CE4;
extern f32 data_006A5CE8;
extern f32 data_006A5CEC;
extern f32 data_006A5CF0;
extern f32 data_006A5CF4;
extern f32 data_006A5CF8;
extern f32 data_006A5CFC;
extern f32 data_006A5D00;
extern f32 data_006A5D04;
extern f32 data_006A5D08;
extern f32 data_006A5D0C;
extern f32 data_006A5D10;
extern f32 data_006A5D14;
extern f32 data_006A5D18;
extern f32 data_006A5D1C;
extern f32 data_006A5D20;
extern f32 data_006A5D24;
extern f32 data_006A5D28;
extern s32 data_006A5D2C;
extern f32 data_006A5D30;
extern f32 data_006A5D34;
extern f32 data_006A5D38;
extern f32 data_006A5D3C;
extern f32 data_006A5D40;
extern f32 data_006A5D44;
extern s32 data_006A5D48;
extern f32 data_006A5D4C;
extern s32 data_006A5D50;
extern s32 data_006A5D54;
extern s32 data_006A5D58;
extern f32 data_006A5D5C;
extern s32 data_006A5D60;
extern s32 data_006A5D64;
extern f32 data_006A5D68;

void FileSelectB::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    mHeadLineStateMachine.execute();
}

void FileSelectB::startWait()
{
    MessageInfo message;
    LayoutWidget::startWait();
    mStateMachine.change(0);
    mHeadLineLabel.mStringTop = sHeadLineWaitLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mHeadLineStateMachine.change(2);
    for (s32 i = 0; i < 3; i++) {
        FileSelectBtn* files = mFiles[safeIndex(i, 3)];
        if ((u8)files->mState == 0 && (u8)files->mNextState == 0) mFiles[safeIndex(i, 3)]->mNextState = 1;
    }
    selectFile(sSaveMgr->mSaveData.mLastFile);
    for (s32 j = 0; j < 6; j++) {
        addWidget(mButtons[safeIndex(j, 6)]);
    }
    addWidget(mStartButton);
    addWidget(mBackButton);
    for (s32 k = 0; k < 3; k++) {
        addWidget(mFiles[safeIndex(k, 3)]);
    }
    addFocusWindow(sWindowFocusMgr, this);
    setWindowFocusEnabled(sWindowFocusMgr, true);
    message.mText = NULL;
    message.mFile = NULL;
    message.mSize = 0;
    message.mIndex = -1;
    if (mFileFullText && sMessageMgr->getMessage(&message, sFileSelectBName, sFileFullPaneName)) {
        mFileFullWriter->start(&message);
        MessageWriter* fileFullWriter = mFileFullWriter;
        GameTextBox* fileFullText = mFileFullText;
        fileFullWriter->mDrawnLineNum = 0;
        fileFullWriter->mDrawnPauseNum = 0;
        MessageWriter* fileFullWriter2 = mFileFullWriter;
        fileFullText->setString(fileFullWriter2->mText, 0, fileFullWriter2->mTextSize >> 1);
    }
    if (mDeleteText && sMessageMgr->getMessage(&message, sFileSelectBName, sDeletePaneName)) {
        mDeleteWriter->start(&message);
        MessageWriter* deleteWriter = mDeleteWriter;
        GameTextBox* deleteText = mDeleteText;
        deleteWriter->mDrawnLineNum = 0;
        deleteWriter->mDrawnPauseNum = 0;
        MessageWriter* deleteWriter2 = mDeleteWriter;
        deleteText->setString(deleteWriter2->mText, 0, deleteWriter2->mTextSize >> 1);
    }
    mSelectedFile = -1;
}

void FileSelectB::executeCopying()
{
    if ((u32)sSaveMgr->mState > 1) return;
    if ((s32)mStateMachine.mTimer <= 0x1E) return;
    mStateMachine.change(0x1B);
}

void FileSelectB::executeEndCopy()
{
    bool v = mHeadLineAnim.isPlaying();
    if (!v && !mDecideAnim.isPlaying() && !mTwoButtonsAnim.isPlaying() && !mThreeButtonsAnim.isPlaying()) {
        s32 copyFile = mCopyFile;
        FileSelectBtn** p = &mFiles[safeIndex(copyFile, 3)];
        if ((u8)(*p)->mStateMachine.mState == 0) mStateMachine.change(0);
    }
}

void FileSelectB::enterEnd()
{
    sSoundMgr->playSE(sead::SafeString("SE_S_GAME_START"), NULL);
    sSoundMgr->stopBgm(0xF);
    removeFocusWindow(sWindowFocusMgr, this);
}

void FileSelectB::executeCopyFull()
{
    updateTouch();
    u8 padIndex = mPadIndex;
    sead::ControllerBase* pad = &sPadMgr->mPads[padIndex].mBase;
    if (mIsKeyControl && (s32)(pad->mPadTrig & 1) != 0) {
        decideButton();
        return;
    }
    if (mButtons[0]->mIsDecided) {
        closeButtons();
        mStateMachine.change(0x13);
        sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE"), NULL);
    }
}

void FileSelectB::executeCopyWait()
{
    updateTouch();
    bool isKeyControl = mIsKeyControl;
    if (isKeyControl) {
        u8 padIndex = mPadIndex;
        u32 pressed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pressed & 1) != 0) {
            decideButton();
            return;
        }
        if ((s32)(pressed & 2) != 0) {
            selectButton(7, false);
            decideButton();
            return;
        }
    }
    if (!mButtons[0]->mIsDecided) {
        if (mBackButton->mIsDecided) {
            closeButtons();
            mStateMachine.change(0x1D);
            mBackButton->playSE(sead::SafeString("SE_S_BACK"), NULL);
            return;
        }
        if (isKeyControl) {
            u8 padIndex2 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex2].mBase.mPadTrig & 0xCC0000) != 0) {
                if (mSelection == 7) {
                    selectButton(0, true);
                    return;
                }
                selectButton(7, true);
            }
        }
    } else {
        closeButtons();
        mStateMachine.change(0x19);
        sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE"), NULL);
    }
}

void FileSelectB::executeDeleting()
{
    if ((u32)sSaveMgr->mState > 1) return;
    mStateMachine.change(0xE);
}

void FileSelectB::exitWait(s32 next)
{
    s32 i = 0;
    do {
        FileSelectBtn* file = mFiles[safeIndex(i, 3)];
        file->mTouchArea->reset();
        TouchArea* touchArea = file->mTouchArea;
        i++;
        touchArea->mFlags &= ~64;
    } while (i < 3);
    for (s32 j = 0; j < 3; j++) {
        if (mSelectedFile != j) {
            FileSelectBtn* otherFile = mFiles[safeIndex(j, 3)];
            s8 state = otherFile->mState;
            if (state == 1 || (state == 3 && (u8)otherFile->mNextState == 3)) mFiles[safeIndex(j, 3)]->requestOut();
        }
    }
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterWait()
{
    s32 i = 0;
    do {
        FileSelectBtn* file = mFiles[safeIndex(i, 3)];
        file->mTouchArea->reset();
        TouchArea* touchArea = file->mTouchArea;
        i++;
        touchArea->mFlags |= 64;
    } while (i < 3);
    if (mSelectedFile != -1) {
        for (s32 j = 0; j < 3; j++) {
            FileSelectBtn* hiddenFile = mFiles[safeIndex(j, 3)];
            if ((u8)hiddenFile->mState == 0 && (u8)hiddenFile->mNextState == 0) mFiles[safeIndex(j, 3)]->mNextState = 1;
        }
        selectFile(mSelectedFile);
    }
    mSelectedFile = -1;
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
    mIsHardMode = false;
}

void FileSelectB::unselectButtons()
{
    FileSelectBBackButton* backButton = mBackButton;
    bool v = backButton->mWaitAnim.isPlaying();
    if (v) {
        backButton->mWaitInOutAnim.mLayout = backButton->mLayout;
        backButton->mWaitInOutAnim.mIndex = 7;
        backButton->mWaitInOutAnim.mMode = 0;
        backButton->mWaitInOutAnim.play(1.0f);
        backButton->mWaitAnim.stop();
    }
    FileSelectBStartButton* startButton = mStartButton;
    bool v6 = startButton->mWaitAnim.isPlaying();
    if (v6) {
        startButton->mWaitInOutAnim.mLayout = startButton->mLayout;
        startButton->mWaitInOutAnim.mIndex = 7;
        startButton->mWaitInOutAnim.mMode = 0;
        startButton->mWaitInOutAnim.play(1.0f);
        startButton->mWaitAnim.stop();
    }
    for (s32 i = 0; i < 6; i++) {
        FileSelectBButton* button = mButtons[safeIndex(i, 6)];
        bool v11 = button->mWaitAnim.isPlaying();
        if (v11) {
            button->mWaitInOutAnim.mLayout = button->mLayout;
            button->mWaitInOutAnim.mIndex = 7;
            button->mWaitInOutAnim.mMode = 0;
            button->mWaitInOutAnim.play(1.0f);
            button->mWaitAnim.stop();
        }
    }
}

void FileSelectB::decideButton()
{
    FileSelectBButton* button;
    FileSelectBStartButton* startButton;
    FileSelectBBackButton* backButton;
    if ((u8)mStateMachine.mState != 0) {
        mIsKeyControl = false;
        setWindowFocusEnabled(sWindowFocusMgr, false);
        s32 selection = mSelection;
        switch (selection) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            button = mButtons[safeIndex(selection, 6)];
            button->mSelectAnim.play(1.0f);
            button->mIsKeyDecided = true;
            return;
        case 6:
            startButton = mStartButton;
            startButton->mSelectAnim.play(1.0f);
            startButton->mIsKeyDecided = true;
            return;
        case 7:
            backButton = mBackButton;
            backButton->mSelectAnim.play(1.0f);
            backButton->mIsKeyDecided = true;
            return;
        default:
            break;
        }
    }
}

void FileSelectB::selectFile(s32 file)
{
    unselectButtons();
    FileSelectBtn* button = mFiles[safeIndex(file, 3)];
    nw::lyt::Pane* pane = button->mLayout->findPane(sFileSelectFramePaneName);
    sFileSelectLayoutMgr->moveCursor(pane);
    if ((u8)button->mStateMachine.mState == 0) sFileSelectLayoutMgr->showFile(button->mFile);
    mSelection = file;
    sFileSelectLayoutMgr->openCursor();
}

void FileSelectB::executeButtonDecideToSelected()
{
    s32 selectedFile = mSelectedFile;
    FileSelectBtn* file = mFiles[safeIndex(selectedFile, 3)];
    if ((u8)file->mStateMachine.mState == 1 && !file->mAnim.isPlaying()) mStateMachine.change(2);
}

void FileSelectB::enterDeleteFinishToWait()
{
    mHeadLineLabel.mStringTop = sHeadLineWaitLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 16;
    mDecideAnim.mMode = 0;
    mDecideAnim.play(1.0f);
    mTwoButtonsAnim.mLayout = mLayout;
    mTwoButtonsAnim.mIndex = 0x11;
    mTwoButtonsAnim.mMode = 0;
    mTwoButtonsAnim.play(1.0f);
    mThreeButtonsAnim.mLayout = mLayout;
    mThreeButtonsAnim.mIndex = 0x12;
    mThreeButtonsAnim.mMode = 0;
    mThreeButtonsAnim.play(1.0f);
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_DeleteToWait);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
    setWindowFocusEnabled(sWindowFocusMgr, false);
}

void FileSelectB::executeButtonDecideToStartCopy()
{
    s32 copyFile = mCopyFile;
    FileSelectBtn* file = mFiles[safeIndex(copyFile, 3)];
    if ((u8)file->mStateMachine.mState == 0xB && !file->mAnim.isPlaying()) mStateMachine.change(0x17);
}

void FileSelectB::enterDeleteCommandDecide()
{
    mDeleteAnim.mLayout = mLayout;
    mDeleteAnim.mIndex = 0x1B;
    mDeleteAnim.mMode = 0;
    mDeleteAnim.play(1.0f);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterButtonDecideToSelected()
{
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_KeyOn);
}

void FileSelectB::enterButtonDecideToStartCopy()
{
    s32 copyFile = mCopyFile;
    mFiles[safeIndex(copyFile, 3)]->mStateMachine.change(FileSelectBtn::cState_KeyOnCopy);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::executeEnd()
{

}

void FileSelectB::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    s32 v;
    nw::lyt::Pane* headLineWindow;
    F2 q1;
    AnimLayout* layout = mLayout;
    if (layout) {
        GameLayout* layout2 = layout->mLayout;
        if (layout2) {
            s32 runtimeTypeInfo = layout2->getRuntimeTypeInfo();
            while ((u32)runtimeTypeInfo != (u32)(s32)&sLayoutTypeInfo) {
                runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
                if (runtimeTypeInfo == 0) return;
            }
            if (layout2 && drawer) {
                nw::lyt::Pane* headLinePane = mLayout->findPane("W_HeadLine_00");
                if (!headLinePane) {
                    headLineWindow = NULL;
                    if (!headLineWindow) return;
                } else {
                    s32 runtimeTypeInfo7 = headLinePane->getRuntimeTypeInfo();
                    for (;;) {
                        s32 v2 = runtimeTypeInfo7;
                        if ((u32)v2 == (u32)(s32)&sWindowTypeInfo) break;
                        runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
                        s32 v3 = runtimeTypeInfo7;
                        if (v3 == 0) {
                            headLineWindow = NULL;
                            if (!headLineWindow) return;
                            goto L2C;
                        }
                    }
                    headLineWindow = headLinePane;
                    if (!headLineWindow) return;
                }
            L2C:;
                if (headLineWindow->mGlobalAlpha != 0) {
                    q1 = headLineWindow->getVtxPos();
                    f32 headLineX = q1.v[0];
                    f32 headLineY = q1.v[1];
                    if (headLineX < -160.0f || headLineX >= 0.0f || headLineY > 120.0f) return;
                }
                if (drawInfo->mDrawer == drawer) {
                    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
                    if (rootPane) {
                        s32 runtimeTypeInfo13 = rootPane->getRuntimeTypeInfo();
                        while ((u32)runtimeTypeInfo13 != (u32)(s32)&sPaneTypeInfo) {
                            runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
                            if (runtimeTypeInfo13 == 0) return;
                        }
                        if (rootPane) {
                            LayoutWidget::draw(drawer, drawInfo);
                            sead::ListNode* next = mWidgets.mStartEnd.mNext;
                            s32 widgetsOffset = mWidgetsOffset;
                            for (;;) {
                                s32 widget = (s32)((u8*)next + -widgetsOffset);
                                if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
                                if ((field<s32>(widget, 0x18) & 2) != 0) vcall<void>(widget, 0x10, (s32)drawer, (s32)drawInfo);
                                next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
                            }
                        }
                    }
                }
            }
        }
    }
}

void FileSelectB::onHidden()
{
    InOutWidget::onHidden();
    s32 i = 0;
    s32 v3 = i;
    do {
        FileSelectBtn* file = mFiles[safeIndex(i, 3)];
        if ((u8)file->mState != 0 || (u8)file->mNextState != 0) {
            FileSelectBtn* openFile = mFiles[safeIndex(i, 3)];
            openFile->onHidden();
            openFile->mNextState = v3;
            openFile->mState = v3;
        }
        i++;
    } while (i < 3);
    for (s32 j = 0; j < 6; j++) {
        FileSelectBButton* button = mButtons[safeIndex(j, 6)];
        if ((u8)button->mState != 0 || (u8)button->mNextState != 0) {
            FileSelectBButton* openButton = mButtons[safeIndex(j, 6)];
            openButton->onHidden();
            openButton->mNextState = v3;
            openButton->mState = v3;
        }
        removeWidget(mButtons[safeIndex(j, 6)]);
    }
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState != 0 || (u8)startButton->mNextState != 0) {
        startButton->onHidden();
        startButton->mNextState = v3;
        startButton->mState = v3;
    }
    removeWidget(mStartButton);
    FileSelectBBackButton* backButton = mBackButton;
    if ((u8)backButton->mState != 0 || (u8)backButton->mNextState != 0) {
        backButton->onHidden();
        backButton->mNextState = v3;
        backButton->mState = v3;
    }
    removeWidget(mBackButton);
    for (s32 k = 0; k < 3; k++) {
        FileSelectBtn* file2 = mFiles[safeIndex(k, 3)];
        if ((u8)file2->mState != 0 || (u8)file2->mNextState != 0) {
            FileSelectBtn* openFile2 = mFiles[safeIndex(k, 3)];
            openFile2->onHidden();
            openFile2->mNextState = v3;
            openFile2->mState = v3;
        }
        removeWidget(mFiles[safeIndex(k, 3)]);
    }
    setWindowFocusEnabled(sWindowFocusMgr, true);
    bool v22 = hasWindowFocus(sWindowFocusMgr, this);
    if (!v22) return;
    removeFocusWindow(sWindowFocusMgr, this);
}

void FileSelectB::executeWait()
{
    FileSelectBtn** p;
    EventPlayer* events;
    s32 state2;
    s8 state3;
    StateMachine<FileSelectB>::Enter* enter;
    FileSelectBtn** p2;
    s8 state;
    s32 i = 0;
    s32 v = i;
    for (;;) {
        p = &mFiles[safeIndex(i, 3)];
        if (((*p)->mTouchArea->mFlags & 8) != 0) {
            mSelection = i;
            mIsKeyControl = v;
        }
        p2 = &mFiles[safeIndex(i, 3)];
        if (((*p2)->mTouchArea->mFlags & 16) == 0) {
            FileSelectBtn** p3 = &mFiles[safeIndex(i, 3)];
            i++;
            if (((*p3)->mTouchArea->mFlags & 32) != 0) mIsKeyControl = true;
            if (i < 3) continue;
            break;
        }
        mSelectedFile = i;
        state = mStateMachine.mState;
        if (state != -1) {
            StateMachine<FileSelectB>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 v14 = field<s32>(exit, state * 8 + 0x4);
                if ((v14 & 1) == 0 || v14 == 0) goto L81;
            }
            (mStateMachine.mOwner->*exit[state])(2);
        }
    L81:;
        events = mStateMachine.mEvents;
        state2 = (u8)mStateMachine.mState;
        mStateMachine.mState = 2;
        mStateMachine.mTimer = v;
        mStateMachine.mPrevState = state2;
        if (events) {
            const char* p4 = ((u32)field<s32>(this, 0x184) > 2 ? (sead::SafeString*)(field<s32>(this, 0x188) + 0x48) : (sead::SafeString*)field<s32>(this, 0x188))->cstr();
            mStateMachine.mEvents->start(p4);
        }
        state3 = mStateMachine.mState;
        enter = mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 v19 = field<s32>(enter, state3 * 8 + 0x4);
            if ((v19 & 1) == 0 || v19 == 0) goto LAE;
        }
        (mStateMachine.mOwner->*enter[state3])();
    LAE:;
        sSoundMgr->playSE(sead::SafeString("SE_S_FILE_DECIDE"), NULL);
        return;
    }
    if (!mIsKeyControl) return;
    u8 padIndex = mPadIndex;
    if ((s32)(sPadMgr->mPads[padIndex].mBase.mPadTrig & 0x220000) != 0) {
        s32 nextFile = mSelection + 1;
        if (nextFile >= 3) nextFile = 0;
        selectFile(nextFile);
        sSoundMgr->playSE(sead::SafeString("SE_S_FILE_SELECT"), NULL);
    }
    u8 padIndex2 = mPadIndex;
    if ((s32)(sPadMgr->mPads[padIndex2].mBase.mPadTrig & 0x110000) != 0) {
        s32 prevFile = mSelection - 1;
        if (prevFile < 0) prevFile = 2;
        selectFile(prevFile);
        sSoundMgr->playSE(sead::SafeString("SE_S_FILE_SELECT"), NULL);
    }
    u8 padIndex3 = mPadIndex;
    if ((s32)(sPadMgr->mPads[padIndex3].mBase.mPadTrig & 1) == 0) return;
    mSelectedFile = mSelection;
    mStateMachine.change(1);
    goto LAE;
}

FileSelectB::FileSelectB()
    : LayoutWindow(1), mHeadLineWriter(new MessageWriter(0x400, NULL, false)), mHeadLineLabel("")
{
    s32 b68[8];
    FileSelectBButton* p7;
    FileSelectBtn* p14;
    mDecideAnim.mMode = 0;
    mDecideAnim.mIndex = -1;
    mDecideAnim.mFrame = 0.0f;
    mDecideAnim.mLayout = NULL;
    mTwoButtonsAnim.mMode = 0;
    mTwoButtonsAnim.mIndex = -1;
    mTwoButtonsAnim.mFrame = 0.0f;
    mTwoButtonsAnim.mLayout = NULL;
    mThreeButtonsAnim.mMode = 0;
    mThreeButtonsAnim.mIndex = -1;
    mThreeButtonsAnim.mFrame = 0.0f;
    mThreeButtonsAnim.mLayout = NULL;
    mDeleteAnim.mMode = 0;
    mDeleteAnim.mIndex = -1;
    mDeleteAnim.mFrame = 0.0f;
    mDeleteAnim.mLayout = NULL;
    mFileFullAnim.mMode = 0;
    mFileFullAnim.mIndex = -1;
    mFileFullAnim.mFrame = 0.0f;
    mFileFullAnim.mLayout = NULL;
    mCopyAnim.mMode = 0;
    mCopyAnim.mIndex = -1;
    mCopyAnim.mFrame = 0.0f;
    mCopyAnim.mLayout = NULL;
    mHeadLineAnim.mMode = 0;
    mHeadLineAnim.mIndex = -1;
    mHeadLineAnim.mFrame = 0.0f;
    mHeadLineAnim.mLayout = NULL;
    mHeadLineTextAnim.mMode = 0;
    mHeadLineTextAnim.mIndex = -1;
    mHeadLineTextAnim.mFrame = 0.0f;
    mHeadLineTextAnim.mLayout = NULL;
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mHeadLineStateMachine.mOwner = NULL;
    mHeadLineStateMachine.mEnter = NULL;
    mHeadLineStateMachine.mExecute = NULL;
    mHeadLineStateMachine.mExit = NULL;
    mStartButton = NULL;
    mBackButton = NULL;
    mHeadLineText = NULL;
    mFileFullWriter = new MessageWriter(0x400, NULL, false);
    mFileFullText = NULL;
    MessageWriter* p5 = new MessageWriter(0x400, NULL, false);
    mSelection = -1;
    mSelectedFile = -1;
    mDeleteWriter = p5;
    mDeleteText = NULL;
    mIsNaming = false;
    mPlayerName.mStringTop = L"";
    mIsKeyControl = false;
    mCommandFrames = 0;
    mCopyTargetNum = 0;
    mCopyFile = 0;
    mIsHardMode = false;
    init(sFileSelectBName, NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(32);
    layout->addTrack(0, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconZld_00"))->cstr()));
    layout->addTrack(1, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconMpl_00"))->cstr()));
    layout->addTrack(2, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconInp_00"))->cstr()));
    layout->addTrack(3, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconZor_00"))->cstr()));
    layout->addTrack(4, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconKjy_00"))->cstr()));
    layout->addTrack(5, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconSis_00"))->cstr()));
    layout->addTrack(6, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconRcy_00"))->cstr()));
    layout->addTrack(7, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_SageIconGrn_00"))->cstr()));
    layout->addTrack(8, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_EmblemIconWis_00"))->cstr()));
    layout->addTrack(9, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_EmblemIconPow_00"))->cstr()));
    layout->addTrack(0xA, "IconState", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_EmblemIconCou_00"))->cstr()));
    layout->addTrack(0xB, "HeadLine", NULL);
    layout->addTrack(0xC, "HeadLineText", NULL);
    layout->addTrack(0xD, "Decide", NULL);
    layout->addTrack(0xE, "Cancel", NULL);
    layout->addTrack(0xF, "Cancel", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_FileInfo_00"))->cstr()));
    layout->addTrack(16, "Cancel", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BtnOne_00"))->cstr()));
    layout->addTrack(0x11, "Cancel", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BtnTwo_00"))->cstr()));
    layout->addTrack(0x12, "Cancel", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_BtnThree_00"))->cstr()));
    layout->addTrack(0x13, "InDelete", NULL);
    layout->addTrack(0x14, "CheckOnCommand", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DeleteCommandX_00"))->cstr()));
    layout->addTrack(0x15, "CheckOnCommand", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DeleteCommandL_00"))->cstr()));
    layout->addTrack(0x16, "CheckOnCommand", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DeleteCommandR_00"))->cstr()));
    layout->addTrack(0x17, "CheckOffCommand", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DeleteCommandX_00"))->cstr()));
    layout->addTrack(0x18, "CheckOffCommand", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DeleteCommandL_00"))->cstr()));
    layout->addTrack(0x19, "CheckOffCommand", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DeleteCommandR_00"))->cstr()));
    layout->addTrack(0x1A, "CancelDelete", NULL);
    layout->addTrack(0x1B, "DecideCommand", NULL);
    layout->addTrack(0x1C, "InFileFull", NULL);
    layout->addTrack(0x1D, "OutFileFull", NULL);
    layout->addTrack(0x1E, "CopyFinish", NULL);
    layout->addTrack(0x1F, "CopyBtn2to1", NULL);
    mHeadLineAnim.mLayout = layout;
    mHeadLineAnim.mIndex = 0xB;
    mHeadLineAnim.mMode = 0;
    mHeadLineTextAnim.mLayout = layout;
    mHeadLineTextAnim.mIndex = 0xC;
    s32 i = 0;
    mHeadLineTextAnim.mMode = 0;
    do {
        p7 = new FileSelectBButton(layout, sFileSelectBPartsNames[i]);
        FileSelectBButton** p8 = &mButtons[safeIndex(i, 6)];
        i++;
        *p8 = p7;
    } while (i < 6);
    void* p9 = operator new(0xAC);
    void* p10 = p9;
    if (p10) {
        new (p10) FileSelectBStartButton(layout, "L_Start_00");
        p9 = p10;
    }
    mStartButton = (FileSelectBStartButton*)p9;
    void* p11 = operator new(0xAC);
    void* p12 = p11;
    if (p12) {
        new (p12) FileSelectBBackButton(layout, "L_Back_00");
        p11 = p12;
    }
    mBackButton = (FileSelectBBackButton*)p11;
    for (s32 j = 0; j < 3; j++) {
        p14 = new FileSelectBtn((u8)j);
        mFiles[safeIndex(j, 3)] = p14;
        GameLayout* layout2 = mFiles[safeIndex(j, 3)]->mLayout->mLayout;
        nw::lyt::Pane* pane = layout->findPane(sFileSelectBPaneNames[j]);
        pane->appendChild(layout2->mRootPane);
    }
    nw::lyt::Pane* pane2 = mLayout->findPane(sHeadLineTextPaneName);
    if (pane2) {
        s32 runtimeTypeInfo = pane2->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L37D;
            runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
        } while (runtimeTypeInfo != 0);
    }
    pane2 = NULL;
L37D:;
    mHeadLineText = (GameTextBox*)pane2;
    nw::lyt::Pane* pane3 = mLayout->findPane(sFileFullPaneName);
    if (pane3) {
        s32 runtimeTypeInfo7 = pane3->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo7 == (u32)(s32)&sGameTextBoxTypeInfo) goto L38E;
            runtimeTypeInfo7 = field<s32>(runtimeTypeInfo7, 0x0);
        } while (runtimeTypeInfo7 != 0);
    }
    pane3 = NULL;
L38E:;
    mFileFullText = (GameTextBox*)pane3;
    nw::lyt::Pane* pane4 = mLayout->findPane(sDeletePaneName);
    if (pane4) {
        s32 runtimeTypeInfo13 = pane4->getRuntimeTypeInfo();
        do {
            if ((u32)runtimeTypeInfo13 == (u32)(s32)&sGameTextBoxTypeInfo) goto L39F;
            runtimeTypeInfo13 = field<s32>(runtimeTypeInfo13, 0x0);
        } while (runtimeTypeInfo13 != 0);
    }
    pane4 = NULL;
L39F:;
    mDeleteText = (GameTextBox*)pane4;
    MessageWriter* headLineWriter = mHeadLineWriter;
    s32 k = 0;
    s32 v84 = k;
    GameTagProcessor* gameTagProcessor = &mHeadLineText->mGameTagProcessor;
    headLineWriter->mTagProcessor = gameTagProcessor;
    gameTagProcessor->mWriter = headLineWriter;
    MessageWriter* fileFullWriter = mFileFullWriter;
    GameTagProcessor* gameTagProcessor2 = &mFileFullText->mGameTagProcessor;
    fileFullWriter->mTagProcessor = gameTagProcessor2;
    gameTagProcessor2->mWriter = fileFullWriter;
    MessageWriter* deleteWriter = mDeleteWriter;
    GameTagProcessor* gameTagProcessor3 = &mDeleteText->mGameTagProcessor;
    deleteWriter->mTagProcessor = gameTagProcessor3;
    gameTagProcessor3->mWriter = deleteWriter;
    do {
        LayoutAnim* layoutAnim = &mIconAnims[safeIndex(v84, 0xB)];
        layoutAnim->mMode = 0;
        layoutAnim->mLayout = layout;
        layoutAnim->mIndex = k;
        mIconAnims[safeIndex(v84, 0xB)].showFirstFrame();
        v84++;
        k++;
    } while (v84 < 0xB);
    field<u8>(b68, 0x0) = 0x1E;
    mStateMachine.initialize(this, *(u8*)b68);
    ((StateMachineBase*)&mStateMachine)->setName(0, "cState_Wait");
    f32 x201 = data_006A5B4C;
    s32 v91 = data_006A5B50;
    s32 v92 = data_006A5B58;
    f32 x202 = data_006A5B54;
    f32 x203 = data_006A5B5C;
    f32 x204 = data_006A5B60;
    field<u8>(b68, 0x0) = 0;
    StateMachine<FileSelectB>::Enter* enter = mStateMachine.mEnter;
    field<f32>(enter, 0x0) = x201;
    field<s32>(enter, 0x4) = v91;
    StateMachine<FileSelectB>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x0) = x202;
    field<s32>(execute, 0x4) = v92;
    StateMachine<FileSelectB>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x0) = x203;
    field<f32>(exit, 0x4) = x204;
    ((StateMachineBase*)&mStateMachine)->setName(1, "cState_ButtonDecideToSelected");
    f32 x209 = data_006A5B64;
    f32 x210 = data_006A5B68;
    f32 x211 = data_006A5B6C;
    f32 x212 = data_006A5B70;
    f32 x213 = data_006A5B74;
    f32 x214 = data_006A5B78;
    field<u8>(b68, 0x0) = 1;
    StateMachine<FileSelectB>::Enter* enter2 = mStateMachine.mEnter;
    field<f32>(enter2, 0x8) = x209;
    field<f32>(enter2, 0xC) = x210;
    StateMachine<FileSelectB>::Execute* execute2 = mStateMachine.mExecute;
    field<f32>(execute2, 0x8) = x211;
    field<f32>(execute2, 0xC) = x212;
    StateMachine<FileSelectB>::Exit* exit2 = mStateMachine.mExit;
    field<f32>(exit2, 0x8) = x213;
    field<f32>(exit2, 0xC) = x214;
    ((StateMachineBase*)&mStateMachine)->setName(2, "cState_AnimToSelected");
    f32 x219 = data_006A5B74;
    f32 x220 = data_006A5B78;
    f32 x221 = data_006A5B7C;
    f32 x222 = data_006A5B80;
    f32 x223 = data_006A5B84;
    f32 x224 = data_006A5B88;
    field<u8>(b68, 0x0) = 2;
    StateMachine<FileSelectB>::Enter* enter3 = mStateMachine.mEnter;
    field<f32>(enter3, 0x10) = x221;
    field<f32>(enter3, 0x14) = x222;
    StateMachine<FileSelectB>::Execute* execute3 = mStateMachine.mExecute;
    field<f32>(execute3, 0x10) = x223;
    field<f32>(execute3, 0x14) = x224;
    StateMachine<FileSelectB>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x10) = x219;
    field<f32>(exit3, 0x14) = x220;
    ((StateMachineBase*)&mStateMachine)->setName(3, "cState_ModeSelect");
    f32 x229 = data_006A5B90;
    f32 x230 = data_006A5B94;
    f32 x231 = data_006A5B98;
    f32 x232 = data_006A5B74;
    f32 x233 = data_006A5B78;
    f32 x234 = data_006A5B8C;
    field<u8>(b68, 0x0) = 3;
    StateMachine<FileSelectB>::Enter* enter4 = mStateMachine.mEnter;
    field<f32>(enter4, 0x18) = x234;
    field<f32>(enter4, 0x1C) = x229;
    StateMachine<FileSelectB>::Execute* execute4 = mStateMachine.mExecute;
    field<f32>(execute4, 0x18) = x230;
    field<f32>(execute4, 0x1C) = x231;
    StateMachine<FileSelectB>::Exit* exit4 = mStateMachine.mExit;
    field<f32>(exit4, 0x18) = x232;
    field<f32>(exit4, 0x1C) = x233;
    ((StateMachineBase*)&mStateMachine)->setName(4, "cState_ModeSelected");
    f32 x239 = data_006A5B9C;
    f32 x240 = data_006A5BA0;
    f32 x241 = data_006A5BA4;
    f32 x242 = data_006A5BA8;
    f32 x243 = data_006A5B74;
    f32 x244 = data_006A5B78;
    field<u8>(b68, 0x0) = 4;
    StateMachine<FileSelectB>::Enter* enter5 = mStateMachine.mEnter;
    field<f32>(enter5, 0x20) = x239;
    field<f32>(enter5, 0x24) = x240;
    StateMachine<FileSelectB>::Execute* execute5 = mStateMachine.mExecute;
    field<f32>(execute5, 0x20) = x241;
    field<f32>(execute5, 0x24) = x242;
    StateMachine<FileSelectB>::Exit* exit5 = mStateMachine.mExit;
    field<f32>(exit5, 0x20) = x243;
    field<f32>(exit5, 0x24) = x244;
    ((StateMachineBase*)&mStateMachine)->setName(5, "cState_NewSelected");
    f32 x249 = data_006A5BB4;
    f32 x250 = data_006A5BB8;
    f32 x251 = data_006A5B74;
    f32 x252 = data_006A5B78;
    f32 x253 = data_006A5BAC;
    f32 x254 = data_006A5BB0;
    field<u8>(b68, 0x0) = 5;
    StateMachine<FileSelectB>::Enter* enter6 = mStateMachine.mEnter;
    field<f32>(enter6, 0x28) = x253;
    field<f32>(enter6, 0x2C) = x254;
    StateMachine<FileSelectB>::Execute* execute6 = mStateMachine.mExecute;
    field<f32>(execute6, 0x28) = x249;
    field<f32>(execute6, 0x2C) = x250;
    StateMachine<FileSelectB>::Exit* exit6 = mStateMachine.mExit;
    field<f32>(exit6, 0x28) = x251;
    field<f32>(exit6, 0x2C) = x252;
    ((StateMachineBase*)&mStateMachine)->setName(6, "cState_CntSelected");
    f32 x259 = data_006A5BC4;
    f32 x260 = data_006A5BC8;
    f32 x261 = data_006A5B74;
    f32 x262 = data_006A5B78;
    f32 x263 = data_006A5BBC;
    f32 x264 = data_006A5BC0;
    field<u8>(b68, 0x0) = 6;
    StateMachine<FileSelectB>::Enter* enter7 = mStateMachine.mEnter;
    field<f32>(enter7, 0x30) = x263;
    field<f32>(enter7, 0x34) = x264;
    StateMachine<FileSelectB>::Execute* execute7 = mStateMachine.mExecute;
    field<f32>(execute7, 0x30) = x259;
    field<f32>(execute7, 0x34) = x260;
    StateMachine<FileSelectB>::Exit* exit7 = mStateMachine.mExit;
    field<f32>(exit7, 0x30) = x261;
    field<f32>(exit7, 0x34) = x262;
    ((StateMachineBase*)&mStateMachine)->setName(7, "cState_AnimToWait");
    f32 x269 = data_006A5BD4;
    f32 x270 = data_006A5BD8;
    f32 x271 = data_006A5BCC;
    f32 x272 = data_006A5BD0;
    f32 x273 = data_006A5B74;
    f32 x274 = data_006A5B78;
    field<u8>(b68, 0x0) = 7;
    StateMachine<FileSelectB>::Enter* enter8 = mStateMachine.mEnter;
    field<f32>(enter8, 0x38) = x271;
    field<f32>(enter8, 0x3C) = x272;
    StateMachine<FileSelectB>::Execute* execute8 = mStateMachine.mExecute;
    field<f32>(execute8, 0x38) = x269;
    field<f32>(execute8, 0x3C) = x270;
    StateMachine<FileSelectB>::Exit* exit8 = mStateMachine.mExit;
    field<f32>(exit8, 0x38) = x273;
    field<f32>(exit8, 0x3C) = x274;
    ((StateMachineBase*)&mStateMachine)->setName(8, "cState_End");
    f32 x279 = data_006A5BE4;
    f32 x280 = data_006A5BE8;
    f32 x281 = data_006A5B74;
    f32 x282 = data_006A5B78;
    f32 x283 = data_006A5BDC;
    f32 x284 = data_006A5BE0;
    field<u8>(b68, 0x0) = 8;
    StateMachine<FileSelectB>::Enter* enter9 = mStateMachine.mEnter;
    field<f32>(enter9, 0x40) = x283;
    field<f32>(enter9, 0x44) = x284;
    StateMachine<FileSelectB>::Execute* execute9 = mStateMachine.mExecute;
    field<f32>(execute9, 0x40) = x279;
    field<f32>(execute9, 0x44) = x280;
    StateMachine<FileSelectB>::Exit* exit9 = mStateMachine.mExit;
    field<f32>(exit9, 0x40) = x281;
    field<f32>(exit9, 0x44) = x282;
    ((StateMachineBase*)&mStateMachine)->setName(9, "cState_AnimToDelete");
    f32 x289 = data_006A5BF4;
    f32 x290 = data_006A5BF8;
    f32 x291 = data_006A5B74;
    f32 x292 = data_006A5B78;
    f32 x293 = data_006A5BEC;
    f32 x294 = data_006A5BF0;
    field<u8>(b68, 0x0) = 9;
    StateMachine<FileSelectB>::Enter* enter10 = mStateMachine.mEnter;
    field<f32>(enter10, 0x48) = x293;
    field<f32>(enter10, 0x4C) = x294;
    StateMachine<FileSelectB>::Execute* execute10 = mStateMachine.mExecute;
    field<f32>(execute10, 0x48) = x289;
    field<f32>(execute10, 0x4C) = x290;
    StateMachine<FileSelectB>::Exit* exit10 = mStateMachine.mExit;
    field<f32>(exit10, 0x48) = x291;
    field<f32>(exit10, 0x4C) = x292;
    ((StateMachineBase*)&mStateMachine)->setName(0xA, "cState_DeleteWait");
    f32 x299 = data_006A5C04;
    f32 x300 = data_006A5C08;
    f32 x301 = data_006A5B74;
    f32 x302 = data_006A5B78;
    f32 x303 = data_006A5BFC;
    f32 x304 = data_006A5C00;
    field<u8>(b68, 0x0) = 0xA;
    StateMachine<FileSelectB>::Enter* enter11 = mStateMachine.mEnter;
    field<f32>(enter11, 0x50) = x303;
    field<f32>(enter11, 0x54) = x304;
    StateMachine<FileSelectB>::Execute* execute11 = mStateMachine.mExecute;
    field<f32>(execute11, 0x50) = x299;
    field<f32>(execute11, 0x54) = x300;
    StateMachine<FileSelectB>::Exit* exit11 = mStateMachine.mExit;
    field<f32>(exit11, 0x50) = x301;
    field<f32>(exit11, 0x54) = x302;
    ((StateMachineBase*)&mStateMachine)->setName(0xB, "cState_DeleteCommandDecide");
    f32 x309 = data_006A5C14;
    f32 x310 = data_006A5C18;
    f32 x311 = data_006A5B74;
    f32 x312 = data_006A5B78;
    f32 x313 = data_006A5C0C;
    f32 x314 = data_006A5C10;
    field<u8>(b68, 0x0) = 0xB;
    StateMachine<FileSelectB>::Enter* enter12 = mStateMachine.mEnter;
    field<f32>(enter12, 0x58) = x313;
    field<f32>(enter12, 0x5C) = x314;
    StateMachine<FileSelectB>::Execute* execute12 = mStateMachine.mExecute;
    field<f32>(execute12, 0x58) = x309;
    field<f32>(execute12, 0x5C) = x310;
    StateMachine<FileSelectB>::Exit* exit12 = mStateMachine.mExit;
    field<f32>(exit12, 0x58) = x311;
    field<f32>(exit12, 0x5C) = x312;
    ((StateMachineBase*)&mStateMachine)->setName(0xC, "cState_DeleteDecide");
    f32 x319 = data_006A5B74;
    f32 x320 = data_006A5B78;
    f32 x321 = data_006A5C24;
    f32 x322 = data_006A5C28;
    f32 x323 = data_006A5C1C;
    f32 x324 = data_006A5C20;
    field<u8>(b68, 0x0) = 0xC;
    StateMachine<FileSelectB>::Enter* enter13 = mStateMachine.mEnter;
    field<f32>(enter13, 0x60) = x323;
    field<f32>(enter13, 0x64) = x324;
    StateMachine<FileSelectB>::Execute* execute13 = mStateMachine.mExecute;
    field<f32>(execute13, 0x60) = x321;
    field<f32>(execute13, 0x64) = x322;
    StateMachine<FileSelectB>::Exit* exit13 = mStateMachine.mExit;
    field<f32>(exit13, 0x60) = x319;
    field<f32>(exit13, 0x64) = x320;
    ((StateMachineBase*)&mStateMachine)->setName(0xD, "cState_Deleting");
    f32 x329 = data_006A5C34;
    f32 x330 = data_006A5C38;
    f32 x331 = data_006A5C2C;
    f32 x332 = data_006A5C30;
    f32 x333 = data_006A5B74;
    f32 x334 = data_006A5B78;
    field<u8>(b68, 0x0) = 0xD;
    StateMachine<FileSelectB>::Enter* enter14 = mStateMachine.mEnter;
    field<f32>(enter14, 0x68) = x331;
    field<f32>(enter14, 0x6C) = x332;
    StateMachine<FileSelectB>::Execute* execute14 = mStateMachine.mExecute;
    field<f32>(execute14, 0x68) = x329;
    field<f32>(execute14, 0x6C) = x330;
    StateMachine<FileSelectB>::Exit* exit14 = mStateMachine.mExit;
    field<f32>(exit14, 0x68) = x333;
    field<f32>(exit14, 0x6C) = x334;
    ((StateMachineBase*)&mStateMachine)->setName(0xE, "cState_DeleteFinish");
    f32 x339 = data_006A5C44;
    f32 x340 = data_006A5C3C;
    f32 x341 = data_006A5B74;
    f32 x342 = data_006A5C40;
    f32 x343 = data_006A5C48;
    f32 x344 = data_006A5B78;
    field<u8>(b68, 0x0) = 0xE;
    StateMachine<FileSelectB>::Enter* enter15 = mStateMachine.mEnter;
    field<f32>(enter15, 0x70) = x340;
    field<f32>(enter15, 0x74) = x342;
    StateMachine<FileSelectB>::Execute* execute15 = mStateMachine.mExecute;
    field<f32>(execute15, 0x70) = x339;
    field<f32>(execute15, 0x74) = x343;
    StateMachine<FileSelectB>::Exit* exit15 = mStateMachine.mExit;
    field<f32>(exit15, 0x70) = x341;
    field<f32>(exit15, 0x74) = x344;
    ((StateMachineBase*)&mStateMachine)->setName(0xF, "cState_DeleteFinishToWait");
    f32 x349 = data_006A5C54;
    f32 x350 = data_006A5C58;
    f32 x351 = data_006A5B74;
    f32 x352 = data_006A5B78;
    f32 x353 = data_006A5C4C;
    f32 x354 = data_006A5C50;
    field<u8>(b68, 0x0) = 0xF;
    StateMachine<FileSelectB>::Enter* enter16 = mStateMachine.mEnter;
    field<f32>(enter16, 0x78) = x353;
    field<f32>(enter16, 0x7C) = x354;
    StateMachine<FileSelectB>::Execute* execute16 = mStateMachine.mExecute;
    field<f32>(execute16, 0x78) = x349;
    field<f32>(execute16, 0x7C) = x350;
    StateMachine<FileSelectB>::Exit* exit16 = mStateMachine.mExit;
    field<f32>(exit16, 0x78) = x351;
    field<f32>(exit16, 0x7C) = x352;
    ((StateMachineBase*)&mStateMachine)->setName(16, "cState_DeleteCancel");
    f32 x359 = data_006A5C64;
    f32 x360 = data_006A5C68;
    f32 x361 = data_006A5B74;
    f32 x362 = data_006A5B78;
    f32 x363 = data_006A5C5C;
    f32 x364 = data_006A5C60;
    field<u8>(b68, 0x0) = 16;
    StateMachine<FileSelectB>::Enter* enter17 = mStateMachine.mEnter;
    field<f32>(enter17, 0x80) = x363;
    field<f32>(enter17, 0x84) = x364;
    StateMachine<FileSelectB>::Execute* execute17 = mStateMachine.mExecute;
    field<f32>(execute17, 0x80) = x359;
    field<f32>(execute17, 0x84) = x360;
    StateMachine<FileSelectB>::Exit* exit17 = mStateMachine.mExit;
    field<f32>(exit17, 0x80) = x361;
    field<f32>(exit17, 0x84) = x362;
    ((StateMachineBase*)&mStateMachine)->setName(0x11, "cState_StartCopyFull");
    f32 x369 = data_006A5C74;
    f32 x370 = data_006A5C78;
    f32 x371 = data_006A5B74;
    f32 x372 = data_006A5B78;
    f32 x373 = data_006A5C6C;
    f32 x374 = data_006A5C70;
    field<u8>(b68, 0x0) = 0x11;
    StateMachine<FileSelectB>::Enter* enter18 = mStateMachine.mEnter;
    field<f32>(enter18, 0x88) = x373;
    field<f32>(enter18, 0x8C) = x374;
    StateMachine<FileSelectB>::Execute* execute18 = mStateMachine.mExecute;
    field<f32>(execute18, 0x88) = x369;
    field<f32>(execute18, 0x8C) = x370;
    StateMachine<FileSelectB>::Exit* exit18 = mStateMachine.mExit;
    field<f32>(exit18, 0x88) = x371;
    field<f32>(exit18, 0x8C) = x372;
    ((StateMachineBase*)&mStateMachine)->setName(0x12, "cState_CopyFull");
    f32 x379 = data_006A5C7C;
    f32 x380 = data_006A5C80;
    f32 x381 = data_006A5C84;
    f32 x382 = data_006A5C88;
    f32 x383 = data_006A5B74;
    f32 x384 = data_006A5B78;
    field<u8>(b68, 0x0) = 0x12;
    StateMachine<FileSelectB>::Enter* enter19 = mStateMachine.mEnter;
    field<f32>(enter19, 0x90) = x379;
    field<f32>(enter19, 0x94) = x380;
    StateMachine<FileSelectB>::Execute* execute19 = mStateMachine.mExecute;
    field<f32>(execute19, 0x90) = x381;
    field<f32>(execute19, 0x94) = x382;
    StateMachine<FileSelectB>::Exit* exit19 = mStateMachine.mExit;
    field<f32>(exit19, 0x90) = x383;
    field<f32>(exit19, 0x94) = x384;
    ((StateMachineBase*)&mStateMachine)->setName(0x13, "cState_EndCopyFull");
    f32 x389 = data_006A5C94;
    f32 x390 = data_006A5C98;
    f32 x391 = data_006A5B74;
    f32 x392 = data_006A5B78;
    f32 x393 = data_006A5C8C;
    f32 x394 = data_006A5C90;
    field<u8>(b68, 0x0) = 0x13;
    StateMachine<FileSelectB>::Enter* enter20 = mStateMachine.mEnter;
    field<f32>(enter20, 0x98) = x393;
    field<f32>(enter20, 0x9C) = x394;
    StateMachine<FileSelectB>::Execute* execute20 = mStateMachine.mExecute;
    field<f32>(execute20, 0x98) = x389;
    field<f32>(execute20, 0x9C) = x390;
    StateMachine<FileSelectB>::Exit* exit20 = mStateMachine.mExit;
    field<f32>(exit20, 0x98) = x391;
    field<f32>(exit20, 0x9C) = x392;
    ((StateMachineBase*)&mStateMachine)->setName(0x14, "cState_StartCopyChoice");
    f32 x399 = data_006A5CA4;
    f32 x400 = data_006A5CA8;
    f32 x401 = data_006A5B74;
    f32 x402 = data_006A5B78;
    f32 x403 = data_006A5C9C;
    f32 x404 = data_006A5CA0;
    field<u8>(b68, 0x0) = 0x14;
    StateMachine<FileSelectB>::Enter* enter21 = mStateMachine.mEnter;
    field<f32>(enter21, 0xA0) = x403;
    field<f32>(enter21, 0xA4) = x404;
    StateMachine<FileSelectB>::Execute* execute21 = mStateMachine.mExecute;
    field<f32>(execute21, 0xA0) = x399;
    field<f32>(execute21, 0xA4) = x400;
    StateMachine<FileSelectB>::Exit* exit21 = mStateMachine.mExit;
    field<f32>(exit21, 0xA0) = x401;
    field<f32>(exit21, 0xA4) = x402;
    ((StateMachineBase*)&mStateMachine)->setName(0x15, "cState_CopyChoice");
    f32 x409 = data_006A5CB4;
    f32 x410 = data_006A5CAC;
    f32 x411 = data_006A5B74;
    f32 x412 = data_006A5CB0;
    f32 x413 = data_006A5CB8;
    f32 x414 = data_006A5B78;
    field<u8>(b68, 0x0) = 0x15;
    StateMachine<FileSelectB>::Enter* enter22 = mStateMachine.mEnter;
    field<f32>(enter22, 0xA8) = x410;
    field<f32>(enter22, 0xAC) = x412;
    StateMachine<FileSelectB>::Execute* execute22 = mStateMachine.mExecute;
    field<f32>(execute22, 0xA8) = x409;
    field<f32>(execute22, 0xAC) = x413;
    StateMachine<FileSelectB>::Exit* exit22 = mStateMachine.mExit;
    field<f32>(exit22, 0xA8) = x411;
    field<f32>(exit22, 0xAC) = x414;
    ((StateMachineBase*)&mStateMachine)->setName(0x16, "cState_ButtonDecideToStartCopy");
    f32 x419 = data_006A5CC4;
    f32 x420 = data_006A5CC8;
    f32 x421 = data_006A5B74;
    f32 x422 = data_006A5B78;
    f32 x423 = data_006A5CBC;
    f32 x424 = data_006A5CC0;
    field<u8>(b68, 0x0) = 0x16;
    StateMachine<FileSelectB>::Enter* enter23 = mStateMachine.mEnter;
    field<f32>(enter23, 0xB0) = x423;
    field<f32>(enter23, 0xB4) = x424;
    StateMachine<FileSelectB>::Execute* execute23 = mStateMachine.mExecute;
    field<f32>(execute23, 0xB0) = x419;
    field<f32>(execute23, 0xB4) = x420;
    StateMachine<FileSelectB>::Exit* exit23 = mStateMachine.mExit;
    field<f32>(exit23, 0xB0) = x421;
    field<f32>(exit23, 0xB4) = x422;
    ((StateMachineBase*)&mStateMachine)->setName(0x17, "cState_StartCopy");
    f32 x429 = data_006A5B74;
    f32 x430 = data_006A5B78;
    f32 x431 = data_006A5CD4;
    f32 x432 = data_006A5CD8;
    f32 x433 = data_006A5CCC;
    f32 x434 = data_006A5CD0;
    field<u8>(b68, 0x0) = 0x17;
    StateMachine<FileSelectB>::Enter* enter24 = mStateMachine.mEnter;
    field<f32>(enter24, 0xB8) = x433;
    field<f32>(enter24, 0xBC) = x434;
    StateMachine<FileSelectB>::Execute* execute24 = mStateMachine.mExecute;
    field<f32>(execute24, 0xB8) = x431;
    field<f32>(execute24, 0xBC) = x432;
    StateMachine<FileSelectB>::Exit* exit24 = mStateMachine.mExit;
    field<f32>(exit24, 0xB8) = x429;
    field<f32>(exit24, 0xBC) = x430;
    ((StateMachineBase*)&mStateMachine)->setName(0x18, "cState_CopyWait");
    f32 x439 = data_006A5CE4;
    f32 x440 = data_006A5CE8;
    f32 x441 = data_006A5B74;
    f32 x442 = data_006A5B78;
    f32 x443 = data_006A5CDC;
    f32 x444 = data_006A5CE0;
    field<u8>(b68, 0x0) = 0x18;
    StateMachine<FileSelectB>::Enter* enter25 = mStateMachine.mEnter;
    field<f32>(enter25, 0xC0) = x443;
    field<f32>(enter25, 0xC4) = x444;
    StateMachine<FileSelectB>::Execute* execute25 = mStateMachine.mExecute;
    field<f32>(execute25, 0xC0) = x439;
    field<f32>(execute25, 0xC4) = x440;
    StateMachine<FileSelectB>::Exit* exit25 = mStateMachine.mExit;
    field<f32>(exit25, 0xC0) = x441;
    field<f32>(exit25, 0xC4) = x442;
    ((StateMachineBase*)&mStateMachine)->setName(0x19, "cState_CopyDecide");
    f32 x449 = data_006A5CF4;
    f32 x450 = data_006A5CF8;
    f32 x451 = data_006A5B74;
    f32 x452 = data_006A5B78;
    f32 x453 = data_006A5CEC;
    f32 x454 = data_006A5CF0;
    field<u8>(b68, 0x0) = 0x19;
    StateMachine<FileSelectB>::Enter* enter26 = mStateMachine.mEnter;
    field<f32>(enter26, 0xC8) = x453;
    field<f32>(enter26, 0xCC) = x454;
    StateMachine<FileSelectB>::Execute* execute26 = mStateMachine.mExecute;
    field<f32>(execute26, 0xC8) = x449;
    field<f32>(execute26, 0xCC) = x450;
    StateMachine<FileSelectB>::Exit* exit26 = mStateMachine.mExit;
    field<f32>(exit26, 0xC8) = x451;
    field<f32>(exit26, 0xCC) = x452;
    ((StateMachineBase*)&mStateMachine)->setName(0x1A, "cState_Copying");
    f32 x459 = data_006A5B74;
    f32 x460 = data_006A5B78;
    f32 x461 = data_006A5D04;
    f32 x462 = data_006A5D08;
    f32 x463 = data_006A5CFC;
    f32 x464 = data_006A5D00;
    field<u8>(b68, 0x0) = 0x1A;
    StateMachine<FileSelectB>::Enter* enter27 = mStateMachine.mEnter;
    field<f32>(enter27, 0xD0) = x463;
    field<f32>(enter27, 0xD4) = x464;
    StateMachine<FileSelectB>::Execute* execute27 = mStateMachine.mExecute;
    field<f32>(execute27, 0xD0) = x461;
    field<f32>(execute27, 0xD4) = x462;
    StateMachine<FileSelectB>::Exit* exit27 = mStateMachine.mExit;
    field<f32>(exit27, 0xD0) = x459;
    field<f32>(exit27, 0xD4) = x460;
    ((StateMachineBase*)&mStateMachine)->setName(0x1B, "cState_CopyFinish");
    f32 x469 = data_006A5B74;
    f32 x470 = data_006A5B78;
    f32 x471 = data_006A5D0C;
    f32 x472 = data_006A5D10;
    f32 x473 = data_006A5D14;
    f32 x474 = data_006A5D18;
    field<u8>(b68, 0x0) = 0x1B;
    StateMachine<FileSelectB>::Enter* enter28 = mStateMachine.mEnter;
    field<f32>(enter28, 0xD8) = x471;
    field<f32>(enter28, 0xDC) = x472;
    StateMachine<FileSelectB>::Execute* execute28 = mStateMachine.mExecute;
    field<f32>(execute28, 0xD8) = x473;
    field<f32>(execute28, 0xDC) = x474;
    StateMachine<FileSelectB>::Exit* exit28 = mStateMachine.mExit;
    field<f32>(exit28, 0xD8) = x469;
    field<f32>(exit28, 0xDC) = x470;
    ((StateMachineBase*)&mStateMachine)->setName(0x1C, "cState_EndCopy");
    f32 x479 = data_006A5D24;
    f32 x480 = data_006A5D1C;
    f32 x481 = data_006A5B74;
    f32 x482 = data_006A5D20;
    f32 x483 = data_006A5D28;
    f32 x484 = data_006A5B78;
    field<u8>(b68, 0x0) = 0x1C;
    StateMachine<FileSelectB>::Enter* enter29 = mStateMachine.mEnter;
    field<f32>(enter29, 0xE0) = x480;
    field<f32>(enter29, 0xE4) = x482;
    StateMachine<FileSelectB>::Execute* execute29 = mStateMachine.mExecute;
    field<f32>(execute29, 0xE0) = x479;
    field<f32>(execute29, 0xE4) = x483;
    StateMachine<FileSelectB>::Exit* exit29 = mStateMachine.mExit;
    field<f32>(exit29, 0xE0) = x481;
    field<f32>(exit29, 0xE4) = x484;
    ((StateMachineBase*)&mStateMachine)->setName(0x1D, "cState_CopyCancel");
    StateMachine<FileSelectB>::Enter* enter30 = mStateMachine.mEnter;
    f32 x489 = data_006A5B74;
    f32 x490 = data_006A5D30;
    s32 v151 = (s32&)data_006A5B78;
    f32 x491 = data_006A5D34;
    f32 x492 = data_006A5D38;
    field<s32>(enter30, 0xE8) = data_006A5D2C;
    field<f32>(enter30, 0xEC) = x490;
    StateMachine<FileSelectB>::Execute* execute30 = mStateMachine.mExecute;
    field<f32>(execute30, 0xE8) = x491;
    field<f32>(execute30, 0xEC) = x492;
    StateMachine<FileSelectB>::Exit* exit30 = mStateMachine.mExit;
    field<f32>(exit30, 0xE8) = x489;
    field<s32>(exit30, 0xEC) = v151;
    field<u8>(b68, 0x0) = 3;
    mHeadLineStateMachine.initialize(this, *(u8*)b68);
    ((StateMachineBase*)&mHeadLineStateMachine)->setName(0, "cHeadLineState_HeadLineWait");
    s32 v156 = data_006A5D48;
    f32 x501 = data_006A5D44;
    f32 x502 = data_006A5B74;
    f32 x503 = data_006A5B78;
    f32 x504 = data_006A5D3C;
    f32 x505 = data_006A5D40;
    field<u8>(b68, 0x0) = 0;
    StateMachine<FileSelectB>::Enter* enter31 = mHeadLineStateMachine.mEnter;
    field<f32>(enter31, 0x0) = x504;
    field<f32>(enter31, 0x4) = x505;
    StateMachine<FileSelectB>::Execute* execute31 = mHeadLineStateMachine.mExecute;
    field<f32>(execute31, 0x0) = x501;
    field<s32>(execute31, 0x4) = v156;
    StateMachine<FileSelectB>::Exit* exit31 = mHeadLineStateMachine.mExit;
    field<f32>(exit31, 0x0) = x502;
    field<f32>(exit31, 0x4) = x503;
    ((StateMachineBase*)&mHeadLineStateMachine)->setName(1, "cHeadLineState_HeadLineOut");
    s32 v159 = data_006A5D54;
    s32 v160 = data_006A5D58;
    f32 x510 = data_006A5D4C;
    f32 x511 = data_006A5B74;
    f32 x512 = data_006A5B78;
    s32 v161 = data_006A5D50;
    field<u8>(b68, 0x0) = 1;
    StateMachine<FileSelectB>::Enter* enter32 = mHeadLineStateMachine.mEnter;
    field<f32>(enter32, 0x8) = x510;
    field<s32>(enter32, 0xC) = v161;
    StateMachine<FileSelectB>::Execute* execute32 = mHeadLineStateMachine.mExecute;
    field<s32>(execute32, 0x8) = v159;
    field<s32>(execute32, 0xC) = v160;
    StateMachine<FileSelectB>::Exit* exit32 = mHeadLineStateMachine.mExit;
    field<f32>(exit32, 0x8) = x511;
    field<f32>(exit32, 0xC) = x512;
    ((StateMachineBase*)&mHeadLineStateMachine)->setName(2, "cHeadLineState_HeadLineIn");
    StateMachine<FileSelectB>::Enter* enter33 = mHeadLineStateMachine.mEnter;
    s32 v164 = data_006A5D60;
    s32 v165 = data_006A5D64;
    s32 v167 = (s32&)data_006A5B74;
    s32 v166 = (s32&)data_006A5B78;
    f32 x517 = data_006A5D68;
    field<f32>(enter33, 0x10) = data_006A5D5C;
    field<s32>(enter33, 0x14) = v164;
    StateMachine<FileSelectB>::Execute* execute33 = mHeadLineStateMachine.mExecute;
    field<s32>(execute33, 0x10) = v165;
    field<f32>(execute33, 0x14) = x517;
    StateMachine<FileSelectB>::Exit* exit33 = mHeadLineStateMachine.mExit;
    field<s32>(exit33, 0x10) = v167;
    field<s32>(exit33, 0x14) = v166;
}

void FileSelectBtn::executeCopyFinish()
{
    s32 a3;                                                 // the declaration lacks this one
    s32 a2;                                                 // the declaration lacks this one
    if ((s32)mStateMachine.mTimer == 8) {
        mFileState->setFile(mFile, a2, a3);
        mNeedsUpdate = false;
    }
}

void FileSelectBtn::executeCopyMaster()
{

}

void FileSelectBtn::executeCopyToWait()
{
    if (!mAnim.isPlaying()) mStateMachine.change(cState_Wait);
}

void FileSelectBtn::enterCopyToWait()
{
    s32 v;
    s32 v2;
    mAnim.mLayout = mLayout;
    mAnim.mIndex = 0xD;
    mAnim.mMode = 0;
    mAnim.play(1.0f);
    if (mNeedsUpdate) {
        mFileState->setFile(mFile, v, v2);
        mNeedsUpdate = false;
    }
}
