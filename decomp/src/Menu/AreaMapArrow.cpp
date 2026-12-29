#include "Layout/LayoutWindow.hpp"
#include "Menu/AnimLayout.hpp"
#include "Menu/AreaMapArrow.hpp"
#include "System/StaticInitializersShadowLinkBoomerang.hpp"
#include "Types.hpp"

extern s32 data_006F39D4;

AreaMapArrow::AreaMapArrow(s32 direction)
    : LayoutWindow(0)
{
    ((void (*)(s32, s32, s32))data_006F39D4)((s32)this, (s32)&sAreaMapArrowLayoutName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(2);
    layout->addTrack(0, sAreaMapArrowInAnimNames[direction], NULL);
    layout->addTrack(1, sAreaMapArrowOutAnimNames[direction], NULL);
    mPriority = 0x4A;
}
