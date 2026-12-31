#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/ArrowButton.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Menu/SRCRecordList.hpp"
#include "Menu/SRCRecordListWindow.hpp"
#include "Menu/SRCRecordTextSearcher.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "Types.hpp"

extern u8 data_006A5804[];
extern u8 data_006A580C[];
extern u8 data_006A581C[];

void SRCRecordList::reset()
{
    mFirstMedal = -1;
    mTargetFirstMedal = -2;
    updatePanels();
}

void SRCRecordListWindow::updateWait()
{
    TouchArea* upArea = mArrowT->mTouchArea;
    bool isDownHeld = mArrowB->isHeld();
    u16 flags = upArea->mFlags;
    upArea->mFlags = (isDownHeld ^ 1 ^ 1) != 0 ? flags | 1 : flags & ~1;
    TouchArea* downArea = mArrowB->mTouchArea;
    bool isUpHeld = mArrowT->isHeld();
    u16 flags2 = downArea->mFlags;
    downArea->mFlags = (isUpHeld ^ 1 ^ 1) != 0 ? flags2 | 1 : flags2 & ~1;
    mStateMachine.execute();
}

void SRCRecordListWindow::startWait()
{
    LayoutWidget::startWait();
    addFocusWindow(sWindowFocusMgr, this);
    mStateMachine.change(cState_Wait);
}

void SRCRecordListWindow::startIn()
{
    mIndexWindow.mNextState = 1;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 widget = (s32)((u8*)next + -widgetsOffset);
        if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        field<u8>(widget, 0xE) = 1;
        next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
    }
    InOutWidget::startIn();
    mArrowT->setEnabled(false);
    mArrowB->setEnabled(true);
    mList->reset();
    sLayoutMgr->showCapture(true);
}

void SRCRecordListWindow::startOut()
{
    mIndexWindow.requestOut();
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        LayoutWidget* layoutWidget = (LayoutWidget*)((u8*)next + -widgetsOffset);
        if ((u32)(s32)layoutWidget == (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        layoutWidget->requestOut();
        next = (sead::ListNode*)field<s32>(layoutWidget, widgetsOffset + 0x4);
    }
    InOutWidget::startOut();
    giveUpInput();
    sLayoutMgr->hideCapture();
}

void SRCRecordListWindow::setMedals(u32* medals)
{
    SRCRecordList* list = mList;
    if (!list) return;
    list->setMedals(medals);
}

void SRCRecordListWindow::enterWait()
{

}

void SRCRecordListWindow::executeAnim()
{
    bool isDone = mList->mScrollAnim.isDone();
    if (isDone) {
        mList->finishScroll();
        bool isTriggered = mPressedArrow->isTriggered();
        if (!isTriggered) {
            bool isWaiting = mPressedArrow->isRepeatPending();
            if (!isWaiting || !mPressedArrow->isHeld()) {
                ArrowButton* otherArrow = mArrowT;
                if (mPressedArrow == otherArrow) otherArrow = mArrowB;
                addTouchArea(otherArrow->mTouchArea);
                mStateMachine.change(cState_Wait);
                return;
            }
        } else {
            s32 scrollFunction = mScrollFunction[1];
            s32 list = (s32)((u8*)mList + (scrollFunction >> 1));
            ((void (*)(s32))((scrollFunction & 1) == 0 ? mScrollFunction[0] : field<s32>(field<s32>(list, 0x0), mScrollFunction[0])))(list);
        }
        mArrowT->setEnabled(mList->mFirstMedal > -1 ? 1 : 0);
        mArrowB->setEnabled(mList->mFirstMedal < 0x2E ? 1 : 0);
    }
}

void SRCRecordListWindow::executeWait()
{
    if ((mTouchArea->mFlags & 4) == 0) {
        if (mArrowT->isTriggered()) {
            mPressedArrow = mArrowT;
            removeTouchArea(mArrowB->mTouchArea);
            copy<2>((void*)mScrollFunction, (void*)data_006A5804);
            mStateMachine.change(cState_Anim);
            return;
        }
        if (mArrowB->isTriggered()) {
            mPressedArrow = mArrowB;
            removeTouchArea(mArrowT->mTouchArea);
            copy<2>((void*)mScrollFunction, (void*)data_006A580C);
            mStateMachine.change(cState_Anim);
        }
    } else {
        requestOut();
        playSE(sead::SafeString("SE_S_CANCEL"), NULL);
    }
}

SRCRecordListWindow::SRCRecordListWindow()
    : LayoutWindow(1), mIndexWindow(0)
{
    mStateMachine.mOwner = NULL;
    mList = NULL;
    mArrowT = NULL;
    mArrowB = NULL;
    mPressedArrow = NULL;
    copy<2>((void*)mScrollFunction, (void*)data_006A581C);
    sAreTextCommandsDynamic = true;
    mIndexWindow.init(sSRCRecordListIndexWindowName, NULL);
    AnimLayout* indexLayout = mIndexWindow.mLayout;
    SRCRecordTextSearcher searcher;
    init(sSRCRecordListWindowName, &searcher);
    AnimLayout* listLayout = mLayout;
    indexLayout->createTracks(5);
    listLayout->createTracks(4);
    for (s32 i = 0; i < 2; i++) {
        sead::SafeString* animName = &sSRCRecordListScrollTAnimNames[i];
        indexLayout->addTrack(i + 3, *animName, NULL);
        listLayout->addTrack(i + 2, *animName, NULL);
    }
    mList = new SRCRecordList(indexLayout, listLayout, this);
    void* upArrow = operator new(0x6C);
    void* upArrowMemory = upArrow;
    if (upArrowMemory) {
        new (upArrowMemory) ArrowButton(indexLayout, "L_ArrowT_00");
        upArrow = upArrowMemory;
    }
    mArrowT = (ArrowButton*)upArrow;
    ((ArrowButton*)upArrow)->setButtons(0x110000, 0);
    addWidget(mArrowT);
    ArrowButton* downArrow = new ArrowButton(indexLayout, "L_ArrowB_00");
    mArrowB = downArrow;
    (downArrow)->setButtons(0x220000, 1);
    addWidget(mArrowB);
    mInLayout = listLayout;
    mInAnim = 2;
    mInMode = 0;
    ((LayoutAnim*)&mInMode)->showFirstFrame();
    mOutLayout = listLayout;
    mOutAnim = 3;
    mOutMode = 0;
    mIndexWindow.mInLayout = indexLayout;
    mIndexWindow.mInAnim = 3;
    mIndexWindow.mInMode = 0;
    ((LayoutAnim*)&mIndexWindow.mInMode)->showFirstFrame();
    mIndexWindow.mOutLayout = indexLayout;
    mIndexWindow.mOutAnim = 4;
    mIndexWindow.mOutMode = 0;
    TouchArea* cancelArea = new TouchArea();
    mTouchArea = cancelArea;
    field<s32>(cancelArea, 0x10) = 2;
    mTouchArea->mPriority = 2;
    addTouchArea(mTouchArea);
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &SRCRecordListWindow::enterWait, &SRCRecordListWindow::executeWait, NULL);
    mStateMachine.registerState(cState_Anim, "cState_Anim", &SRCRecordListWindow::enterAnim, &SRCRecordListWindow::executeAnim, NULL);
    addToDrawList(2);
    mIndexWindow.mPriority = 1;
    mIndexWindow.addToDrawList(2);
    sAreTextCommandsDynamic = false;
}

bool ArrowButton::isRepeatPending()
{
    return mHeldFrames < 0x14 ? 1 : 0;
}

bool ArrowButton::isHeld()
{
    s32 isHeld;
    if (mTouchArea->canBeTouched() && (mTouchArea->mFlags & 128) != 0) {
        isHeld = 1;
    } else {
        isHeld = 0;
    }
    return isHeld;
}

bool ArrowButton::isTriggered()
{
    if (mTouchArea->canBeTouched()) {
        u16 heldFrames = mHeldFrames;
        if (heldFrames >= 0x14 || heldFrames == 1) return true;
    }
    return false;
}
