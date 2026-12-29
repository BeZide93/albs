#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/FieldMap.hpp"
#include "Menu/MapSwitchButton.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

s32 FieldMap::updateOtherWorld()
{
    bool isOtherWorldShown = mIsOtherWorldShown;
    if ((u8)mMapSwitch->mStateMachine.mState != cState_AreaAnim) {
        if (isOtherWorldShown) {
            setMapTexture(1, mSmallMapPicture, 0);
            setMapTexture(0, mLargeMapPicture, 0);
            mNeedsSlitSearch = true;
            playSE(sead::SafeString("SE_S_MAP_CHANGE_END"), NULL);
            mIsOtherWorldShown = false;
            loadPins();
            updateIcons(false);
            if (sMenuMgr->isRaceGoalShown()) {
                Course course2 = sStageMgr->mLocation.mCourse;
                if (course2 != cCourse_DungeonWind) {
                    if (course2 > cCourse_DungeonWind) {
                        if (course2 == cCourse_DungeonHera || course2 == cCourse_DungeonCastle || course2 == cCourse_DungeonSand || course2 == cCourse_AttractionLight) goto L84;
                    } else if (course2 == cCourse_FieldLight || course2 == cCourse_IndoorLight || course2 == cCourse_CaveLight || course2 == cCourse_DungeonEast) {
                        goto L84;
                    }
                    sMenuMgr->setRaceGoalIconShown(false);
                    return 0;
                }
            L84:;
                sMenuMgr->setRaceGoalIconShown(true);
            }
        }
        return 0;
    }
    if (!isOtherWorldShown) {
        storePins();
        setMapTexture(1, mSmallMapPicture, 1);
        setMapTexture(0, mLargeMapPicture, 1);
        mNeedsSlitSearch = true;
        playSE(sead::SafeString("SE_S_MAP_CHANGE_START"), NULL);
        mIsOtherWorldShown = true;
        loadPins();
        updateIcons(false);
        if (sMenuMgr->isRaceGoalShown()) {
            Course course = sStageMgr->mLocation.mCourse;
            if (course != cCourse_DungeonWind) {
                if (course > cCourse_DungeonWind) {
                    if (course == cCourse_DungeonHera || course == cCourse_DungeonCastle || course == cCourse_DungeonSand || course == cCourse_AttractionLight) goto L78;
                } else if (course == cCourse_FieldLight || course == cCourse_IndoorLight || course == cCourse_CaveLight || course == cCourse_DungeonEast) {
                    goto L78;
                }
                sMenuMgr->setRaceGoalIconShown(true);
                return 1;
            }
        L78:;
            sMenuMgr->setRaceGoalIconShown(false);
        }
    }
    return 1;
}
