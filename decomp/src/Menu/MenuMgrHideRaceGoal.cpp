#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MenuMgr::hideRaceGoal()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    if (mainSystemBase->mIsRaceGoalShown) {
        RaceGoalIcon* raceGoalIcon = mRaceGoalIcon;
        if (raceGoalIcon) {
            raceGoalIcon->requestClose();
            field<u8>(mRaceGoalIcon, 0x94) = 0;
            mRaceGoalIcon->mIsShown = false;
        }
    }
    mMainSystemBase->hideRaceGoal();
}
