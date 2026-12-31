#include "Menu/BottomScreen.hpp"

#include "Layout/InOutWidgetTypes.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Types.hpp"

extern s32 data_006F3FE0;

void BottomScreen::startIn()
{
    InOutWidget::startIn();
    addFocusWindow(sWindowFocusMgr, this);
}

void BottomScreen::onHidden()
{
    removeFocusWindow(sWindowFocusMgr, this);
    InOutWidget::onHidden();
}

BottomScreen::BottomScreen()
    : LayoutWindow(3)
{
    ((void (*)(s32, s32, s32))data_006F3FE0)((s32)this, (s32)&sBottomScreenLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 0;
    mOutMode = 2;
    mPriority = 0x11;
    mFlags |= 64;
}
