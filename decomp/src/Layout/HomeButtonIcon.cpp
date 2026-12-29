#include "Layout/HomeButtonIcon.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

extern s32 data_006F13B4;

void HomeButtonIcon::startWait()
{
    onHidden();
    mNextState = 0;
    mState = 0;
}

HomeButtonIcon::HomeButtonIcon()
    : LayoutWindow(0)
{
    ((void (*)(s32, s32, s32))data_006F13B4)((s32)this, (s32)&sHomeButtonIconLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(1);
    layout->addTrack(0, "InOut", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mPriority = 0;
}
