#include "Menu/SRCMedalWindowParts.hpp"

#include "Actor/ActorFactories8.hpp"
#include "Actor/EventPlayer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutTextSearcher.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/SRCRecordCompleteWindow.hpp"
#include "Library/BitFlagUtil.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCMedalWindow.hpp"
#include "Menu/SRCRecordList.hpp"
#include "Menu/SRCRecordPanel.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/GameAudioPlayerParts.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "Types.hpp"

extern u8 data_006F7E4C[];

void LayoutMgr::sortWindows()
{
    sortPtrArray((sead::PtrArrayImpl*)&mWindows, (void*)&compareWindowPriority);
}

// Puts the medal into the middle of the list.
void SRCRecordList::scrollTo(s32 medal)
{
    s32 first = medal - 2;
    if (first < -1) {
        first = -1;
    } else if (first > 0x2E) {
        first = 0x2E;
    }
    mTargetFirstMedal = first;
}

void SRCRecordList::countUp()
{
    s32 v = mMedalNum + 1;
    mMedalNum = v;
    showMedalNum(v);
    mCountAnim.play(1.0f);
}

// Goes through the panels and does nothing with them.
SRCRecordPanel* func_003A0990(SRCRecordList* a0)
{
    SRCRecordPanel* sRCRecordPanel;
    for (s32 i = 0; i != 6; i++) {
        sRCRecordPanel = &a0->mPanels[i];
    }
    return sRCRecordPanel;
}

void SRCRecordList::turnMedal(s32 medal)
{
    s32 firstMedal = mFirstMedal;
    if (firstMedal < medal && firstMedal + 3 >= medal) {
        SRCRecordPanel* panel = &mPanels[safeIndex(medal - firstMedal, 6)];
        mTurnedPanel = panel;
        panel->open();
        if ((u32)medal < 0x32) mMedals[(medal >> 5)] = mMedals[(medal >> 5)] | lsl(1, medal & 0x1F);
        AnimLayout* countLayout = mCountLayout;
        if (mMedalNum < 0x32) {
            mCountAnim.mLayout = countLayout;
            mCountAnim.mIndex = 0;
            mCountAnim.mMode = 0;
            return;
        }
        mCountAnim.mLayout = countLayout;
        mCountAnim.mIndex = 1;
        mCountAnim.mMode = 0;
    }
}

void SRCMedalWindow::updateWait()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (!events) return;
    events->update(true, (f32)(u32)v3);
}

void SRCMedalWindow::startWait()
{
    LayoutWidget::startWait();
    mStateMachine.change(cState_MoveWait);
}

void SRCMedalWindow::startIn()
{
    mCountWindow.mNextState = 1;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 widget = (s32)((u8*)next + -widgetsOffset);
        if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        field<u8>(widget, 0xE) = 1;
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    InOutWidget::startIn();
    mMedal = -1;
    mCountWindow.mPriority = 1;
    sLayoutMgr->sortWindows();
    sLayoutMgr->showCapture(true);
}

void SRCMedalWindow::executeChange()
{
    if ((s32)mStateMachine.mTimer == 0x24) {
        mList->countUp();
        playSE(sead::SafeString("SE_S_CROSS_RECORD_MEDAL"), NULL);
    }
    if (mList->isTurnDone() && (s32)mStateMachine.mTimer >= 0x78) {
        if (mList->mMedalNum < 0x32) {
            mStateMachine.change(cState_MoveWait);
            return;
        }
        mStateMachine.change(cState_Complete);
    }
}

void SRCMedalWindow::startOut()
{
    mCountWindow.requestOut();
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        LayoutWidget* layoutWidget = (LayoutWidget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)layoutWidget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        layoutWidget->requestOut();
        next = (sead::ListNode*)field<s32>(layoutWidget, widgetsOffset + 0x4);
    }
    InOutWidget::startOut();
    sLayoutMgr->hideCapture();
}

void SRCMedalWindow::executeComplete()
{
    SRCRecordCompleteWindow* completeWindow = mCompleteWindow;
    if ((u8)completeWindow->mState != 0 || (u8)completeWindow->mNextState != 0) return;
    requestOut();
}

void SRCMedalWindow::executeMoveWait()
{
    if (mList->mScrollAnim.isDone()) {
        mList->finishScroll();
        if (mMedal == -1) {
            if (mList->mMedalNum < 0x32) {
                requestOut();
                return;
            }
            mStateMachine.change(cState_Complete);
            return;
        }
        mStateMachine.change(cState_Stay);
    }
}

void SRCMedalWindow::enterChange()
{
    mList->turnMedal(mMedal);
    playSE(sead::SafeString("SE_S_CROSS_RECORD_CHANGE"), NULL);
}

// Opens only when there is a new medal.
void SRCMedalWindow::open(u32* medals, u32* newMedals)
{
    s32 newNum = 0;
    s32 index = newNum;
    do {
        s32 num = sead::BitFlagUtil::countOnBit(newMedals[index]);
        index++;
        newNum += num;
    } while ((u32)index < 2);
    if (newNum != 0) {
        mList->setMedals(medals);
        if (newMedals != mNewMedals) {
            memcpy((void*)mNewMedals, newMedals, 8);
            mNewMedals[1] &= 0x3FFFF;
        }
        mNextState = 1;
    }
}

void SRCMedalWindow::enterComplete()
{
    mCompleteWindow->mNextState = 1;
    func_003A0990(mList);
    mCountWindow.mPriority = 128;
    sLayoutMgr->sortWindows();
    sSoundMgr->interruptBgm("SE_S_CROSS_COMPLETE");
}

void SRCMedalWindow::enterMoveWait()
{
    s32 i = mMedal + 1;
    while (i < 0x32) {
        if ((s32)(mNewMedals[(i >> 5)] & lsl(1, i & 0x1F)) != 0) goto L10;
        i++;
    }
    i = -1;
L10:;
    mMedal = i;
    if (i == -1) return;
    mList->scrollTo(i);
}

void SRCMedalWindow::executeStay()
{
    if ((s32)mStateMachine.mTimer < 0x1E && mMedal != 0) return;
    mStateMachine.change(cState_Change);
}

SRCMedalWindow::SRCMedalWindow()
    : LayoutWindow(0), mCountWindow(0)
{
    s32 b30[3];
    mStateMachine.mOwner = NULL;
    mList = NULL;
    mCompleteWindow = new SRCRecordCompleteWindow();
    mNewMedals[0] = 0;
    mMedal = -1;
    mNewMedals[1] = 0;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_MoveWait, "cState_MoveWait", &SRCMedalWindow::enterMoveWait, &SRCMedalWindow::executeMoveWait, NULL);
    mStateMachine.registerState(cState_Change, "cState_Change", &SRCMedalWindow::enterChange, &SRCMedalWindow::executeChange, NULL);
    mStateMachine.registerState(cState_Stay, "cState_Stay", NULL, &SRCMedalWindow::executeStay, NULL);
    mStateMachine.registerState(cState_Complete, "cState_Complete", &SRCMedalWindow::enterComplete, &SRCMedalWindow::executeComplete, NULL);
    mCountWindow.init(sSRCRecordListIndexLayoutName, NULL);
    AnimLayout* layout = mCountWindow.mLayout;
    field<s32>(b30, 0x4) = (s32)data_006F7E4C;
    init(sSRCRecordListLayoutName, (LayoutTextSearcher*)((s32)b30 + 4));
    AnimLayout* layout2 = mLayout;
    layout->createTracks(5);
    layout2->createTracks(4);
    for (s32 i = 0; i < 2; i++) {
        sead::SafeString* safeString = &sSRCRecordListTAnimNames[i];
        layout->addTrack(i + 3, *safeString, NULL);
        layout2->addTrack(i + 2, *safeString, NULL);
    }
    mInLayout = layout2;
    mInAnim = 2;
    mInMode = 0;
    mOutLayout = layout2;
    mOutAnim = 3;
    mOutMode = 0;
    mCountWindow.mInLayout = layout;
    mCountWindow.mInAnim = 3;
    mCountWindow.mInMode = 0;
    ((LayoutAnim*)&mCountWindow.mInMode)->showFirstFrame();
    mCountWindow.mOutLayout = layout;
    mCountWindow.mOutAnim = 4;
    mCountWindow.mOutMode = 0;
    SRCRecordList* p2 = new SRCRecordList(layout, layout2, this);
    mList = p2;
    field<f32>(p2, 0x3A0) = 2.0f;
    nw::lyt::Pane* pane = layout->findPane("W_Close_00");
    if (pane) pane->mFlags &= 0xFE;
    nw::lyt::Pane* pane2 = layout->findPane("L_ArrowT_00");
    if (pane2) pane2->mFlags &= 0xFE;
    nw::lyt::Pane* pane3 = layout->findPane("L_ArrowB_00");
    if (pane3) pane3->mFlags &= 0xFE;
    addToDrawList(2);
    mCountWindow.addToDrawList(2);
}

void SRCRecordPanel::open()
{
    if ((u8)mStateMachine.mState != 0) return;
    mStateMachine.change(1);
}

bool SRCRecordList::isTurnDone()
{
    s32 v2;
    SRCRecordPanel* turnedPanel = mTurnedPanel;
    if ((turnedPanel || turnedPanel->isFinished()) && !mCountAnim.isPlaying()) {
        v2 = 1;
    } else {
        v2 = 0;
    }
    return v2;
}

bool SRCRecordPanel::isFinished()
{
    return (u8)mStateMachine.mState == 2 ? 1 : 0;
}
