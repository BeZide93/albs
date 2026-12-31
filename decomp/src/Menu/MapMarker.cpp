#include "Menu/MapMarkerParts.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/GameLayout.hpp"
#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Library/LayoutPane.hpp"
#include "Math/Vector.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/MapMarker.hpp"
#include "Raw.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

void MapMarker::updateLayout()
{
    if (((u8)mState != 0 || (u8)mNextState != 0) && mIsShown && mIndex > -1) updatePosition();
    if (!isActive()) return;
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

void MapMarker::startIn()
{
    InOutWidget::startIn();
    mWaitAnim.play(1.0f);
}

void MapMarker::startOut()
{
    InOutWidget::startOut();
    mWaitAnim.stop();
}

// A place outside the frame of the map isn't drawn.
void MapMarker::updatePosition()
{
    nw::lyt::Pane* areaMapPane = mAreaMapPane;
    nw::lyt::Pane* rootPane = mLayout->mLayout->mRootPane;
    f32 x = 1.90625f * (mPosition.x * areaMapPane->mScale.x) - -areaMapPane->mTranslate.x + -15.0f;
    f32 mapY = 16.0f - (1.90625f * (mPosition.y * areaMapPane->mScale.y) - areaMapPane->mTranslate.y);
    f32 screenX = (f32)toInt(x >= 0.0f ? x + 0.5f : x - 0.5f);
    s32 flags = mFlags;
    f32 screenY = (f32)toInt(mapY >= 0.0f ? mapY + 0.5f : mapY - 0.5f);
    mFlags = screenX > -107.0f && screenX < 77.0f && screenY < 108.0f && screenY > -76.0f ? flags & ~4 : flags | 4;
    if (rootPane->mTranslate.x != screenX || rootPane->mTranslate.y != screenY) {
        rootPane->mTranslate.x = screenX;
        rootPane->mTranslate.y = screenY;
        rootPane->mTranslate.z = 0.0f;
        rootPane->mFlags = rootPane->mFlags & 0xEF | 16;
        AnimLayout* layout = mLayout;
        layout->mFlags |= 2;
    }
}

void MapMarker::show(sead::Vector2f* position, s32 index, bool isAnimated)
{
    f32 x;
    mPosition.x = position->x;
    mPosition.y = position->y;
    mIndex = index;
    mIsShown = true;
    updatePosition();
    requestIn();
    if (isAnimated) return;
    skipIn();
}

void MapMarker::hide(bool isAnimated)
{
    mIndex = -1;
    requestClose();
    if (isAnimated) return;
    skipOut();
}

void MapMarker::onHidden()
{
    InOutWidget::onHidden();
}

MapMarker::MapMarker()
    : LayoutWindow(0)
{
    mWaitAnim.mMode = 0;
    mWaitAnim.mIndex = -1;
    mWaitAnim.mFrame = 0.0f;
    mWaitAnim.mLayout = NULL;
    mPosition.x = 0.0f;
    mPosition.y = 0.0f;
    mIndex = -1;
    mIsShown = false;
    mAreaMapPane = NULL;
}
