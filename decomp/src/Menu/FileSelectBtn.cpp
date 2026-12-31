#include "Menu/FileSelectBtn.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgrRead6.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Input/ControllerBase.hpp"
#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetGroup.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/CompareText.hpp"
#include "Library/GxCommands.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectB.hpp"
#include "Menu/FileSelectBBackButton.hpp"
#include "Menu/FileSelectBButton.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBStartButton.hpp"
#include "Menu/FileStateOne.hpp"
#include "Menu/KeyBoardGuide.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/SelectFrame.hpp"
#include "Message/DefaultPlayerName.hpp"
#include "Message/MessageWriter.hpp"
#include "Net/ShadowLinkMgrOpponent.hpp"
#include "Raw.hpp"
#include "Save/FileOutputStream.hpp"
#include "Save/SaveFileLocation.hpp"
#include "Save/SaveFilePlayer.hpp"
#include "Save/SaveState.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskPlayRecord.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/BitFlag32.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 sFileSelectCheckOffTracks[3];
extern s32 sFileSelectNextButtons[8][4];
extern s32 sFileSelectCommandButtons[3];

void PadMgr::requestKeyboard(const char16* text)
{
    MessageInfo info;
    if (text) {
        mKeyboardInitialText = (s32)text;
    } else {
        MessageMgr* sMessageMgr2 = sMessageMgr;
        const char16* defaultText = (const char16*)data_007124F8;
        if (sMessageMgr2) {
            info.mIndex = -1;
            info.mText = NULL;
            info.mFile = NULL;
            info.mSize = 0;
            if (sMessageMgr2->getMessage(&info, "Common", "cmn_initial_playername")) defaultText = info.mText;
        }
        mKeyboardInitialText = (s32)defaultText;
    }
    mIsKeyboardRequested = true;
    mIsKeyboardDone = false;
}

void SaveData::setHardMode(s32 file)
{
    mFiles[file].mPlayerInfo.setHardMode();
}

void SaveData::copyFile(s32 to, s32 from)
{
    if (to == from) return;
    SaveFile* source = &mFiles[from];
    SaveFile* target = &mFiles[to];
    memcpy(target, source, 0xE00);
    memcpy(&target->mShadowLinkList, &source->mShadowLinkList, 0x600);
    memcpy((u8*)target + 0x1400, (u8*)source + 0x1400, 0x200);
    mFileFlags[to].mBits |= 7;
}

void SaveData::setPlayerName(s32 file, sead::WSafeString* name)
{
    s32 buffer[7];
    field<u16>(buffer, 0x14) = 0;
    s32 length = name->calcLength();
    if (0xB <= length) length = 0xA;
    memcpy(buffer, (void*)name->cstr(), length << 1);
    field<u16>(buffer, length * 2) = 0;
    s32 fullLength = name->calcLength();
    mFiles[file].mPlayerInfo.setName(name->cstr(), (u16)fullLength);
}

void FileSelectLayoutMgr::openKeyBoardGuide()
{
    KeyBoardGuide* keyBoardGuide = mKeyBoardGuide;
    if (!keyBoardGuide) return;
    keyBoardGuide->requestIn();
}

void FileSelectLayoutMgr::closeKeyBoardGuide()
{
    KeyBoardGuide* keyBoardGuide = mKeyBoardGuide;
    if (!keyBoardGuide) return;
    keyBoardGuide->requestClose();
}

void FileSelectB::closeButtons()
{
    FileSelectBBackButton* backButton = mBackButton;
    if ((u8)backButton->mState == 3 && (u8)backButton->mNextState == 3) backButton->requestOut();
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState == 3 && (u8)startButton->mNextState == 3) startButton->requestOut();
    for (s32 i = 0; i < 6; i++) {
        FileSelectBButton* button = mButtons[safeIndex(i, 6)];
        if ((u8)button->mState == 3) {
            button = (FileSelectBButton*)(u8)button->mNextState;
            if ((u32)(s32)button == (u32)3) {
                button = mButtons[safeIndex(i, 6)];
                button->requestOut();
            }
        }
    }
}

void FileSelectB::executeStartCopy()
{
    if ((u8)mStateMachine.mPrevState == 6) {
        bool v = mDecideAnim.isPlaying();
        if (v || mHeadLineAnim.isPlaying()) return;
        s32 selectedFile = mSelectedFile;
        bool v3 = mFiles[safeIndex(selectedFile, 3)]->mAnim.isPlaying();
        if (v3 || sFileSelectLayoutMgr->isCursorShown()) return;
    } else {
        s32 copyFile = mCopyFile;
        FileSelectBtn** p = &mFiles[safeIndex(copyFile, 3)];
        if ((u8)(*p)->mStateMachine.mState != 0xD || sFileSelectLayoutMgr->isCursorShown()) return;
        s32 copyFile2 = mCopyFile;
        mFiles[safeIndex(copyFile2, 3)]->mLayout->mLayout->mRootPane->mParent->removeChild(mFiles[safeIndex(copyFile2, 3)]->mLayout->mLayout->mRootPane);
        s32 copyFile3 = mCopyFile;
        GameLayout* layout = mFiles[safeIndex(copyFile3, 3)]->mLayout->mLayout;
        nw::lyt::Pane* framePane = mLayout->findPane(sCopyFileOnePaneName);
        framePane->appendChild(layout->mRootPane);
    }
    mStateMachine.change(0x18);
}

void FileSelectB::selectButton(s32 button, bool playsSound)
{
    FileSelectBBackButton* backButton;
    nw::lyt::Pane* backFrame;
    FileSelectBButton** p;
    FileSelectBButton** p2;
    FileSelectBButton* selected;
    nw::lyt::Pane* buttonFrame;
    FileSelectBStartButton* startButton;
    nw::lyt::Pane* startFrame;
    if ((u8)mStateMachine.mState == 0) return;
    if (mSelection != button) unselectButtons();
    switch (button) {
    case 0: case 1: case 2: case 3: case 4: case 5:
        p = &mButtons[0];
        p2 = &p[button];
        if ((u32)button < 6) p = p2;
        selected = *p;
        buttonFrame = selected->mLayout->findPane(sFileSelectButtonFramePaneName);
        sFileSelectLayoutMgr->moveCursor(buttonFrame);
        selected->mWaitInOutAnim.mLayout = selected->mLayout;
        selected->mWaitInOutAnim.mIndex = 5;
        selected->mWaitInOutAnim.mMode = 0;
        selected->mWaitInOutAnim.play(1.0f);
        selected->mWaitAnim.play(1.0f);
        selected->mWaitAnim.setFrame(0);
        if (playsSound) {
            if ((u32)button >= 6) p2 = &mButtons[0];
            (*p2)->playSE(sead::SafeString("SE_S_SELECT"), NULL);
        }
        break;
    case 6:
        startButton = mStartButton;
        startFrame = startButton->mLayout->findPane(sFileSelectButtonFramePaneName);
        sFileSelectLayoutMgr->moveCursor(startFrame);
        startButton->mWaitInOutAnim.mLayout = startButton->mLayout;
        startButton->mWaitInOutAnim.mIndex = 5;
        startButton->mWaitInOutAnim.mMode = 0;
        startButton->mWaitInOutAnim.play(1.0f);
        startButton->mWaitAnim.play(1.0f);
        startButton->mWaitAnim.setFrame(0);
        if (playsSound) mStartButton->playSE(sead::SafeString("SE_S_SELECT"), NULL);
        break;
    case 7:
        backButton = mBackButton;
        backFrame = backButton->mLayout->findPane(sFileSelectButtonFramePaneName);
        sFileSelectLayoutMgr->moveCursor(backFrame);
        backButton->mWaitInOutAnim.mLayout = backButton->mLayout;
        backButton->mWaitInOutAnim.mIndex = 5;
        backButton->mWaitInOutAnim.mMode = 0;
        backButton->mWaitInOutAnim.play(1.0f);
        backButton->mWaitAnim.play(1.0f);
        backButton->mWaitAnim.setFrame(0);
        if (playsSound) mBackButton->playSE(sead::SafeString("SE_S_SELECT"), NULL);
        break;
    default:
        break;
    }
    mSelection = button;
    sFileSelectLayoutMgr->openCursor();
}

void FileSelectB::executeAnimToWait()
{
    bool v = mDecideAnim.isPlaying();
    if (!v) {
        s32 selectedFile = mSelectedFile;
        FileSelectBtn** p = &mFiles[safeIndex(selectedFile, 3)];
        if ((u8)(*p)->mStateMachine.mState == 0) mStateMachine.change(0);
    }
}

void FileSelectB::executeCopyCancel()
{
    bool v = mHeadLineAnim.isPlaying();
    if (!v && !mDecideAnim.isPlaying()) {
        s32 selectedFile = mSelectedFile;
        FileSelectBtn** p = &mFiles[safeIndex(selectedFile, 3)];
        if ((u8)(*p)->mStateMachine.mState == 3) {
            s32 i = 0;
            s32 v3 = i;
            do {
                if (mSelectedFile != i) {
                    mFiles[safeIndex(i, 3)]->mLayout->mLayout->mRootPane->mParent->removeChild(mFiles[safeIndex(i, 3)]->mLayout->mLayout->mRootPane);
                    GameLayout* fileLayout = mFiles[safeIndex(i, 3)]->mLayout->mLayout;
                    nw::lyt::Pane* framePane = mLayout->findPane(sFileSelectBPaneNames[i]);
                    framePane->appendChild(fileLayout->mRootPane);
                    FileSelectBtn* file = mFiles[safeIndex(i, 3)];
                    s8 state = file->mStateMachine.mState;
                    if (state != -1) {
                        StateMachine<FileSelectBtn>::Exit* exit = file->mStateMachine.mExit;
                        if (field<s32>(exit, state * 8) == 0) {
                            s32 v9 = field<s32>(exit, state * 8 + 0x4);
                            if ((v9 & 1) == 0 || v9 == 0) goto L53;
                        }
                        (file->mStateMachine.mOwner->*exit[state])(0);
                    }
                L53:;
                    EventPlayer* events = file->mStateMachine.mEvents;
                    s32 state2 = (u8)file->mStateMachine.mState;
                    file->mStateMachine.mState = 0;
                    file->mStateMachine.mTimer = v3;
                    file->mStateMachine.mPrevState = state2;
                    if (events) {
                        const char* p2 = ((sead::SafeString*)field<s32>(file, 0xD4))->cstr();
                        file->mStateMachine.mEvents->start(p2);
                    }
                    s8 state3 = file->mStateMachine.mState;
                    StateMachine<FileSelectBtn>::Enter* enter = file->mStateMachine.mEnter;
                    if (field<s32>(enter, state3 * 8) == 0) {
                        s32 v14 = field<s32>(enter, state3 * 8 + 0x4);
                        if ((v14 & 1) == 0 || v14 == 0) goto L7D;
                    }
                    (file->mStateMachine.mOwner->*enter[state3])();
                }
            L7D:;
                i++;
            } while (i < 3);
            mStateMachine.change(6);
        }
    }
}

void FileSelectB::executeCopyChoice()
{
    updateTouch();
    s32 selectedFile = mSelectedFile;
    s32 i = 0;
    s32 v3 = i;
    do {
        if (selectedFile != i) {
            FileSelectBtn** p = &mFiles[safeIndex(i, 3)];
            if (((*p)->mTouchArea->mFlags & 8) != 0) mIsKeyControl = v3;
            FileSelectBtn** p2 = &mFiles[safeIndex(i, 3)];
            if (((*p2)->mTouchArea->mFlags & 16) != 0) {
                mCopyFile = i;
                s8 state = mStateMachine.mState;
                if (state != -1) {
                    StateMachine<FileSelectB>::Exit* exit = mStateMachine.mExit;
                    if (field<s32>(exit, state * 8) == 0) {
                        s32 v33 = field<s32>(exit, state * 8 + 0x4);
                        if ((v33 & 1) == 0 || v33 == 0) goto L60;
                    }
                    (mStateMachine.mOwner->*exit[state])(0x17);
                }
            L60:;
                EventPlayer* events = mStateMachine.mEvents;
                s32 state2 = (u8)mStateMachine.mState;
                mStateMachine.mState = 0x17;
                mStateMachine.mTimer = v3;
                mStateMachine.mPrevState = state2;
                if (events) {
                    const char* p4 = ((u32)field<s32>(this, 0x184) > 0x17 ? (sead::SafeString*)(field<s32>(this, 0x188) + 0x33C) : (sead::SafeString*)field<s32>(this, 0x188))->cstr();
                    mStateMachine.mEvents->start(p4);
                }
                s8 state3 = mStateMachine.mState;
                StateMachine<FileSelectB>::Enter* enter = mStateMachine.mEnter;
                if (field<s32>(enter, state3 * 8) == 0) {
                    s32 v38 = field<s32>(enter, state3 * 8 + 0x4);
                    if ((v38 & 1) == 0 || v38 == 0) goto L8D;
                }
                (mStateMachine.mOwner->*enter[state3])();
            L8D:;
                sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE"), NULL);
                return;
            }
            FileSelectBtn** p3 = &mFiles[safeIndex(i, 3)];
            if (((*p3)->mTouchArea->mFlags & 32) != 0) mIsKeyControl = true;
        }
        i++;
    } while (i < 3);
    if (mIsKeyControl) {
        u8 padIndex = mPadIndex;
        u32 pressed = sPadMgr->mPads[padIndex].mBase.mPadTrig;
        if ((s32)(pressed & 1) != 0) {
            s32 selection3 = mSelection;
            if (selection3 == 7) {
                decideButton();
                return;
            }
            mCopyFile = selection3;
            mStateMachine.change(0x16);
            sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE"), NULL);
            return;
        }
        if ((s32)(pressed & 2) != 0) {
            selectButton(7, false);
            decideButton();
            return;
        }
        if ((s32)(pressed & 0x220000) != 0) {
            s32 selection = mSelection;
            s32 nextFile = selection == 7 ? 0 : selection + 1;
            if (selectedFile == nextFile) nextFile++;
            if (nextFile < 3) {
                selectFile(nextFile);
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
            } else {
                selectButton(7, true);
            }
        }
        u8 padIndex2 = mPadIndex;
        s32 prevFile = (s32)sPadMgr;
        if ((field<s32>(prevFile, padIndex2 * 400 + 0x20) & 0x110000) != 0) {
            s32 selection2 = mSelection;
            if (selection2 != 7) prevFile = selection2 - 1;
            s32 selectedFile2 = mSelectedFile;
            if (selection2 == 7) prevFile = 2;
            if (selectedFile2 == prevFile) prevFile--;
            if (prevFile >= 0) {
                selectFile(prevFile);
                sSoundMgr->playSE(sead::SafeString("SE_S_SELECT"), NULL);
            } else {
                selectButton(7, true);
            }
        }
    }
    if (mBackButton->mIsDecided) {
        closeButtons();
        mStateMachine.change(0x1D);
        mBackButton->playSE(sead::SafeString("SE_S_BACK"), NULL);
    }
}

void FileSelectB::executeCopyDecide()
{
    if (sSaveMgr->copyFile(mCopyFile, mSelectedFile)) mStateMachine.change(0x1A);
}

void FileSelectB::executeCopyFinish()
{
    if (field<u8>(sWindowFocusMgr, 0xA4) == 0) {
        FileSelectBButton* buttons = mButtons[0];
        if (!buttons->mIsDecided && !buttons->mIsKeyDecided && !mCopyAnim.isPlaying()) {
            s32 copyFile = mCopyFile;
            bool v = mFiles[safeIndex(copyFile, 3)]->mAnim.isPlaying();
            if (!v) {
                mIsKeyControl = true;
                setWindowFocusEnabled(sWindowFocusMgr, true);
            }
        }
    }
    updateTouch();
    u8 padIndex = mPadIndex;
    if (mIsKeyControl && (s32)(sPadMgr->mPads[padIndex].mBase.mPadTrig & 1) != 0) {
        decideButton();
        return;
    }
    if (mButtons[0]->mIsDecided) {
        closeButtons();
        mStateMachine.change(0x1C);
        sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE"), NULL);
    }
}

void FileSelectB::executeDeleteWait()
{
    s32 commandButtons[8];
    s32 isAllHeld;
    LayoutAnim* layoutAnim3;
    s32 frame4;
    LayoutAnim* layoutAnim4;
    s32 sFileSelectCheckOffTracks2;
    s32 i;
    s32 commandFrames;
    u32 pressed;
    s32 sFileSelectCommandButtons2;
    s32 sFileSelectCommandButtons3;
    LayoutAnim* layoutAnim;
    s32 sFileSelectCheckOnTracks2;
    LayoutAnim* layoutAnim2;
    s32 frame;
    s32 soundId;
L0_0:;
    updateTouch();
    u8 padIndex = mPadIndex;
    sead::ControllerBase* pad = &sPadMgr->mPads[padIndex].mBase;
    if (!mIsKeyControl) goto LA8;
L12:;
    pressed = pad->mPadTrig;
    if ((s32)(pressed & 1) == 0) goto L1A;
    goto L15;
L1A:;
    if ((s32)(pressed & 2) == 0) goto L26;
    goto L1C;
L26:;
    sFileSelectCommandButtons2 = sFileSelectCommandButtons[0];
    sFileSelectCommandButtons3 = sFileSelectCommandButtons[1];
    isAllHeld = 1;
    commandButtons[2] = sFileSelectCommandButtons[2];
    i = 0;
    commandButtons[0] = sFileSelectCommandButtons2;
    commandButtons[1] = sFileSelectCommandButtons3;
    if ((s32)(pad->mPadTrig & commandButtons[i]) == 0) goto L45;
L36:;
    sFileSelectCheckOnTracks2 = sFileSelectCheckOnTracks[i];
    layoutAnim = &mCommandAnims[safeIndex(i, 3)];
    layoutAnim->mLayout = mLayout;
    layoutAnim->mIndex = sFileSelectCheckOnTracks2;
    layoutAnim->mMode = 0;
    mCommandAnims[safeIndex(i, 3)].play(1.0f);
L45:;
    if ((s32)(commandButtons[i] & pad->mPadHold) == 0) goto L68;
    goto L49;
L68:;
    isAllHeld = 0;
    mCommandFrames = 0;
    if ((s32)(pad->mPadRelease & commandButtons[i]) == 0) goto L8E;
    goto L6E;
L49:;
    layoutAnim2 = &mCommandAnims[safeIndex(i, 3)];
    if (layoutAnim2->mIndex != sFileSelectCheckOnTracks[i]) goto L68_4D0;
    goto L51;
L68_4D0:;
    isAllHeld = 0;
    mCommandFrames = 0;
    if ((s32)(pad->mPadRelease & commandButtons[i]) == 0) goto L8E;
    goto L6E;
L51:;
    frame = mCommandAnims[safeIndex(i, 3)].getFrame();
    if (frame == 0) goto L68_550_1;
    goto L59;
L68_550_1:;
    isAllHeld = 0;
    mCommandFrames = 0;
    if ((s32)(pad->mPadRelease & commandButtons[i]) == 0) goto L8E;
    goto L6E;
L59:;
    soundId = sSoundMgr->getSoundId("SE_S_FILE_DELETE_X");
    sSoundMgr->playSEById(soundId + i, NULL);
    if ((s32)(pad->mPadRelease & commandButtons[i]) == 0) goto L8E;
L6E:;
    layoutAnim3 = &mCommandAnims[safeIndex(i, 3)];
    if (layoutAnim3->mIndex != sFileSelectCheckOnTracks[i]) goto L8E;
L76:;
    frame4 = mCommandAnims[safeIndex(i, 3)].getFrame();
    if (frame4 == 0) goto L8E;
L7E:;
    layoutAnim4 = &mCommandAnims[safeIndex(i, 3)];
    sFileSelectCheckOffTracks2 = sFileSelectCheckOffTracks[i];
    layoutAnim4->mLayout = mLayout;
    layoutAnim4->mIndex = sFileSelectCheckOffTracks2;
    layoutAnim4->mMode = 0;
    mCommandAnims[safeIndex(i, 3)].play(1.0f);
L8E:;
    i++;
    if (i < 3) goto L32_8E0;
    goto L91;
L32_8E0:;
    if ((s32)(pad->mPadTrig & commandButtons[i]) == 0) goto L45;
    goto L36;
L91:;
    if (isAllHeld == 0) goto LA8;
L93:;
    commandFrames = mCommandFrames + 1;
    mCommandFrames = commandFrames;
    if ((u32)commandFrames < 0xB4) goto LA8;
    goto L98;
LA8:;
    if (!mBackButton->mIsDecided) goto L17;
LAC:;
    closeButtons();
    mStateMachine.change(16);
    mBackButton->playSE(sead::SafeString("SE_S_BACK"), NULL);
    return;
L98:;
    closeButtons();
    mStateMachine.change(0xB);
    sSoundMgr->playSE(sead::SafeString("SE_S_FILE_DELETE"), NULL);
    return;
L1C:;
    selectButton(7, false);
    decideButton();
    return;
L15:;
    decideButton();
L17:;
}

void FileSelectB::executeHeadLineIn()
{
    if (!mHeadLineTextAnim.isPlaying()) mHeadLineStateMachine.change(0);
}

void FileSelectB::executeModeSelect()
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
    if (!mButtons[3]->mIsDecided) {
        if (!mButtons[4]->mIsDecided) {
            if (mBackButton->mIsDecided) {
                closeButtons();
                mStateMachine.change(7);
                mBackButton->playSE(sead::SafeString("SE_S_BACK"), NULL);
                return;
            }
            if (!isKeyControl) return;
            u8 padIndex2 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex2].mBase.mPadTrig & 0x220000) != 0) {
                s32 nextButton = mSelection + 1;
                if (nextButton > 7) {
                    nextButton = 3;
                } else if (nextButton == 5) {
                    nextButton = 7;
                }
                selectButton(nextButton, true);
            }
            u8 padIndex3 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex3].mBase.mPadTrig & 0x110000) == 0) return;
            s32 prevButton = mSelection - 1;
            if (prevButton < 3) {
                prevButton = 7;
            } else if (prevButton == 6) {
                prevButton = 4;
            }
            selectButton(prevButton, true);
            return;
        }
        mIsHardMode = true;
        s32 selectedFile = mSelectedFile;
        FileStateOne* fileState = mFiles[safeIndex(selectedFile, 3)]->mFileState;
        fileState->mIsHardMode = true;
        fileState->mHardModeAnim.mMode = 0;
        fileState->mHardModeAnim.play(1.0f);
    }
    sSoundMgr->playSE(sead::SafeString("SE_S_DECIDE_S"), NULL);
    mStateMachine.change(4);
}

void FileSelectB::executeCntSelected()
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
    if (!mStartButton->mIsDecided) {
        if (mBackButton->mIsDecided) {
            closeButtons();
            mStateMachine.change(7);
            mBackButton->playSE(sead::SafeString("SE_S_BACK"), NULL);
            return;
        }
        if (mButtons[1]->mIsDecided) {
            sSoundMgr->playSE(sead::SafeString("SE_S_FILE_COPY_DECIDE"), NULL);
            mCopyTargetNum = 0;
            for (s32 i = 0; i < 3; i++) {
                if (mSelectedFile != i) {
                    s32 v17 = i * 0x581;
                    if (((SaveFile*)((u8*)sSaveMgr + v17 * 4 + 0x9CC))->isNew() && ((SaveFilePlayer*)&sSaveMgr->mSaveData.mFiles[0].mPlayerInfo.mName[v17 * 2])->isNameEmpty()) {
                        mCopyTargetNum++;
                        mCopyFile = i;
                    }
                }
            }
            s32 copyTargetNum = mCopyTargetNum;
            if (copyTargetNum == 2) {
                mStateMachine.change(0x14);
                return;
            }
            if (copyTargetNum == 1) {
                mStateMachine.change(0x17);
                return;
            }
            mStateMachine.change(0x11);
            return;
        }
        if (mButtons[2]->mIsDecided) {
            mStateMachine.change(9);
            sSoundMgr->playSE(sead::SafeString("SE_S_FILE_DELETE_DECIDE"), NULL);
            return;
        }
        if (isKeyControl) {
            u8 padIndex2 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex2].mBase.mPadTrig & 0x220000) != 0) {
                s32 selection = mSelection;
                s32 lowerButton = sFileSelectNextButtons[selection][1];
                if (selection != lowerButton) selectButton(lowerButton, true);
            }
            u8 padIndex3 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex3].mBase.mPadTrig & 0x110000) != 0) {
                s32 selection2 = mSelection;
                s32 upperButton = sFileSelectNextButtons[selection2][0];
                if (selection2 != upperButton) selectButton(upperButton, true);
            }
            u8 padIndex4 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex4].mBase.mPadTrig & 0x880000) != 0) {
                s32 selection3 = mSelection;
                s32 rightButton = sFileSelectNextButtons[selection3][3];
                if (selection3 != rightButton) selectButton(rightButton, true);
            }
            u8 padIndex5 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex5].mBase.mPadTrig & 0x440000) != 0) {
                s32 selection4 = mSelection;
                s32 leftButton = sFileSelectNextButtons[selection4][2];
                if (selection4 != leftButton) selectButton(leftButton, true);
            }
        }
    } else {
        mStateMachine.change(8);
    }
}

void FileSelectB::executeEndCopyFull()
{
    bool v = mDecideAnim.isPlaying();
    if (!v && !mFileFullAnim.isPlaying()) {
        s32 selectedFile = mSelectedFile;
        nw::lyt::Pane* pane = mFiles[safeIndex(selectedFile, 3)]->mLayout->findPane("L_FileStateOne_00");
        mLayout->setPaneVisible(pane, 1);
        mStateMachine.change(6);
    }
}

void FileSelectB::executeHeadLineOut()
{
    if (mHeadLineTextAnim.getFrame() >= 8) mHeadLineStateMachine.change(2);
}

void FileSelectB::enterCopying()
{

}

void FileSelectB::enterEndCopy()
{
    mHeadLineLabel.mStringTop = sHeadLineWaitLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mHeadLineAnim.mMode = 2;
    mHeadLineAnim.play(1.0f);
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
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_Wait);
    for (s32 i = 0; i < 3; i++) {
        if (mSelectedFile != i) {
            mFiles[safeIndex(i, 3)]->mLayout->mLayout->mRootPane->mParent->removeChild(mFiles[safeIndex(i, 3)]->mLayout->mLayout->mRootPane);
            GameLayout* fileLayout = mFiles[safeIndex(i, 3)]->mLayout->mLayout;
            nw::lyt::Pane* framePane = mLayout->findPane(sFileSelectBPaneNames[i]);
            framePane->appendChild(fileLayout->mRootPane);
            if (mCopyFile != i) {
                FileSelectBtn* file = mFiles[safeIndex(i, 3)];
                s8 state2 = file->mStateMachine.mState;
                if (state2 != -1) {
                    StateMachine<FileSelectBtn>::Exit* exit = file->mStateMachine.mExit;
                    if (field<s32>(exit, state2 * 8) == 0) {
                        s32 v16 = field<s32>(exit, state2 * 8 + 0x4);
                        if ((v16 & 1) == 0 || v16 == 0) goto L7C;
                    }
                    (file->mStateMachine.mOwner->*exit[state2])(0);
                }
            L7C:;
                EventPlayer* events = file->mStateMachine.mEvents;
                s32 state3 = (u8)file->mStateMachine.mState;
                file->mStateMachine.mState = 0;
                file->mStateMachine.mTimer = 0;
                file->mStateMachine.mPrevState = state3;
                if (events) {
                    const char* p = ((sead::SafeString*)field<s32>(file, 0xD4))->cstr();
                    file->mStateMachine.mEvents->start(p);
                }
                s8 state4 = file->mStateMachine.mState;
                StateMachine<FileSelectBtn>::Enter* enter = file->mStateMachine.mEnter;
                if (field<s32>(enter, state4 * 8) == 0) {
                    s32 v21 = field<s32>(enter, state4 * 8 + 0x4);
                    if ((v21 & 1) == 0 || v21 == 0) goto LA6;
                }
                (file->mStateMachine.mOwner->*enter[state4])();
            }
        }
    LA6:;
    }
    s32 copyFile = mCopyFile;
    mFiles[safeIndex(copyFile, 3)]->mStateMachine.change(FileSelectBtn::cState_CopyToWait);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
    setWindowFocusEnabled(sWindowFocusMgr, false);
}

void FileSelectB::executeNewSelected()
{
    s32 newName3[2];
    PadMgr* sPadMgr2;
    updateTouch();
    if (mIsKeyControl) {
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
    if (mButtons[5]->mIsDecideStart) {
        setWindowFocusEnabled(sWindowFocusMgr, false);
        sSoundMgr->playSE(sead::SafeString("SE_S_CHANGE_NAME_DECIDE"), NULL);
        sFileSelectLayoutMgr->openKeyBoardGuide();
    }
    if (!mIsNaming) {
        bool v7 = sFileSelectLayoutMgr->isKeyBoardGuideOpen();
        if (!v7) {
            if (!mIsNaming) goto L74;
        } else {
            const char16* initialText = mPlayerName.cstr();
            sPadMgr->requestKeyboard(initialText);
            mIsNaming = true;
        }
    }
    sPadMgr2 = sPadMgr;
    if (sPadMgr2->mIsKeyboardDone && sPadMgr2->mKeyboardConfig.mTextOffset != -1) {
        mPlayerName.mStringTop = (const char16*)(sPadMgr2->mKeyboardConfig.mTextOffset + sPadMgr2->mKeyboardBuffer);
        s32 selectedFile = mSelectedFile;
        mFiles[safeIndex(selectedFile, 3)]->mFileState->setName(&mPlayerName);
    }
    if (mIsNaming && (u8)mButtons[5]->mStateMachine.mState == 0 && !sPadMgr->mIsKeyboardRequested) {
        mIsKeyControl = true;
        setWindowFocusEnabled(sWindowFocusMgr, true);
        mIsNaming = false;
        sFileSelectLayoutMgr->closeKeyBoardGuide();
    }
L74:;
    if (!mStartButton->mIsDecided) {
        if (mBackButton->mIsDecided) {
            closeButtons();
            s32 selectedFile2 = mSelectedFile;
            mFiles[safeIndex(selectedFile2, 3)]->mFileState->setNewFile();
            mStateMachine.change(7);
            mBackButton->playSE(sead::SafeString("SE_S_BACK"), NULL);
            return;
        }
        if (mIsKeyControl) {
            u8 padIndex2 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex2].mBase.mPadTrig & 0x220000) != 0) {
                s32 nextButton = mSelection + 1;
                if (nextButton > 7) nextButton = 5;
                selectButton(nextButton, true);
            }
            u8 padIndex3 = mPadIndex;
            if ((s32)(sPadMgr->mPads[padIndex3].mBase.mPadTrig & 0x110000) != 0) {
                s32 prevButton = mSelection - 1;
                if (prevButton < 5) prevButton = 7;
                selectButton(prevButton, true);
            }
        }
    } else {
        if (mIsHardMode) sSaveMgr->mSaveData.setHardMode(mSelectedFile);
        field<s32>(((sead::WSafeString*)newName3), 0x0) = (s32)data_006F599C;
        ((sead::WSafeString*)newName3)->mStringTop = mPlayerName.mStringTop;
        sSaveMgr->mSaveData.setPlayerName(mSelectedFile, ((sead::WSafeString*)newName3));
        mStateMachine.change(8);
    }
}

void FileSelectB::updateTouch()
{
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mStateMachine.mState == 0 && !startButton->mIsKeyDecided) {
        FileSelectBBackButton* backButton = mBackButton;
        if ((u8)backButton->mStateMachine.mState != 0 || backButton->mIsKeyDecided) {
            selectButton(7, false);
            mIsKeyControl = false;
            return;
        }
        s32 i = 0;
        for (;;) {
            FileSelectBButton** p = &mButtons[safeIndex(i, 6)];
            if ((u8)(*p)->mStateMachine.mState == 0) {
                FileSelectBButton** p2 = &mButtons[safeIndex(i, 6)];
                if (!(*p2)->mIsKeyDecided) {
                    i++;
                    if (i < 6) continue;
                    break;
                }
            }
            selectButton(i, false);
            mIsKeyControl = false;
            return;
        }
        if (!mIsNaming) {
            bool v = sFileSelectLayoutMgr->isKeyBoardGuideClosed();
            if (v) mIsKeyControl = true;
        }
    } else {
        selectButton(6, false);
        mIsKeyControl = false;
    }
}

void FileSelectB::executeHeadLineWait()
{

}

void FileSelectB::enterHeadLineIn()
{
    MessageInfo info;
    mHeadLineTextAnim.play(1.0f);
    mHeadLineTextAnim.setFrame(8);
    info.mText = NULL;
    info.mFile = NULL;
    info.mIndex = -1;
    info.mSize = 0;
    if (mHeadLineText && sMessageMgr->getMessage(&info, sFileSelectBName, mHeadLineLabel)) {
        if (mHeadLineLabel.isEqual(sHeadLineCopyWaitLabel)) {
            mHeadLineWriter->mNumbers[0] = mSelectedFile + 1;
            mHeadLineWriter->mNumbers[1] = mCopyFile + 1;
        }
        mHeadLineWriter->start(&info);
        MessageWriter* headLineWriter = mHeadLineWriter;
        GameTextBox* headLineText = mHeadLineText;
        headLineWriter->mDrawnLineNum = 0;
        headLineWriter->mDrawnPauseNum = 0;
        MessageWriter* headLineWriter2 = mHeadLineWriter;
        headLineText->setString(headLineWriter2->mText, 0, headLineWriter2->mTextSize >> 1);
    }
}

void FileSelectB::enterModeSelect()
{
    FileSelectBButton* buttons = mButtons[3];
    if ((u8)buttons->mState == 0 && (u8)buttons->mNextState == 0) buttons->mNextState = 1;
    selectButton(3, false);
    FileSelectBButton* buttons2 = mButtons[4];
    if ((u8)buttons2->mState == 0 && (u8)buttons2->mNextState == 0) buttons2->mNextState = 1;
    FileSelectBBackButton* backButton = mBackButton;
    if ((u8)backButton->mState == 0 && (u8)backButton->mNextState == 0) backButton->mNextState = 1;
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void FileSelectB::enterCntSelected()
{
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState == 0 && (u8)startButton->mNextState == 0) startButton->mNextState = 1;
    selectButton(6, false);
    FileSelectBBackButton* backButton = mBackButton;
    if ((u8)backButton->mState == 0 && (u8)backButton->mNextState == 0) backButton->mNextState = 1;
    FileSelectBButton* buttons = mButtons[1];
    if ((u8)buttons->mState == 0 && (u8)buttons->mNextState == 0) buttons->mNextState = 1;
    FileSelectBButton* buttons2 = mButtons[2];
    if ((u8)buttons2->mState == 0 && (u8)buttons2->mNextState == 0) buttons2->mNextState = 1;
    mCopyAnim.mLayout = mLayout;
    mCopyAnim.mIndex = 0x1F;
    mCopyAnim.mMode = 1;
    mCopyAnim.play(1.0f);
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void FileSelectB::enterEndCopyFull()
{
    mHeadLineLabel.mStringTop = sHeadLineSelectedLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xF;
    mDecideAnim.mMode = 2;
    mDecideAnim.play(1.0f);
    mFileFullAnim.mLayout = mLayout;
    mFileFullAnim.mIndex = 0x1D;
    mFileFullAnim.mMode = 0;
    mFileFullAnim.play(1.0f);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterHeadLineOut()
{
    mHeadLineTextAnim.play(1.0f);
}

void FileSelectB::enterNewSelected()
{
    MessageInfo info;
    FileSelectBButton* buttons = mButtons[5];
    if ((u8)buttons->mState == 0 && (u8)buttons->mNextState == 0) buttons->mNextState = 1;
    selectButton(5, false);
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState == 0 && (u8)startButton->mNextState == 0) startButton->mNextState = 1;
    FileSelectBBackButton* backButton = mBackButton;
    s32 v3 = (u8)backButton->mState;
    s32 v4 = 0;
    if (v3 == v4) {
        v3 = (u8)backButton->mNextState;
        v4 = 0;
    }
    if (v3 == v4) backButton->mNextState = 1;
    mPlayerName.mStringTop = (const char16*)data_00712510;
    MessageMgr* sMessageMgr2 = sMessageMgr;
    if (sMessageMgr2) {
        info.mIndex = -1;
        info.mText = NULL;
        info.mFile = NULL;
        info.mSize = 0;
        bool message = sMessageMgr2->getMessage(&info, "Common", "cmn_initial_playername");
        if (message) mPlayerName.mStringTop = info.mText;
    }
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mFileState->setName(&mPlayerName);
    mIsNaming = false;
    mIsKeyControl = true;
    setWindowFocusEnabled(sWindowFocusMgr, true);
}

void FileSelectB::executeStartCopyChoice()
{
    if (!mHeadLineAnim.isPlaying() && !mDecideAnim.isPlaying()) mStateMachine.change(0x15);
}

void FileSelectB::enterAnimToDelete()
{
    mHeadLineLabel.mStringTop = sHeadLineDeleteLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xF;
    mDecideAnim.mMode = 0;
    mDecideAnim.play(1.0f);
    mDeleteAnim.mLayout = mLayout;
    mDeleteAnim.mIndex = 0x13;
    mDeleteAnim.mMode = 0;
    mDeleteAnim.play(1.0f);
    FileSelectBStartButton* startButton = mStartButton;
    if ((u8)startButton->mState == 3 && (u8)startButton->mNextState == 3) startButton->requestOut();
    for (s32 i = 0; i < 6; i++) {
        FileSelectBButton* button = mButtons[safeIndex(i, 6)];
        if ((u8)button->mState == 3 && (u8)button->mNextState == 3) mButtons[safeIndex(i, 6)]->requestOut();
    }
    mCommandFrames = 0;
    for (s32 commandIndex = 0; commandIndex < 3; commandIndex++) {
        s32 track = sFileSelectCheckOnTracks[commandIndex];
        LayoutAnim* layoutAnim = &mCommandAnims[safeIndex(commandIndex, 3)];
        layoutAnim->mLayout = mLayout;
        layoutAnim->mIndex = track;
        layoutAnim->mMode = 0;
        mCommandAnims[safeIndex(commandIndex, 3)].showFirstFrame();
    }
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterDeleteCancel()
{
    mHeadLineLabel.mStringTop = sHeadLineSelectedLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    mDecideAnim.mLayout = mLayout;
    mDecideAnim.mIndex = 0xF;
    mDecideAnim.mMode = 2;
    mDecideAnim.play(1.0f);
    mDeleteAnim.mLayout = mLayout;
    mDeleteAnim.mIndex = 0x1A;
    mDeleteAnim.mMode = 0;
    mDeleteAnim.play(1.0f);
    unselectButtons();
    mSelection = -1;
    sFileSelectLayoutMgr->closeCursor();
}

void FileSelectB::enterDeleteDecide()
{
    mHeadLineLabel.mStringTop = sHeadLineDeletingLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_DeleteDecide);
}

void FileSelectB::enterDeleteFinish()
{
    mHeadLineLabel.mStringTop = sHeadLineDeleteFinishLabel.mStringTop;
    s8 state = mHeadLineStateMachine.mState;
    if (state == 0) {
        mHeadLineStateMachine.change(1);
    } else if (state == 2) {
        enterHeadLineIn();
    }
    s32 selectedFile = mSelectedFile;
    mFiles[safeIndex(selectedFile, 3)]->mStateMachine.change(FileSelectBtn::cState_DeleteFinish);
    FileSelectBButton* buttons = mButtons[0];
    if ((u8)buttons->mState == 0 && (u8)buttons->mNextState == 0) buttons->mNextState = 1;
    selectButton(0, false);
}

void FileSelectB::enterHeadLineWait()
{

}

void FileSelectBtn::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (!events) return;
    events->update(true, (f32)(u32)timer);
}

void FileSelectBtn::startWait()
{
    LayoutWidget::startWait();
}

FileSelectBtn::FileSelectBtn(u8 file)
{
    mStateMachine.mOwner = NULL;
    mAnim.mMode = 0;
    mAnim.mIndex = -1;
    mAnim.mFrame = 0.0f;
    mAnim.mLayout = NULL;
    mFile = 0;
    mFileState = NULL;
    mNeedsUpdate = false;
    init(sFileSelectBtnName, NULL);
    AnimLayout* layout = mLayout;
    mFlags &= ~2;
    layout->createTracks(0xE);
    layout->addTrack(0, "Out", NULL);
    layout->addTrack(1, "In", NULL);
    layout->addTrack(2, "TouchOn", NULL);
    layout->addTrack(3, "KeyOn", NULL);
    layout->addTrack(4, "Decide", NULL);
    layout->addTrack(5, "CopyMaster", NULL);
    layout->addTrack(6, "CopyCancel", NULL);
    layout->addTrack(7, "Cancel", NULL);
    layout->addTrack(8, "DeleteDecide", NULL);
    layout->addTrack(9, "TouchOn_01", NULL);
    layout->addTrack(0xA, "KeyOn_01", NULL);
    layout->addTrack(0xB, "Decide_01", NULL);
    layout->addTrack(0xC, "CopyFinish", NULL);
    layout->addTrack(0xD, "SetBtn", NULL);
    mInLayout = layout;
    mInAnim = 1;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    void* fileState = operator new(0x15C);
    void* p2 = fileState;
    if (p2) {
        new (p2) FileStateOne(layout, "L_FileStateOne_00");
        fileState = p2;
    }
    mFileState = (FileStateOne*)fileState;
    addChild((LayoutWidget*)fileState);
    TouchArea* newTouchArea = new TouchArea();
    mTouchArea = newTouchArea;
    (newTouchArea)->connect(this, layout);
    TouchArea* touchArea2 = mTouchArea;
    touchArea2->mFlags &= ~64;
    mFile = file;
    mStateMachine.initialize(this, 17);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &FileSelectBtn::enterWait, &FileSelectBtn::executeWait, NULL);
    mStateMachine.registerState(cState_KeyOn, "cState_KeyOn", &FileSelectBtn::enterKeyOn, &FileSelectBtn::executeKeyOn, NULL);
    mStateMachine.registerState(cState_Decide, "cState_Decide", &FileSelectBtn::enterDecide, &FileSelectBtn::executeDecide, NULL);
    mStateMachine.registerState(cState_Selected, "cState_Selected", &FileSelectBtn::enterSelected, &FileSelectBtn::executeSelected, NULL);
    mStateMachine.registerState(cState_Cancel, "cState_Cancel", &FileSelectBtn::enterCancel, &FileSelectBtn::executeCancel, NULL);
    mStateMachine.registerState(cState_DeleteDecide, "cState_DeleteDecide", &FileSelectBtn::enterDeleteDecide, &FileSelectBtn::executeDeleteDecide, NULL);
    mStateMachine.registerState(cState_DeleteFinish, "cState_DeleteFinish", &FileSelectBtn::enterDeleteFinish, &FileSelectBtn::executeDeleteFinish, NULL);
    mStateMachine.registerState(cState_DeleteToWait, "cState_DeleteToWait", &FileSelectBtn::enterDeleteToWait, &FileSelectBtn::executeDeleteToWait, NULL);
    mStateMachine.registerState(cState_CopyMaster, "cState_CopyMaster", &FileSelectBtn::enterCopyMaster, &FileSelectBtn::executeCopyMaster, NULL);
    mStateMachine.registerState(cState_CopyCancel, "cState_CopyCancel", &FileSelectBtn::enterCopyCancel, &FileSelectBtn::executeCopyCancel, NULL);
    mStateMachine.registerState(cState_CopyChoice, "cState_CopyChoice", &FileSelectBtn::enterCopyChoice, &FileSelectBtn::executeCopyChoice, NULL);
    mStateMachine.registerState(cState_KeyOnCopy, "cState_KeyOnCopy", &FileSelectBtn::enterKeyOnCopy, &FileSelectBtn::executeKeyOnCopy, NULL);
    mStateMachine.registerState(cState_CopyChoiced, "cState_CopyChoiced", &FileSelectBtn::enterCopyChoiced, &FileSelectBtn::executeCopyChoiced, NULL);
    mStateMachine.registerState(cState_CopyDest, "cState_CopyDest", &FileSelectBtn::enterCopyDest, &FileSelectBtn::executeCopyDest, NULL);
    mStateMachine.registerState(cState_CopyDecide, "cState_CopyDecide", &FileSelectBtn::enterCopyDecide, &FileSelectBtn::executeCopyDecide, NULL);
    mStateMachine.registerState(cState_CopyFinish, "cState_CopyFinish", &FileSelectBtn::enterCopyFinish, &FileSelectBtn::executeCopyFinish, NULL);
    mStateMachine.registerState(cState_CopyToWait, "cState_CopyToWait", &FileSelectBtn::enterCopyToWait, &FileSelectBtn::executeCopyToWait, NULL);
    mStateMachine.change(cState_Wait);
}

void FileSelectBtn::startIn()
{
    s32 v;
    s32 v2;
    WidgetGroup::startIn();
    mFileState->setFile(mFile, v, v2);
}

// The code that looks at a2 and a3 only passes on what happened to be in the registers.
void FileStateOne::setFile(s32 file, s32 a2, s32 a3)
{
    s32 heartName[7];
    s32 player[108];
    s32 playerName[3];
    LayoutAnim* layoutAnim;
    f32 quarters;
    LayoutAnim* layoutAnim2;
    mLayout->play(mNumberAnim.mIndex, 0.0f, 0.0f);
    AnimLayout* layout = mLayout;
    s16 index = mNumberAnim.mIndex;
    f32 stateFrame = 0.0f;
    AnimLayoutTrack* tracks = layout->mTracks;
    if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
    tracks->mFrame = (f32)file;
    tracks->mTransform->mFrame = (f32)file;
    bool isNew = sSaveMgr->mSaveData.mFiles[file].isNew();
    if (!isNew || !sSaveMgr->mSaveData.mFiles[file].mPlayerInfo.isNameEmpty()) {
        memcpy(player, &sSaveMgr->mSaveData.mFiles[file].mPlayer, 0x1A0);
        u8 life = field<u8>(player, 0x0);
        s32 heartNum = field<u8>(player, 0x1) >> 2;
        field<s32>(heartName, 0x4) = (s32)heartName + 0xC;
        field<s32>(heartName, 0x8) = 16;
        stateFrame = (u32)heartNum <= 0xA ? 1.0f : 2.0f;
        field<u8>(heartName, 0x1B) = 0;
        field<u8>(heartName, 0xC) = 0;
        field<s32>(heartName, 0x0) = (s32)data_006F5B94;
        for (s32 heart = 0; heart < 0x14; heart++) {
            ((sead::BufferedSafeString*)heartName)->format("P_Heart_%02d", heart);
            AnimLayout* layout2 = mLayout;
            if (heartNum <= heart) {
                nw::lyt::Pane* pane = layout2->findPane(*(sead::SafeString*)heartName);
                if (pane->mAlpha != 0) {
                    pane->mAlpha = 0;
                    layout2->mFlags |= 2;
                }
                layoutAnim = &mHeartAnims[0];
                if ((u32)heart >= 0x14) goto L73;
            } else {
                nw::lyt::Pane* pane2 = layout2->findPane(*(sead::SafeString*)heartName);
                if (pane2->mAlpha != 0xFF) {
                    pane2->mAlpha = 0xFF;
                    layout2->mFlags |= 2;
                }
                if (life > heart << 2) {
                    if ((heart << 2) + 1 != life) {
                        if ((heart << 2) + 2 != life) {
                            if ((heart << 2) + 3 != life) {
                                quarters = 4.0f;
                                layoutAnim2 = &mHeartAnims[safeIndex(heart, 0x14)];
                            } else {
                                quarters = 3.0f;
                                layoutAnim2 = &mHeartAnims[safeIndex(heart, 0x14)];
                            }
                        } else {
                            quarters = 2.0f;
                            layoutAnim2 = &mHeartAnims[safeIndex(heart, 0x14)];
                        }
                    } else {
                        quarters = 1.0f;
                        layoutAnim2 = &mHeartAnims[safeIndex(heart, 0x14)];
                    }
                    layoutAnim2->setFrame(quarters);
                    goto L8B;
                }
                layoutAnim = &mHeartAnims[0];
                if ((u32)heart >= 0x14) goto L73;
            }
            layoutAnim = &layoutAnim[heart];
        L73:;
            layoutAnim->setFrame(0.0f);
        L8B:;
        }
        SaveMgr* sSaveMgr2 = sSaveMgr;
        field<s32>(((sead::WSafeString*)playerName), 0x0) = (s32)data_006F599C;
        ((sead::WSafeString*)playerName)->mStringTop = &sSaveMgr2->mSaveData.mFiles[file].mPlayerInfo.mName[0];
        setName(((sead::WSafeString*)playerName));
        bool isHardMode = sSaveMgr->mSaveData.mFiles[file].mPlayerInfo.mIsHardMode;
        mHardModeAnim.mMode = 0;
        if (!isHardMode) {
            mHardModeAnim.showFirstFrame();
            mIsHardMode = false;
        } else {
            mHardModeAnim.showLastFrame();
            mIsHardMode = true;
        }
    } else {
        setNewFile();
    }
    mLayout->play(mStateAnim.mIndex, 0.0f, 0.0f);
    AnimLayout* layout3 = mLayout;
    s16 index2 = mStateAnim.mIndex;
    AnimLayoutTrack* tracks2 = layout3->mTracks;
    if ((u32)layout3->mTrackNum > (u32)index2) tracks2 = &tracks2[index2];
    tracks2->mFrame = stateFrame;
    tracks2->mTransform->mFrame = stateFrame;
}

void FileStateOne::setName(sead::WSafeString* name)
{
    nw::lyt::Pane* pane = mLayout->findPane(sUserNamePaneName);
    if (pane) {
        s32 type = pane->getRuntimeTypeInfo();
        while ((u32)type != (u32)(s32)&sGameTextBoxTypeInfo) {
            type = field<s32>(type, 0x0);
            if (type == 0) return;
        }
        if (pane) {
            s32 length = name->calcLength();
            const char16* string = name->cstr();
            vcall<void>(pane, 0x60, (s32)string, 0, (u16)length);
        }
    }
}

void FileStateOne::setNewFile()
{
    MessageInfo info;
    info.mIndex = -1;
    info.mText = NULL;
    info.mFile = NULL;
    info.mSize = 0;
    if (sMessageMgr->getMessage(&info, sFileSelectBName, sNewFileLabel)) {
        sead::WFixedSafeString<32> text;
        info.copyText(&text);
        setName(&text);
    }
}

bool SaveMgr::copyFile(s32 to, s32 from)
{
    if (!mThread || !mIsMounted || (u32)mState > 1) return false;
    mSaveData.copyFile(to, from);
    mFileNum = to;
    mFile = &mSaveData.mFiles[to];
    sead::BitFlag32* fileFlags = &mSaveData.mFileFlags[to];
    fileFlags->mBits |= 7;
    mState = cSaveState_Save;
    mKeepsLastFile = true;
    return true;
}

bool FileSelectLayoutMgr::isCursorShown()
{
    SelectFrame* cursor = mCursor;
    if (cursor) cursor = (SelectFrame*)(((u8)cursor->mState != 0 || (u8)cursor->mNextState != 0 ? 0 : 1) ^ 1);
    return (s32)cursor;
}

bool FileSelectLayoutMgr::isKeyBoardGuideClosed()
{
    KeyBoardGuide* keyBoardGuide = mKeyBoardGuide;
    return keyBoardGuide && ((u8)keyBoardGuide->mState != 0 || (u8)keyBoardGuide->mNextState != 0) ? 0 : 1;
}

bool FileSelectLayoutMgr::isKeyBoardGuideOpen()
{
    KeyBoardGuide* keyBoardGuide = mKeyBoardGuide;
    if (keyBoardGuide) keyBoardGuide = (u8)keyBoardGuide->mState != 3 || (u8)keyBoardGuide->mNextState != 3 ? NULL : (KeyBoardGuide*)1;
    return (s32)keyBoardGuide;
}
