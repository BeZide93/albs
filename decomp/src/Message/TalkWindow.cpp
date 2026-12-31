#include "Message/TalkWindow.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Cutscene/DemoMgr.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Layout/AnimLayoutTrack.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/TextBox.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Layout/ToggleButton.hpp"
#include "Library/Applet.hpp"
#include "Library/BufferedSafeString.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/WideBufferedSafeString.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCSignBoardParts.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Message/GameTagProcessor.hpp"
#include "Message/MessageText.hpp"
#include "Message/MessageWindow.hpp"
#include "Message/MessageWriter.hpp"
#include "Message/TalkButton.hpp"
#include "Message/TalkWindowTypes.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern const char* sTalkWindowLayoutNames[10];

void func_0012F080(S_0012F080* a0, f32 f0, f32 f1)
{
    a0->unk104 = f0;
    a0->unk108 = f1;
}

void TalkButton::selectAtOnce()
{
    mStateMachine.change(cState_ToSelected);
    mAnim.finish();
}

// Jumps to where the animation would end.
void LayoutAnim::finish()
{
    AnimLayoutTrack* r3;
    AnimLayout* layout = mLayout;
    if (layout) {
        s16 index = mIndex;
        if (index >= 0) {
            AnimLayoutTrack* trackNum = (AnimLayoutTrack*)layout->mTrackNum;
            if (mMode == 2) {
                AnimLayoutTrack* tracks = layout->mTracks;
                if ((u32)(s32)trackNum > (u32)index) tracks = &tracks[index];
                tracks->mFrame = 0.0f;
                tracks->mTransform->mFrame = 0.0f;
                return;
            }
            AnimLayoutTrack* animLayoutTrack = trackNum;
            if ((u32)(s32)animLayoutTrack > (u32)index) {
                r3 = layout->mTracks;
            } else {
                trackNum = layout->mTracks;
            }
            AnimLayoutTrack* tracks2 = layout->mTracks;
            if ((u32)(s32)animLayoutTrack > (u32)index) {
                trackNum = &r3[index];
                tracks2 = &tracks2[index];
            }
            f32 endFrame = trackNum->mEndFrame;
            tracks2->mFrame = endFrame;
            tracks2->mTransform->mFrame = endFrame;
        }
    }
}

void TalkButton::reset()
{
    mTouchArea->reset();
    TouchArea* touchArea = mTouchArea;
    touchArea->mFlags &= ~2;
    mIsEnabled = false;
    mStateMachine.change(cState_ToIdle);
    mAnim.finish();
    mStateMachine.change(cState_Idle);
}

void TalkButton::setText(MessageWriter* writer)
{
    s32 v3;
    GameTextBox* text = mText;
    if (text && writer) {
        text->mGameTagProcessor.mWriter = writer;
        GameTagProcessor* gameTagProcessor = &mText->mGameTagProcessor;
        writer->mTagProcessor = gameTagProcessor;
        gameTagProcessor->mWriter = writer;
        GameTextBox* text2 = mText;
        writer->mDrawnLineNum = 0;
        writer->mDrawnPauseNum = 0;
        text2->setString(writer->mText, 0, writer->mTextSize >> 1);
        if (writer->mIsChoice != 0) {
            v3 = writer->unk40;
            if (v3 == 0) goto L1D;
        }
        v3 = 1;
    L1D:;
        mIsYes = v3;
        mTouchArea->mButtons = v3 != 0 ? 1 : 3;
    }
}

void func_004288B0(MessageText* a0, f32 f0)
{
    nw::lyt::Pane* pane = a0->mPane;
    if (pane) {
        s32 v = field<f32>(pane, 0xC0) != f0 ? 1 : 0;
        field<u8>(pane, 0xF4) = field<u8>(pane, 0xF4) | v << 2;
        if (v != 0) field<f32>(pane, 0xC0) = f0;
    }
}

void func_004288EC(MessageText* a0)
{
    nw::lyt::Pane* pane = a0->mPane;
    if (pane) {
        f32 lineSpace = a0->mLineSpace;
        s32 v = field<f32>(pane, 0xC0) != lineSpace ? 1 : 0;
        field<u8>(pane, 0xF4) = field<u8>(pane, 0xF4) | v << 2;
        if (v != 0) field<f32>(pane, 0xC0) = lineSpace;
    }
}

void func_0042892C(MessageText* a0, f32 f0)
{
    nw::lyt::Pane* pane = a0->mPane;
    if (!pane) return;
    func_0012F080((S_0012F080*)pane, field<f32>(pane, 0x104), f0);
}

void func_00428948(MessageText* a0)
{
    nw::lyt::Pane* pane = a0->mPane;
    if (!pane) return;
    func_0012F080((S_0012F080*)pane, field<f32>(pane, 0x104), a0->unkC);
}

void MessageText::setLetterInterval(u16 interval)
{
    mWriter->mLetterInterval = interval;
}

void TalkWindow::onHidden()
{
    mTalkStateMachine.change(cState_Invalid);
    for (s32 i = 0; i < 4; i++) {
        if ((u32)i < 4) {
        }
    }
    MessageWindow::onHidden();
}

void TalkWindow::updateWait()
{
    MessageWindow::updateWait();
    mTalkStateMachine.execute();
    if ((u16)mActionAnim.mIndex != 2 || mActionAnim.isPlaying()) return;
    mActionAnim.mLayout = mLayout;
    mActionAnim.mIndex = 6;
    mActionAnim.mMode = 0;
    mActionAnim.play(1.0f);
}

void TalkWindow::startWait()
{
    MessageWindow::startWait();
    mActionAnim.mLayout = mLayout;
    mActionAnim.mIndex = 6;
    mActionAnim.mMode = 0;
    mActionAnim.play(1.0f);
}

void TalkWindow::startIn()
{
    MessageWindow::startIn();
    mTalkStateMachine.change(cState_WriteMsg);
    if (!sStageMgr || DemoMgr::isDemoStage()) return;
    sSoundMgr->startTalk(false, 0);
}

void TalkWindow::executeBranch()
{

}

void TalkWindow::executeBtnOut()
{
    LayoutAnim* buttonAnim = mButtonAnim;
    if (buttonAnim && buttonAnim->mLayout) {
        s16 index = buttonAnim->mIndex;
        if (index >= 0) {
            AnimLayout* layout = mLayout;
            AnimLayoutTrack* tracks = layout->mTracks;
            if ((u32)layout->mTrackNum > (u32)index) tracks = &tracks[index];
            if (tracks->mIsPlaying) return;
        }
    }
    for (s32 i = 0; i < 4; i++) {
        if ((u32)i < 4) {
        }
    }
    mTalkStateMachine.change(cState_WriteMsg);
}

bool TalkWindow::isOutDone()
{
    bool v = InOutWidget::isOutDone();
    if (v) {
        LayoutAnim* buttonAnim = mButtonAnim;
        if (buttonAnim && buttonAnim->mLayout) {
            s16 index = buttonAnim->mIndex;
            if (index >= 0) {
                AnimLayout* layout = mLayout;
                AnimLayoutTrack* animLayoutTrack = (u32)layout->mTrackNum > (u32)index ? &layout->mTracks[index] : layout->mTracks;
                if (animLayoutTrack->mIsPlaying) {
                    v = false;
                    return v;
                }
            }
        }
        v = true;
    }
    return v;
}

void TalkWindow::onReset()
{
    mTalkStateMachine.change(cState_BtnOut);
}

void TalkWindow::startOut()
{
    LayoutAnim* buttonAnim = mButtonAnim;
    if (buttonAnim) {
        buttonAnim->mMode = 2;
        mButtonAnim->play(1.0f);
    }
    if (sStageMgr && !DemoMgr::isDemoStage()) sSoundMgr->endTalk_004EC8E8();
    mActionAnim.stop();
    MessageWindow::startOut();
}

// 0 at the bottom, 1 in the middle, 2 at the top.
void TalkWindow::setPositionKind(u8 kind)
{
    nw::lyt::Pane* pane2;
    nw::lyt::Pane* pane = mLayout->findPane("N_Window_00");
    if (pane) {
        if (kind == 0) {
            pane2 = mLayout->findPane("N_PosB_00");
        } else if (kind == 1) {
            pane2 = mLayout->findPane("N_PosC_00");
        } else {
            if (kind != 2) return;
            pane2 = mLayout->findPane("N_PosT_00");
        }
        if (pane2) {
            nw::lyt::Pane* parent = pane->mParent;
            if (parent) parent->removeChild(pane);
            pane2->appendChild(pane);
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
            mPositionKind = kind;
        }
    }
}

void TalkWindow::executeBtnWait()
{
    if ((s32)mTalkStateMachine.mTimer < 0x14) return;
    mTalkStateMachine.change(cState_Branch);
}

void TalkWindow::executeInvalid()
{

}

void TalkWindow::executeWriteMsg()
{

}

void TalkWindow::shake()
{
    mActionAnim.stop();
    mActionAnim.mLayout = mLayout;
    mActionAnim.mIndex = 2;
    mActionAnim.mMode = 0;
    mActionAnim.play(1.0f);
}

void TalkWindow::onChoiceStart()
{
    mTalkStateMachine.change(cState_BtnIn);
}

// Two, three and four buttons have an animation each.
void TalkWindow::enterBtnIn()
{
    LayoutAnim* layoutAnim;
    u8 choiceNum = mChoiceNum;
    if (choiceNum == 2) {
        mButtonAnim = &mButtonAnim2;
        mButtonAnim3.stop();
        mButtonAnim4.stop();
    } else {
        if (choiceNum == 3) {
            mButtonAnim = &mButtonAnim3;
            mButtonAnim2.stop();
            layoutAnim = &mButtonAnim4;
        } else {
            if (choiceNum != 4) {
                mButtonAnim = &mButtonAnim2;
                mChoiceNum = 2;
                goto LE;
            }
            mButtonAnim = &mButtonAnim4;
            mButtonAnim2.stop();
            layoutAnim = &mButtonAnim3;
        }
        layoutAnim->stop();
    }
LE:;
    mButtonAnim->mMode = 0;
    mButtonAnim->play(1.0f);
    s32 choiceNum2 = mChoiceNum;
    s32 i = 0;
    if ((u32)choiceNum2 > 4) choiceNum2 = 4;
    if (choiceNum2 != 0) {
        do {
            MessageWriter* choice = mText.getChoice(i);
            mButtons[i]->setText(choice);
            mButtons[i]->reset();
            i++;
        } while (i != choiceNum2);
    }
    mButtons[0]->selectAtOnce();
    mChoice = 0;
    sSoundMgr->playSE(sead::SafeString("SE_S_TALK_SELECT_START"), NULL);
}

void TalkWindow::onChoiceChange(s32 previous)
{
    if (previous >= 0) mButtons[safeIndex(previous, 4)]->mStateMachine.change(TalkButton::cState_ToIdle);
    s8 choice = mChoice;
    mButtons[safeIndex(choice, 4)]->mStateMachine.change(TalkButton::cState_ToSelected);
    s8 choice2 = mChoice;
    mButtons[safeIndex(choice2, 4)]->playSE(sead::SafeString("SE_S_TALK_SELECT"), NULL);
}

void TalkWindow::enterBranch()
{
    s32 choiceNum = mChoiceNum;
    s32 i = 0;
    if ((u32)choiceNum > 4) choiceNum = 4;
    if (choiceNum != 0) {
        do {
            TalkButton** p = &mButtons[i];
            i++;
            (*p)->mIsEnabled = true;
        } while (i != choiceNum);
    }
}

void TalkWindow::enterBtnOut()
{
    LayoutAnim* buttonAnim = mButtonAnim;
    if (!buttonAnim) return;
    buttonAnim->mMode = 2;
    mButtonAnim->play(1.0f);
}

void TalkWindow::enterBtnWait()
{

}

void TalkWindow::enterInvalid()
{

}

void TalkWindow::enterWriteMsg()
{
    LayoutAnim* buttonAnim = mButtonAnim;
    if (buttonAnim) {
        buttonAnim->stop();
        mButtonAnim = NULL;
    }
}

void TalkWindow::onPageEnd()
{
    removeTouchArea(mTouchArea);
    TouchArea* touchArea = mTouchArea;
    s32 v3 = touchArea->mFlags | 1;
    touchArea->mFlags = v3;
    mTouchArea->mFlags = v3 & ~2;
}

void TalkWindow::setName(s32 message)
{
    nw::ut::Rect rect;
    f32 x;
    if (mNamePane) {
        nw::lyt::Pane* pane = mLayout->findPane("T_Name_00");
        if (pane) {
            s32 runtimeTypeInfo = pane->getRuntimeTypeInfo();
            do {
                if ((u32)runtimeTypeInfo == (u32)(s32)&sGameTextBoxTypeInfo) goto L1C;
                runtimeTypeInfo = field<s32>(runtimeTypeInfo, 0x0);
            } while (runtimeTypeInfo != 0);
        }
        pane = NULL;
    L1C:;
        sead::WFixedSafeString<32> text;
        ((MessageInfo*)message)->copyText(&text);
        s32 v4 = text.calcLength();
        const char16* p = text.cstr();
        vcall<void>(pane, 0x60, (s32)p, 0, (u16)v4);
        f32 y = mNamePane->mSize.y;
        rect = getTextDrawRect((nw::lyt::TextBox*)pane);
        nw::lyt::Pane* namePane = mNamePane;
        namePane->mSize.x = mNamePaneWidth - (pane->mSize.x - (rect.mRight - rect.mLeft));
        namePane->mSize.y = y;
        namePane->mFlags = namePane->mFlags & 0xEF | 16;
        nw::lyt::Pane* namePane2 = mNamePane;
        AnimLayout* layout = mLayout;
        if (namePane2) {
            u8 flags = namePane2->mFlags;
            if ((flags & 1) == 0) {
                namePane2->mFlags = flags & 0xFE | 1;
                layout->mFlags |= 2;
            }
        }
        mText.setPlaysSound(true);
    }
}

void TalkWindow::setNameByLabel(const sead::SafeString& label)
{
    MessageInfo messageInfo;
    messageInfo.mText = NULL;
    messageInfo.mFile = NULL;
    messageInfo.mSize = 0;
    messageInfo.mIndex = -1;
    if (!sMessageMgr->getMessage(&messageInfo, "NPCName", label)) {
        hideName();
        return;
    }
    setName((s32)&messageInfo);
}

void TalkWindow::onPageStart()
{
    TouchArea* touchArea = mTouchArea;
    s32 v = touchArea->mFlags & ~1;
    touchArea->mFlags = v;
    mTouchArea->mFlags = v | 2;
    addTouchArea(mTouchArea);
    mText.setLetterInterval(2);
    if (!mHasBigText) {
        func_00428948(&mText);
        func_004288EC(&mText);
        return;
    }
    func_0042892C(&mText, 0.0f);
    func_004288B0(&mText, 0.0f);
}

void TalkWindow::hideName()
{
    nw::lyt::Pane* namePane = mNamePane;
    if (!namePane) return;
    u8 flags = namePane->mFlags;
    if ((flags & 1) != 0) namePane->mFlags = flags & 0xFE;
    mText.setPlaysSound(false);
}

TalkWindow::TalkWindow(s32 kind)
    : MessageWindow((u32)kind < 10 ? sTalkWindowLayoutNames[kind] : sTalkWindowLayoutNames[0], "T_3lines_00", "L_ArrowIcon_00"),
      mButtonAnim(NULL),
      mNamePane(NULL),
      mNamePaneWidth(0.0f)
{
    AnimLayout* layout = mLayout;
    if (kind == 9) {
        layout->createTracks(9);
    } else if (kind == 4) {
        layout->createTracks(8);
    } else {
        layout->createTracks(7);
    }
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Action", NULL);
    layout->addTrack(3, "InOutBtn2", NULL);
    layout->addTrack(4, "InOutBtn3", NULL);
    layout->addTrack(5, "InOutBtn4", NULL);
    layout->addTrack(6, "Loop", NULL);
    if (kind == 9) {
        layout->addTrack(7, "InSaveIcon", NULL);
        layout->addTrack(8, "LoopSaveIcon", NULL);
    } else if (kind == 4) {
        layout->addTrack(7, "Color", NULL);
    }

    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mButtonAnim2.mLayout = layout;
    mButtonAnim2.mIndex = 3;
    mButtonAnim2.mMode = 0;
    mButtonAnim3.mLayout = layout;
    mButtonAnim3.mIndex = 4;
    mButtonAnim3.mMode = 0;
    mButtonAnim4.mLayout = layout;
    mButtonAnim4.mIndex = 5;
    mButtonAnim4.mMode = 0;

    mTouchArea = new TouchArea();
    mTouchArea->connect(this, layout);
    mTouchArea->mButtons = 0x1B;
    mTouchArea->mFlags |= 1;

    sead::FixedSafeString<16> name;
    for (s32 i = 0; i < 4; i++) {
        name.format("L_Btn_%02d", i);
        mButtons[i] = new TalkButton(mLayout, name.cstr());
        addWidget(mButtons[i]);
        mButtons[i]->mNextState = 1;
    }
    mPageWaitFrames = 0;

    if (kind != 9) {
        mNamePane = mLayout->findPane("W_Name_00");
        if (mNamePane != NULL) mNamePaneWidth = mNamePane->mSize.x;
    }
    mText.setPlaysSound(mNamePane != NULL);

    mTalkStateMachine.initialize(this, 6);
    mTalkStateMachine.registerState(cState_Invalid, "cState_Invalid", &TalkWindow::enterInvalid, &TalkWindow::executeInvalid, NULL);
    mTalkStateMachine.registerState(cState_WriteMsg, "cState_WriteMsg", &TalkWindow::enterWriteMsg, &TalkWindow::executeWriteMsg, NULL);
    mTalkStateMachine.registerState(cState_BtnIn, "cState_BtnIn", &TalkWindow::enterBtnIn, &TalkWindow::executeBtnIn, NULL);
    mTalkStateMachine.registerState(cState_BtnWait, "cState_BtnWait", &TalkWindow::enterBtnWait, &TalkWindow::executeBtnWait, NULL);
    mTalkStateMachine.registerState(cState_Branch, "cState_Branch", &TalkWindow::enterBranch, &TalkWindow::executeBranch, NULL);
    mTalkStateMachine.registerState(cState_BtnOut, "cState_BtnOut", &TalkWindow::enterBtnOut, &TalkWindow::executeBtnOut, NULL);

    nw::lyt::Pane* windowPane = mLayout->findPane("N_Window_00");
    if (windowPane != NULL) {
        windowPane->mTranslate.y = 0.0f;
        windowPane->mFlags |= 0x10;
    }
    TalkWindow::setPositionKind(mPositionKind);
}

TalkWindow::~TalkWindow()
{

}

bool TalkButton::isDeciding()
{
    return mStateMachine.mState >= 4 ? 1 : 0;
}

bool TalkButton::isDecided()
{
    return (u8)mStateMachine.mState == cState_Decided ? 1 : 0;
}

MessageWriter* MessageText::getChoice(s32 index)
{
    MessageWriter* writer = mWriter;
    return (u32)writer->mChoices.mPtrNum > (u32)index ? (MessageWriter*)writer->mChoices.mPtrs[index] : NULL;
}

bool TalkWindow::isReady()
{
    s32 state = (u8)mTalkStateMachine.mState;
    if (state != 1) state = 0;
    return state;
}

bool TalkWindow::isSkipPressed()
{
    s32 v3;
    s32 v2 = isWindowClicked(sWindowFocusMgr, this);
    if (v2 == 0) {
        v3 = mTouchArea->mFlags & 4;
        if (v3 == 0) return v3;
    }
    v3 = 1;
    return v3;
}

bool TalkWindow::isChoiceShown()
{
    s32 buttonAnim = (s32)mButtonAnim;
    if (buttonAnim != 0) buttonAnim = 1;
    return buttonAnim;
}

bool TalkWindow::isChoiceDeciding()
{
    s8 choice = mChoice;
    if (choice < 0) return false;
    return mButtons[safeIndex(choice, 4)]->isDeciding();
}

bool TalkWindow::isChoiceDecided()
{
    s8 choice = mChoice;
    if (choice < 0) return false;
    return mButtons[safeIndex(choice, 4)]->isDecided();
}

bool TalkWindow::isChoiceReady()
{
    s8 state = mTalkStateMachine.mState;
    return state == 3 || state == 4 ? 1 : 0;
}
