#include "Menu/DestinationIcon.hpp"

#include "Menu/AnimLayout.hpp"
#include "Types.hpp"

extern s32 data_006F3AE0;

DestinationIcon::DestinationIcon()
{
    ((void (*)(s32, s32, s32))data_006F3AE0)((s32)this, (s32)&sDestinationIconName, 0);
    AnimLayout* layout = mLayout;
    layout->createTracks(3);
    layout->addTrack(0, "In", NULL);
    layout->addTrack(1, "Out", NULL);
    layout->addTrack(2, "Wait", NULL);
    mInLayout = layout;
    mInAnim = 0;
    mInMode = 0;
    mOutLayout = layout;
    mOutAnim = 1;
    mOutMode = 0;
    mWaitAnim.mLayout = layout;
    mWaitAnim.mIndex = 2;
    mWaitAnim.mMode = 0;
    mPriority = 0x4C;
}
