#include "Menu/MaskKinstaButton.hpp"

#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

extern s32 data_006F14D4;

MaskKinstaButton::MaskKinstaButton()
    : LayoutWindow(0)
{
    ((void (*)(s32, s32, s32))data_006F14D4)((s32)this, (s32)&sMaskKinstaButtonLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mPriority = 64;
}
