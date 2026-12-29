#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Menu/LinkChecker.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/RaceGoalIcon.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

void MenuMgr::reopenRaceGoalIcon()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (mainSystemBase && mainSystemBase->mIsRaceGoalShown) {
        RaceGoalIcon* raceGoalIcon = mRaceGoalIcon;
        if (raceGoalIcon && (u8)raceGoalIcon->mState == 0 && (u8)raceGoalIcon->mNextState == 0) {
            Course course = sStageMgr->mLocation.mCourse;
            if (course != cCourse_DungeonWind) {
                if (course > cCourse_DungeonWind) {
                    if (course != cCourse_DungeonHera && course != cCourse_DungeonCastle && course != cCourse_DungeonSand && course != cCourse_AttractionLight) goto L24;
                } else if (course != cCourse_FieldLight && course != cCourse_IndoorLight && course != cCourse_CaveLight && course != cCourse_DungeonEast) {
                    goto L24;
                }
            }
            raceGoalIcon->mNextState = 1;
            mRaceGoalIcon->mIsShown = true;
        L24:;
            field<u8>(mRaceGoalIcon, 0x94) = 1;
        }
    }
}

void MenuMgr::showLinkChecker()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (linkChecker && (u8)linkChecker->mState == 0 && (u8)linkChecker->mNextState == 0) linkChecker->mNextState = 1;
}

void MenuMgr::updateLinkCheckerPlace()
{
    LinkChecker* linkChecker = mLinkChecker;
    if (!linkChecker || !linkChecker->isPlayerOnMap()) return;
    mLinkChecker->setPlaceToPlayer();
}
