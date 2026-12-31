#include "Menu/RaceGoalIcon.hpp"

#include "Menu/AnimLayout.hpp"
#include "Menu/MapMarker.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern s32 data_006F1F80;

RaceGoalIcon::RaceGoalIcon()
{
    f32 x;
    ((void (*)(s32, s32, s32))data_006F1F80)((s32)this, (s32)&sRaceGoalIconName, 0);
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
    mPosition.x = sRaceGoalIconPosition.x;
    mPosition.y = sRaceGoalIconPosition.y;
    mIsShown = true;
    mPriority = 0x4D;
}

void RaceGoalIcon::updateLayout()
{
    if (((u8)mState != 0 || (u8)mNextState != 0) && mIsShown && field<u8>(this, 0x94) != 0) updatePosition();
    MapMarker::updateLayout();
}
