#include "Layout/LayoutWindow.hpp"

#include "Actor/ActorFactories8.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Hud/CounterDisplayStates.hpp"
#include "Hud/GameCoinCounter.hpp"
#include "Hud/KinStaCounter.hpp"
#include "Hud/LiverCounter.hpp"
#include "Hud/LiverNumberCounter.hpp"
#include "Hud/RupeeCounter.hpp"
#include "Layout/GameDrawer.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/ToggleButton.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Library/LayoutDrawer.hpp"
#include "Library/ListSort.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

// Starts the animation for disappearing, or takes a request to appear back.
void InOutWidget::requestClose()
{
    s8 state = mState;
    if (state == 1 || (state == 3 && (u8)mNextState == 3)) {
        mNextState = state != 3 || (u8)mNextState != 3 ? 2 : 4;
        return;
    }
    if (state == 0 && (u8)mNextState == 1) mNextState = 0;
}

// The windows are kept in the order of their priority.
void LayoutMgr::addWindow(LayoutWindow* window)
{
    mWindows.pushBack(window);
    sortPtrArray((sead::PtrArrayImpl*)&mWindows, (void*)&compareWindowPriority);
}

void LayoutMgr::removeWindow(LayoutWindow* window)
{
    s32 ptrNum = mWindows.mPtrNum;
    s32 i = 0;
    if (ptrNum > 0) {
        for (;;) {
            LayoutWindow* layoutWindow = mWindows.at(i);
            if (window == layoutWindow) break;
            i++;
            if (ptrNum <= i) return;
        }
        ((sead::PtrArrayImpl*)&mWindows)->erase(i, 1);
    }
}

// If the widget is disappearing, it is gone at once.
bool InOutWidget::skipOut()
{
    s32 v7;
    s8 nextState = mNextState;
    if (nextState == 4) {
        if ((u8)mState != 4) startOut();
        ((LayoutAnim*)&mOutMode)->finish();
        onHidden();
        mNextState = 0;
        mState = 0;
        return true;
    }
    if (nextState != 2) {
        v7 = 0;
    } else {
        if ((u8)mState != 2) startInCancel();
        ((LayoutAnim*)&mInMode)->finish();
        onHidden();
        mNextState = 0;
        v7 = 1;
        mState = 0;
    }
    return v7;
}

void LayoutWindow::updateLayout()
{
    if (!isActive()) return;
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 v2 = (s32)((u8*)next + -widgetsOffset);
        if (v2 == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        vcall<void>(v2, 0x8);
        next = (sead::ListNode*)field<s32>(v2, widgetsOffset + 0x4);
    }
    LayoutWidget::updateLayout();
}

void CounterDisplay::createCounters()
{
    RupeeCounter* p4;
    void* p6;
    LiverCounter* p2;
    void* p8;
    AnimLayout* layout = mWindow->mLayout;
    p2 = new LiverCounter();
    s32 ptrNum = mIdleCounters.mPtrNum;
    if (ptrNum < mIdleCounters.mPtrNumMax) {
        mIdleCounters.mPtrs[ptrNum] = p2;
        mIdleCounters.mPtrNum++;
    }
    vcall<void>(p2, 0x3C, (s32)layout, (s32)mWindow);
    mWindow->addWidget((Widget*)p2);
    mLiverCounter = p2;
    p4 = new RupeeCounter((LiverNumberCounter**)&mLiverCounter->mHeldCounter);
    s32 ptrNum2 = mIdleCounters.mPtrNum;
    if (ptrNum2 < mIdleCounters.mPtrNumMax) {
        mIdleCounters.mPtrs[ptrNum2] = p4;
        mIdleCounters.mPtrNum++;
    }
    vcall<void>(p4, 0x3C, (s32)layout, (s32)mWindow);
    mWindow->addWidget((Widget*)p4);
    mRupeeCounter = p4;
    void* p5 = operator new(0x90);
    if (!p5) {
        p6 = NULL;
    } else {
        new (p5) KinStaCounter();
        p6 = p5;
    }
    s32 ptrNum3 = mIdleCounters.mPtrNum;
    if (ptrNum3 < mIdleCounters.mPtrNumMax) {
        mIdleCounters.mPtrs[ptrNum3] = p6;
        mIdleCounters.mPtrNum++;
    }
    vcall<void>(p6, 0x3C, (s32)layout, (s32)mWindow);
    mWindow->addWidget((Widget*)p6);
    void* p7 = operator new(0x90);
    if (!p7) {
        p8 = NULL;
    } else {
        new (p7) GameCoinCounter();
        p8 = p7;
    }
    s32 ptrNum4 = mIdleCounters.mPtrNum;
    if (ptrNum4 < mIdleCounters.mPtrNumMax) {
        mIdleCounters.mPtrs[ptrNum4] = p8;
        mIdleCounters.mPtrNum++;
    }
    vcall<void>(p8, 0x3C, (s32)layout, (s32)mWindow);
    mWindow->addWidget((Widget*)p8);
}

void LayoutWindow::addWidget(Widget* widget)
{
    widget->mWindow = this;
    mWidgets.mStartEnd.insertFront((sead::ListNode*)((u8*)widget + mWidgetsOffset));
    mWidgets.mCount++;
    TouchArea* touchArea = widget->mTouchArea;
    if (touchArea) {
        if ((s8)touchArea->mPriority < 0) touchArea->mPriority = mTouchAreas.mCount;
        mTouchAreas.mStartEnd.insertFront((sead::ListNode*)((u8*)widget->mTouchArea + mTouchAreasOffset));
        mTouchAreas.mCount++;
        func_0049F434(&mTouchAreas, mTouchAreasOffset, (s32)&compareTouchAreas);
    }
    func_0049F434(&mWidgets, mWidgetsOffset, (s32)&compareWidgetPriority);
}

void LayoutWindow::removeWidget(LayoutWidget* widget)
{
    widget->mWindow = NULL;
    ((sead::ListNode*)((u8*)widget + mWidgetsOffset))->erase();
    mWidgets.mCount--;
    TouchArea* touchArea = widget->mTouchArea;
    if (touchArea && (touchArea->unk1C != 0 || touchArea->unk18 != 0)) {
        ((sead::ListNode*)((u8*)touchArea + mTouchAreasOffset))->erase();
        mTouchAreas.mCount--;
        func_0049F434(&mTouchAreas, mTouchAreasOffset, (s32)&compareTouchAreas);
    }
    func_0049F434(&mWidgets, mWidgetsOffset, (s32)&compareWidgetPriority);
}

void LayoutWindow::takeInput()
{
    addFocusWindow(sWindowFocusMgr, this);
}

void LayoutWindow::giveUpInput()
{
    removeFocusWindow(sWindowFocusMgr, this);
}

void LayoutWindow::addTouchArea(TouchArea* area)
{
    mTouchAreas.mStartEnd.insertFront((sead::ListNode*)((u8*)area + mTouchAreasOffset));
    mTouchAreas.mCount++;
    func_0049F434(&mTouchAreas, mTouchAreasOffset, (s32)&compareTouchAreas);
}

void LayoutWindow::removeTouchArea(TouchArea* area)
{
    if (area->unk1C == 0 && area->unk18 == 0) return;
    ((sead::ListNode*)((u8*)area + mTouchAreasOffset))->erase();
    mTouchAreas.mCount--;
    func_0049F434(&mTouchAreas, mTouchAreasOffset, (s32)&compareTouchAreas);
}

void LayoutWindow::sortTouchAreas()
{
    func_0049F434(&mTouchAreas, mTouchAreasOffset, (s32)&compareTouchAreas);
}

void LayoutWindow::resetTouchAreas()
{
    s32 touchAreasOffset = mTouchAreasOffset;
    s32 v = (s32)((u8*)this + -touchAreasOffset + 0x58);
    TouchArea* touchArea = (TouchArea*)((u8*)mTouchAreas.mStartEnd.mNext + -touchAreasOffset);
    while ((u32)(s32)touchArea != (u32)v) {
        touchArea->reset();
        touchArea = (TouchArea*)(field<s32>(touchArea, touchAreasOffset + 0x4) - touchAreasOffset);
    }
}

void LayoutWindow::sortWidgets()
{
    func_0049F434(&mWidgets, mWidgetsOffset, (s32)&compareWidgetPriority);
}

// Neither takes input nor is drawn any longer.
void LayoutWindow::leave()
{
    giveUpInput();
    removeFromDrawList();
}

void LayoutWindow::draw(nw::lyt::Drawer* drawer, nw::lyt::DrawInfo* drawInfo)
{
    LayoutWidget::draw(drawer, drawInfo);
    sead::ListNode* next = mWidgets.mStartEnd.mNext;
    s32 widgetsOffset = mWidgetsOffset;
    for (;;) {
        s32 v3 = (s32)((u8*)next + -widgetsOffset);
        if (v3 == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
        if ((field<s32>(v3, 0x18) & 2) != 0) vcall<void>(v3, 0x10, (s32)drawer, (s32)drawInfo);
        next = (sead::ListNode*)field<s32>(v3, widgetsOffset + 0x4);
    }
}

// layer is one bit: 2, 4, 8 or 16.
void LayoutWindow::addToDrawList(s32 layer)
{
    sLayoutMgr->addWindow(this);
    mDrawLayer = layer;
}

void LayoutWindow::removeFromDrawList()
{
    sLayoutMgr->removeWindow(this);
}

void LayoutWindow::update()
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

LayoutWindow::LayoutWindow(u8 padIndex)
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mWidgets.mStartEnd.mNext = &mWidgets.mStartEnd;
    mWidgets.mCount = 0;
    mWidgets.mStartEnd.mPrev = &mWidgets.mStartEnd;
    mTouchAreas.mStartEnd.mNext = &mTouchAreas.mStartEnd;
    mTouchAreas.mCount = 0;
    mTouchAreas.mStartEnd.mPrev = &mTouchAreas.mStartEnd;
    mDrawLayer = 2;
    mCursor = NULL;
    mPadIndex = padIndex;
    mWidgetsOffset = 4;
    mTouchAreasOffset = 0x18;
    mWindow = this;
    mFlags |= 0x180;
}

LayoutWindow::~LayoutWindow()
{
    removeFocusWindow(sWindowFocusMgr, this);
    sLayoutMgr->removeWindow(this);
}
