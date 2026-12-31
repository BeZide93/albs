#include "Menu/ItemGuideMask.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WidgetTypes.hpp"
#include "Library/LayoutGroupContainer.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/Epilogue.hpp"
#include "Menu/LayoutAnim.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ItemGuideMask::update()
{
    s32 widgetsOffset = mWidgetsOffset;
    Widget* widget = (Widget*)((u8*)mWidgets.mStartEnd.mNext + -widgetsOffset);
    while ((u32)(s32)widget != (u32)(s32)((u8*)this + -mWidgetsOffset + 0x48)) {
        if (widget->isActive()) widget->update();
        widget = (Widget*)(field<s32>(widget, widgetsOffset + 0x4) - widgetsOffset);
    }
    Widget::update();
    s32 mode = mMode;
    if (mShownMode != mode) {
        s8 state = mState;
        if (state == 0) {
            if ((u8)mNextState == 0) {
                if (mode < 0) {
                    mShownMode = mode;
                } else {
                    AnimLayout* layout = mLayout;
                    mInLayout = layout;
                    mInAnim = mode;
                    mInMode = 0;
                    s8 mode2 = mMode;
                    mOutLayout = layout;
                    mOutAnim = mode2;
                    mOutMode = 2;
                    mode = 1;
                    mShownMode = mode2;
                    mNextState = mode;
                }
            }
        } else if (state == 3 && (u8)mNextState == 3) {
            if (mode == -1) {
                requestOut();
                return;
            }
            s32 inAnim = (u16)mInAnim;
            mPrevAnim.mLayout = mLayout;
            mPrevAnim.mIndex = inAnim;
            mPrevAnim.mMode = 0;
            mPrevAnim.showFirstFrame();
            AnimLayout* layout2 = mLayout;
            s8 mode3 = mMode;
            mInLayout = layout2;
            mInAnim = mode3;
            mInMode = 0;
            s8 mode4 = mMode;
            mOutLayout = layout2;
            mOutAnim = mode4;
            mOutMode = 2;
            mShownMode = mode4;
            ((LayoutAnim*)&mInMode)->showLastFrame();
        }
    }
}

void ItemGuideMask::onHidden()
{
    mFlags &= ~64;
    InOutWidget::onHidden();
}

ItemGuideMask::ItemGuideMask()
    : LayoutWindow(0)
{
    s32 layoutName[2];
    s32 yButtonAnim[4];
    s32 knobAnim[3];
    s32 xyButtonAnim[3];
    s32 itemNoBellAnim[3];
    s32 itemAnim[4];
    mPrevAnim.mMode = 0;
    mPrevAnim.mIndex = -1;
    mPrevAnim.mFrame = 0.0f;
    mPrevAnim.mLayout = NULL;
    mMode = -1;
    mShownMode = -1;
    sAreTextCommandsDynamic = true;
    new (((sead::SafeString*)layoutName)) sead::SafeString("Gm_ExplainItemMaskB");
    init((*(sead::SafeString*)layoutName), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(5);
    layout->addTrack(0, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_YBtn_00"))->cstr()));
    layout->addTrack(1, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_XYBtn_00"))->cstr()));
    layout->addTrack(2, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_ItemNoBell_00"))->cstr()));
    layout->addTrack(3, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Item_00"))->cstr()));
    layout->addTrack(4, "InOut", layout->mLayout->mGroupContainer->findGroupByName(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("G_Tsumami_00"))->cstr()));
    ((LayoutAnim*)yButtonAnim)->mMode = 0;
    ((LayoutAnim*)yButtonAnim)->mIndex = -1;
    ((LayoutAnim*)yButtonAnim)->mFrame = 0.0f;
    ((LayoutAnim*)yButtonAnim)->mLayout = NULL;
    ((LayoutAnim*)xyButtonAnim)->mMode = 0;
    ((LayoutAnim*)xyButtonAnim)->mIndex = -1;
    ((LayoutAnim*)xyButtonAnim)->mFrame = 0.0f;
    ((LayoutAnim*)itemNoBellAnim)->mMode = 0;
    ((LayoutAnim*)itemNoBellAnim)->mIndex = -1;
    ((LayoutAnim*)itemNoBellAnim)->mFrame = 0.0f;
    ((LayoutAnim*)itemAnim)->mMode = 0;
    ((LayoutAnim*)itemAnim)->mIndex = -1;
    ((LayoutAnim*)itemAnim)->mFrame = 0.0f;
    ((LayoutAnim*)knobAnim)->mMode = 0;
    ((LayoutAnim*)knobAnim)->mFrame = 0.0f;
    ((LayoutAnim*)yButtonAnim)->mLayout = layout;
    ((LayoutAnim*)xyButtonAnim)->mIndex = 1;
    ((LayoutAnim*)yButtonAnim)->mIndex = 0;
    ((LayoutAnim*)itemNoBellAnim)->mIndex = 2;
    ((LayoutAnim*)itemAnim)->mIndex = 3;
    ((LayoutAnim*)xyButtonAnim)->mLayout = layout;
    ((LayoutAnim*)knobAnim)->mIndex = 4;
    ((LayoutAnim*)itemNoBellAnim)->mLayout = layout;
    ((LayoutAnim*)itemAnim)->mLayout = layout;
    ((LayoutAnim*)knobAnim)->mLayout = layout;
    ((LayoutAnim*)yButtonAnim)->showFirstFrame();
    ((LayoutAnim*)xyButtonAnim)->showFirstFrame();
    ((LayoutAnim*)itemNoBellAnim)->showFirstFrame();
    ((LayoutAnim*)itemAnim)->showFirstFrame();
    ((LayoutAnim*)knobAnim)->showFirstFrame();
    if (isActive()) {
        sead::ListNode* next = mWidgets.mStartEnd.mNext;
        s32 widgetsOffset = mWidgetsOffset;
        for (;;) {
            s32 widget = (s32)((u8*)next + -widgetsOffset);
            if (widget == (s32)((u8*)this + -mWidgetsOffset + 0x48)) break;
            vcall<void>(widget, 0x8);
            next = (sead::ListNode*)field<s32>(widget, widgetsOffset + 0x4);
        }
        LayoutWidget::updateLayout();
    }
    ((LayoutAnim*)yButtonAnim)->stop();
    ((LayoutAnim*)xyButtonAnim)->stop();
    ((LayoutAnim*)itemNoBellAnim)->stop();
    ((LayoutAnim*)itemAnim)->stop();
    ((LayoutAnim*)knobAnim)->stop();
    mPriority = 0x46;
    sAreTextCommandsDynamic = false;
}
