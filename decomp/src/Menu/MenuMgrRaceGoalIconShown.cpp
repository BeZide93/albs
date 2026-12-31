#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void MenuMgr::setRaceGoalIconShown(bool isShown)
{
    RaceGoalIcon* raceGoalIcon = mRaceGoalIcon;
    if (raceGoalIcon) {
        if (((u8)raceGoalIcon->mState == 0 && (u8)raceGoalIcon->mNextState == 0) || field<u8>(raceGoalIcon, 0x94) == 0) {
            if (isShown) {
                MainSystemBase* mainSystemBase = mMainSystemBase;
                if (mainSystemBase && mainSystemBase->mIsRaceGoalShown) {
                    raceGoalIcon->requestIn();
                    mRaceGoalIcon->skipIn();
                    field<u8>(mRaceGoalIcon, 0x94) = 1;
                    mRaceGoalIcon->mIsShown = true;
                }
            }
        } else {
            s32 flags = raceGoalIcon->mFlags;
            raceGoalIcon->mFlags = (isShown ^ 1) == 0 ? flags & ~4 : flags | 4;
            mRaceGoalIcon->mIsShown = isShown;
        }
    }
}
