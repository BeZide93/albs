#include "Menu/ScreenB.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ScreenB::startIn()
{
    InOutWidget::startIn();
    if (!mTakesFocus) return;
    addFocusWindow(sWindowFocusMgr, this);
}

void ScreenB::startOut()
{
    InOutWidget::startOut();
    if (mTakesFocus) {
        removeFocusWindow(sWindowFocusMgr, this);
        mTakesFocus = false;
    }
}

ScreenB::ScreenB()
    : LayoutWindow(0)
{
    s32 name[3];
    mTakesFocus = false;
    new (((sead::SafeString*)name)) sead::SafeString("Cm_ScreenB");
    init((*(sead::SafeString*)name), NULL);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 2;
    mPriority = 64;
    mFlags |= 64;
}
