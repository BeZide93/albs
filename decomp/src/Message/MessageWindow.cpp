#include "Message/MessageWindow.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/ArrowIcon.hpp"
#include "Layout/AutoScaleTextBox.hpp"
#include "Layout/FileFormatLayoutMgr.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/LayoutPane.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/ItemIconLevels.hpp"
#include "Menu/WindowFocusCheck.hpp"
#include "Message/KenjaKind.hpp"
#include "Message/MessageWindowSystem.hpp"
#include "Message/MessageWriter.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void MessageWindow::update()
{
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

void MessageWindow::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void MessageWindow::startWait()
{
    LayoutWidget::startWait();
    addFocusWindow(sWindowFocusMgr, this);
}

void MessageWindow::startIn()
{
    InOutWidget::startIn();
    mStateMachine.change(cState_cBaseState_RunMsg);
}

void MessageWindow::executecBaseState_EndMsg()
{

}

void MessageWindow::executecBaseState_RunMsg()
{
    if ((s16)mPageWaitFrames <= (s32)mStateMachine.mTimer && !sFaderMgr->isFading()) {
        if (!mText.mWriter->isWaitingForNext()) {
            MessageWriter* writer = mText.mWriter;
            if ((!writer->mIsDone || writer->mAutoPageTimer != 0) && mText.mPane && writer->mIsStarted) goto L30;
        }
        MessageWriter* writer2 = mText.mWriter;
        if (!writer2->mIsDone || writer2->mAutoPageTimer != 0 || (u16)writer2->mChoiceNum < 2) {
            mStateMachine.change(cState_cBaseState_WaitNext);
        } else {
            mStateMachine.change(cState_cBaseState_WaitChoice);
        }
    }
L30:;
    if (isSkipPressed()) mText.mWriter->finishPage();
    nw::lyt::Pane* pane = mText.mPane;
    if (!pane) return;
    s32 v10 = mText.mWriter->getShownLetterNum();
    MessageWriter* writer3 = mText.mWriter;
    writer3->mDrawnLineNum = 0;
    writer3->mDrawnPauseNum = 0;
    vcall<void>(pane, 0x60, (s32)mText.mWriter->mText, 0, v10);
    mText.mWriter->update();
}

void MessageWindow::onReset()
{

}

void MessageWindow::startOut()
{
    InOutWidget::startOut();
    ArrowIcon* arrowIcon = mArrowIcon;
    if (!arrowIcon) return;
    arrowIcon->requestClose();
}

void MessageWindow::startSaveIcon(u8 loopNum)
{

}

void MessageWindow::setPositionKind(u8 kind)
{

}

void MessageWindow::executecBaseState_Invalid()
{

}

void MessageWindow::endSaveIcon()
{

}

void MessageWindow::executecBaseState_WaitNext()
{
    ArrowIcon* arrowIcon = mArrowIcon;
    if (!arrowIcon || ((u8)arrowIcon->mState == 0 && (u8)arrowIcon->mNextState == 0)) {
        MessageWriter* writer = mText.mWriter;
        if (writer->mIsDone && writer->mAutoPageTimer == 0) {
            mStateMachine.change(cState_cBaseState_EndMsg);
            return;
        }
        mHasBigText = writer->startPage();
        mStateMachine.change(cState_cBaseState_RunMsg);
    }
}

void MessageWindow::shake()
{

}

void MessageWindow::onChoiceStart()
{

}

void MessageWindow::entercBaseState_Reset()
{
    onReset();
}

void MessageWindow::onChoiceChange(s32 previous)
{

}

void FileFormatLayoutMgr::clearChoice()
{
    mWindow->clearChoice();
}

void MessageWindow::exitcBaseState_RunMsg(s32 next)
{
    onPageEnd();
}

void MessageWindow::entercBaseState_EndMsg()
{
    if (!mClosesAtEnd) return;
    requestOut();
}

void MessageWindow::entercBaseState_RunMsg()
{
    onPageStart();
    if (mWritesAtOnce) {
        mText.mWriter->finishPage();
        nw::lyt::Pane* pane = mText.mPane;
        if (pane) {
            s32 v5 = mText.mWriter->getShownLetterNum();
            MessageWriter* writer = mText.mWriter;
            writer->mDrawnLineNum = 0;
            writer->mDrawnPauseNum = 0;
            vcall<void>(pane, 0x60, (s32)mText.mWriter->mText, 0, v5);
            mText.mWriter->update();
        }
    }
    if (!mText.mWriter->mShakesWindow) return;
    shake();
}

void MessageWindow::executecBaseState_WaitChoice()
{
    s32 v14;
    bool v5;
    bool v = isChoiceReady();
    if (v) {
        if (mChoice < 0 || !isChoiceDecided()) {
            bool v3 = isChoiceDeciding();
            if (!v3 && hasWindowFocus(sWindowFocusMgr, this)) {
                s8 choice = mChoice;
                if (choice >= 0) {
                    u8 padIndex2 = mPadIndex;
                    u32 padTrig = sPadMgr->mPads[padIndex2].mBase.mPadTrig;
                    if ((s32)(padTrig & 1) != 0) goto L74;
                    if ((s32)(padTrig & 2) == 0) {
                        bool v7 = isUpPressed();
                        if (!v7) {
                            bool v9 = isDownPressed();
                            if (!v9) goto L74;
                            s32 v11 = (s8)((u8)mChoice + 1);
                            u8 v12 = mChoiceNum;
                            mChoice = v11;
                            if (v11 < v12) goto L74;
                            goto L73;
                        }
                        s32 choice2 = mChoice;
                        s32 v13 = choice2;
                        if (v13 <= 0) choice2 = mChoiceNum;
                        v14 = choice2 - 1;
                        if (v13 > 0) {
                            mChoice = v14;
                            goto L74;
                        }
                    } else {
                        MessageWriter* writer = mText.mWriter;
                        u8 choiceNum = mChoiceNum;
                        void* p = (u32)writer->mChoices.mPtrNum > (u32)(choiceNum - 1) ? writer->mChoices.mPtrs[choiceNum - 1] : NULL;
                        if (field<u8>(p, 0x2E) == 0 || field<u8>(p, 0x40) != 0) goto L74;
                        v14 = choiceNum - 1;
                    }
                    mChoice = v14;
                    goto L74;
                }
                v5 = isDownPressed();
                if (!v5 && !isUpPressed()) {
                    u8 padIndex = mPadIndex;
                    if ((s32)(sPadMgr->mPads[padIndex].mBase.mPadTrig & 3) == 0) goto L74;
                }
            L73:;
                mChoice = 0;
            L74:;
                if (mChoice != choice) onChoiceChange(choice);
            }
        } else {
            mStateMachine.change(cState_cBaseState_EndMsg);
        }
    }
}

void MessageWindow::entercBaseState_Invalid()
{

}

void MessageWindow::entercBaseState_WaitNext()
{
    ArrowIcon* arrowIcon = mArrowIcon;
    if (arrowIcon && mText.mWriter->mAutoPageFrames == 0) arrowIcon->mNextState = 1;
}

void MessageWindow::entercBaseState_WaitChoice()
{
    mChoiceNum = (u8)mText.mWriter->mChoiceNum;
    mChoice = 0xFF;
    onChoiceStart();
}

void MessageWindow::onPageEnd()
{

}

void MessageWindow::setNameByLabel(const sead::SafeString& label)
{

}

// Goes on with another message if this one is at its end.
void MessageWindow::setNextMessage(MessageInfo* message)
{
    if ((u8)mStateMachine.mState == cState_cBaseState_EndMsg) {
        mHasBigText = mText.mWriter->start(message);
        if (!isChoiceShown()) {
            mStateMachine.change(cState_cBaseState_RunMsg);
            return;
        }
        mStateMachine.change(cState_cBaseState_Reset);
    }
}

void MessageWindow::setMessage(MessageInfo* message)
{
    mHasBigText = mText.mWriter->start(message);
}

void MessageWindow::setKenja(KenjaKind kenja)
{

}

void MessageWindow::onPageStart()
{

}

void MessageWindow::onHidden()
{
    ArrowIcon* arrowIcon = mArrowIcon;
    if (arrowIcon) {
        arrowIcon->requestClose();
        mArrowIcon->skipOut();
    }
    mPositionKind = 0;
    mStateMachine.change(cState_cBaseState_Invalid);
    removeFocusWindow(sWindowFocusMgr, this);
    InOutWidget::onHidden();
}

MessageWindow::MessageWindow(const sead::SafeString& layoutName, const sead::SafeString& textPaneName, const sead::SafeString& arrowIconName)
    : LayoutWindow(1),
      mPositionKind(0),
      mChoiceNum(0),
      mChoice(-1),
      mLayoutName(layoutName),
      mArrowIcon(NULL),
      mPageWaitFrames(30),
      mWritesAtOnce(false),
      mClosesAtEnd(false)
{
    sAreTextCommandsDynamic = true;
    init(mLayoutName, NULL);

    AnimLayout* layout = mLayout;
    nw::lyt::Pane* pane = layout->findPane(textPaneName);
    GameTextBox* textBox = NULL;
    if (pane != NULL) {
        for (s32 typeInfo = pane->getRuntimeTypeInfo(); typeInfo != 0; typeInfo = *(s32*)typeInfo) {
            if (typeInfo == (s32)&sTextBoxTypeInfo) {
                textBox = (GameTextBox*)pane;
                break;
            }
        }
    }
    mText.setTextBox(textBox);

    if (arrowIconName.mStringTop[0] != '\0') {
        mArrowIcon = new ArrowIcon(layout, arrowIconName);
        mArrowIcon->setTouchButtons(3);
        addWidget(mArrowIcon);
    }

    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_cBaseState_Invalid, "cBaseState_Invalid", &MessageWindow::entercBaseState_Invalid, &MessageWindow::executecBaseState_Invalid, NULL);
    mStateMachine.registerState(cState_cBaseState_RunMsg, "cBaseState_RunMsg", &MessageWindow::entercBaseState_RunMsg, &MessageWindow::executecBaseState_RunMsg, &MessageWindow::exitcBaseState_RunMsg);
    mStateMachine.registerState(cState_cBaseState_WaitNext, "cBaseState_WaitNext", &MessageWindow::entercBaseState_WaitNext, &MessageWindow::executecBaseState_WaitNext, NULL);
    mStateMachine.registerState(cState_cBaseState_WaitChoice, "cBaseState_WaitChoice", &MessageWindow::entercBaseState_WaitChoice, &MessageWindow::executecBaseState_WaitChoice, NULL);
    mStateMachine.registerState(cState_cBaseState_EndMsg, "cBaseState_EndMsg", &MessageWindow::entercBaseState_EndMsg, &MessageWindow::executecBaseState_EndMsg, NULL);
    mStateMachine.registerState(cState_cBaseState_Reset, "cBaseState_Reset", &MessageWindow::entercBaseState_Reset, &MessageWindow::executecBaseState_Reset, NULL);
    mStateMachine.change(cState_cBaseState_Invalid);
    sAreTextCommandsDynamic = false;
}

MessageWindow::~MessageWindow()
{

}

bool MessageWindow::isReady()
{
    return true;
}

// The rest of the page is written at once then.
bool MessageWindow::isSkipPressed()
{
    return false;
}

bool MessageWindow::isChoiceShown()
{
    return false;
}

bool MessageWindow::isChoiceDeciding()
{
    return true;
}

bool MessageWindow::isSaveIconShown()
{
    return false;
}

bool MessageWindow::isChoiceDecided()
{
    return true;
}

bool MessageWindow::isDownPressed()
{
    u8 padIndex = mPadIndex;
    s32 v = sPadMgr->mPads[padIndex].mBase.mPadTrig & 0x220000;
    if (v != 0) v = 1;
    return v;
}

bool MessageWindow::isChoiceReady()
{
    return true;
}

bool MessageWindow::isUpPressed()
{
    u8 padIndex = mPadIndex;
    s32 v = sPadMgr->mPads[padIndex].mBase.mPadTrig & 0x110000;
    if (v != 0) v = 1;
    return v;
}
