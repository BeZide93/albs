#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/ItemGuide.hpp"
#include "Menu/ItemGuideMode.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemGuide::startWait()
{
    LayoutWidget::startWait();
    mLoopAnim.play(1.0f);
}

void ItemGuide::setMode(ItemGuideMode mode, sead::Vector2f* position)
{
    mMode = mode;
    mPosition.x = position->x;
    mPosition.y = position->y;
}

// Brings the animations and the place of the new mode; the old ones are out of the picture by then.
void ItemGuide::showMode()
{
    nw::lyt::Pane* pane;
    ItemGuideMode mode = mMode;
    if (mShownMode != mode) {
        if (mode == cItemGuideMode_DragLeftTop) {
            pane = mLayout->findPane("N_DragPosLT_00");
        } else if (mode == cItemGuideMode_DragRightTop) {
            pane = mLayout->findPane("N_DragPosRT_00");
        } else if (mode == cItemGuideMode_DragLeftBottom) {
            pane = mLayout->findPane("N_DragPosLB_00");
        } else {
            if (mode != cItemGuideMode_DragRightBottom) goto L40;
            pane = mLayout->findPane("N_DragPosRB_00");
        }
        if (pane) {
            nw::lyt::Pane* dragPane = mDragPane;
            nw::lyt::Pane* parent = dragPane->mParent;
            if (parent) parent->removeChild(dragPane);
            pane->appendChild(mDragPane);
            AnimLayout* layout = mLayout;
            layout->mFlags |= 2;
        }
    L40:;
        AnimLayout* layout2 = mLayout;
        s32 anim = mMode << 1;
        mInLayout = layout2;
        mInAnim = anim;
        mInMode = 0;
        mOutLayout = layout2;
        mOutAnim = anim;
        mOutMode = 2;
        mLoopAnim.mLayout = layout2;
        mLoopAnim.mIndex = anim + 1;
        mLoopAnim.mMode = 0;
        mShownMode = mMode;
    }
    nw::lyt::Pane* panelPosPane = mLayout->findPane("N_ItemPanelPos_00");
    if (panelPosPane) {
        copy<2>(&panelPosPane->mTranslate, &mPosition);
        panelPosPane->mFlags = panelPosPane->mFlags & 0xEF | 16;
    }
    AnimLayout* layout3 = mLayout;
    layout3->mFlags |= 2;
}

void ItemGuide::update()
{
    s32 widgetsOffset = mWidgetsOffset;
    Widget* widget = (Widget*)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while ((u32)(s32)widget != (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        if (widget->isActive()) widget->update();
        widget = (Widget*)(field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset);
    }
    Widget::update();
    s32 v6 = (u8)mState;
    s32 v7 = 0;
    if (v6 == v7) {
        v6 = (u8)mNextState;
        v7 = 0;
    }
    ItemGuideMode mode = mMode;
    if (v6 == v7) {
        if (mode != cItemGuideMode_None) {
            showMode();
            mode = cItemGuideMode_DragRightTop;
            mNextState = mode;
        }
    } else if (mode != mShownMode) {
        if (mode == cItemGuideMode_None) {
            requestClose();
            return;
        }
        s32 inAnim = (u16)mInAnim;
        mPrevInOutAnim.mLayout = mLayout;
        mPrevInOutAnim.mIndex = inAnim;
        mPrevInOutAnim.mMode = 0;
        mPrevInOutAnim.showFirstFrame();
        showMode();
        ((LayoutAnim*)&mInMode)->showLastFrame();
        mLoopAnim.play(1.0f);
    }
}

void ItemGuide::onHidden()
{
    if (unk9A == 0) mFlags &= ~64;
    InOutWidget::onHidden();
}

ItemGuide::ItemGuide()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    s32 leftBottomAnim[3];
    s32 rightBottomAnim[3];
    s32 heldItemAnim[3];
    s32 itemAnim[3];
    s32 buttonAnim[3];
    s32 leftTopAnim[3];
    s32 rightTopAnim[3];
    s32 dropAnim[3];
    s32 sliderAnim[4];
    f32 x;
    mLoopAnim.mMode = 0;
    mLoopAnim.mIndex = -1;
    mLoopAnim.mFrame = 0.0f;
    mLoopAnim.mLayout = NULL;
    mPrevInOutAnim.mMode = 0;
    mPrevInOutAnim.mIndex = -1;
    mPrevInOutAnim.mFrame = 0.0f;
    mPrevInOutAnim.mLayout = NULL;
    mDragPane = NULL;
    mMode = cItemGuideMode_None;
    mShownMode = cItemGuideMode_None;
    unk9A = 0;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_ExplainItemSetB");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(0x12);
    layout->addTrack(0, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DragLT_00"))->cstr()));
    layout->addTrack(1, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Drag_00"))->cstr()));
    layout->addTrack(2, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DragRT_00"))->cstr()));
    layout->addTrack(3, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Drag_00"))->cstr()));
    layout->addTrack(4, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DragLB_00"))->cstr()));
    layout->addTrack(5, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Drag_00"))->cstr()));
    layout->addTrack(6, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_DragRB_00"))->cstr()));
    layout->addTrack(7, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Drag_00"))->cstr()));
    layout->addTrack(8, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_00"))->cstr()));
    layout->addTrack(9, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_00"))->cstr()));
    layout->addTrack(0xA, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Drop_00"))->cstr()));
    layout->addTrack(0xB, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Drop_00"))->cstr()));
    layout->addTrack(0xC, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_01"))->cstr()));
    layout->addTrack(0xD, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_01"))->cstr()));
    layout->addTrack(0xE, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_02"))->cstr()));
    layout->addTrack(0xF, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_02"))->cstr()));
    layout->addTrack(16, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_03"))->cstr()));
    layout->addTrack(0x11, "Loop", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Move_03"))->cstr()));
    nw::lyt::Pane* pane = layout->findPane("N_Drag_00");
    mDragPane = pane;
    pane->mTranslate.x = 0.0f;
    pane->mTranslate.y = 0.0f;
    pane->mFlags = pane->mFlags & 0xEF | 16;
    nw::lyt::Pane* dragPane = mDragPane;
    nw::lyt::Pane* parent = dragPane->mParent;
    if (parent) parent->removeChild(dragPane);
    ((LayoutAnim*)leftTopAnim)->mMode = 0;
    ((LayoutAnim*)leftTopAnim)->mIndex = -1;
    ((LayoutAnim*)leftTopAnim)->mFrame = 0.0f;
    ((LayoutAnim*)rightTopAnim)->mMode = 0;
    ((LayoutAnim*)leftTopAnim)->mLayout = NULL;
    ((LayoutAnim*)rightTopAnim)->mIndex = -1;
    ((LayoutAnim*)rightTopAnim)->mFrame = 0.0f;
    ((LayoutAnim*)rightTopAnim)->mLayout = NULL;
    ((LayoutAnim*)leftBottomAnim)->mMode = 0;
    ((LayoutAnim*)leftBottomAnim)->mIndex = -1;
    ((LayoutAnim*)leftBottomAnim)->mFrame = 0.0f;
    ((LayoutAnim*)rightBottomAnim)->mMode = 0;
    ((LayoutAnim*)leftBottomAnim)->mLayout = NULL;
    ((LayoutAnim*)rightBottomAnim)->mIndex = -1;
    ((LayoutAnim*)rightBottomAnim)->mFrame = 0.0f;
    ((LayoutAnim*)heldItemAnim)->mMode = 0;
    ((LayoutAnim*)rightBottomAnim)->mLayout = NULL;
    ((LayoutAnim*)heldItemAnim)->mIndex = -1;
    ((LayoutAnim*)heldItemAnim)->mFrame = 0.0f;
    ((LayoutAnim*)dropAnim)->mMode = 0;
    ((LayoutAnim*)heldItemAnim)->mLayout = NULL;
    ((LayoutAnim*)dropAnim)->mIndex = -1;
    ((LayoutAnim*)dropAnim)->mFrame = 0.0f;
    ((LayoutAnim*)buttonAnim)->mMode = 0;
    ((LayoutAnim*)dropAnim)->mLayout = NULL;
    ((LayoutAnim*)buttonAnim)->mIndex = -1;
    ((LayoutAnim*)buttonAnim)->mFrame = 0.0f;
    ((LayoutAnim*)buttonAnim)->mLayout = NULL;
    ((LayoutAnim*)sliderAnim)->mMode = 0;
    ((LayoutAnim*)sliderAnim)->mIndex = -1;
    ((LayoutAnim*)sliderAnim)->mFrame = 0.0f;
    ((LayoutAnim*)itemAnim)->mMode = 0;
    ((LayoutAnim*)sliderAnim)->mLayout = NULL;
    ((LayoutAnim*)itemAnim)->mIndex = -1;
    ((LayoutAnim*)itemAnim)->mFrame = 0.0f;
    ((LayoutAnim*)leftTopAnim)->mIndex = 0;
    ((LayoutAnim*)rightTopAnim)->mIndex = 2;
    ((LayoutAnim*)rightTopAnim)->mLayout = layout;
    ((LayoutAnim*)leftBottomAnim)->mIndex = 4;
    ((LayoutAnim*)rightBottomAnim)->mIndex = 6;
    ((LayoutAnim*)itemAnim)->mLayout = NULL;
    ((LayoutAnim*)heldItemAnim)->mIndex = 8;
    ((LayoutAnim*)dropAnim)->mIndex = 0xA;
    ((LayoutAnim*)leftTopAnim)->mLayout = layout;
    ((LayoutAnim*)leftBottomAnim)->mLayout = layout;
    ((LayoutAnim*)buttonAnim)->mIndex = 0xC;
    ((LayoutAnim*)buttonAnim)->mLayout = layout;
    ((LayoutAnim*)heldItemAnim)->mLayout = layout;
    ((LayoutAnim*)sliderAnim)->mIndex = 0xE;
    ((LayoutAnim*)rightBottomAnim)->mLayout = layout;
    ((LayoutAnim*)dropAnim)->mLayout = layout;
    ((LayoutAnim*)sliderAnim)->mLayout = layout;
    ((LayoutAnim*)itemAnim)->mIndex = 16;
    ((LayoutAnim*)itemAnim)->mLayout = layout;
    ((LayoutAnim*)leftTopAnim)->showFirstFrame();
    ((LayoutAnim*)rightTopAnim)->showFirstFrame();
    ((LayoutAnim*)leftBottomAnim)->showFirstFrame();
    ((LayoutAnim*)rightBottomAnim)->showFirstFrame();
    ((LayoutAnim*)heldItemAnim)->showFirstFrame();
    ((LayoutAnim*)dropAnim)->showFirstFrame();
    ((LayoutAnim*)buttonAnim)->showFirstFrame();
    ((LayoutAnim*)sliderAnim)->showFirstFrame();
    ((LayoutAnim*)itemAnim)->showFirstFrame();
    if (isActive()) {
        s32 widgetsOffset = mWidgetsOffset;
        s32 widget = (s32)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
        while (widget != (s32)((u8*)this + -mWidgetsOffset + 0x48)) {
            vcall<void>(widget, 0x8);
            widget = field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset;
        }
        LayoutWidget::updateLayout();
    }
    ((LayoutAnim*)leftTopAnim)->stop();
    ((LayoutAnim*)rightTopAnim)->stop();
    ((LayoutAnim*)leftBottomAnim)->stop();
    ((LayoutAnim*)rightBottomAnim)->stop();
    ((LayoutAnim*)heldItemAnim)->stop();
    ((LayoutAnim*)dropAnim)->stop();
    ((LayoutAnim*)buttonAnim)->stop();
    ((LayoutAnim*)sliderAnim)->stop();
    ((LayoutAnim*)itemAnim)->stop();
    mPriority = 0x45;
}
