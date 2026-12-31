#include "Actor/Player/PlayerItemsLeaveCourse.hpp"

#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerItemsHasBottle.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Field/Course.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Types.hpp"

void destroyPlayerAnimInfo(void* info)
{

}

void PlayerItems::leaveCourse()
{
    StageMgr* sStageMgr2 = sStageMgr;
    if (sStageMgr2) {
        Course course = sStageMgr2->mLocation.mCourse;
        if ((u32)course < 32) {
            mCourseSmallKeyNums[course] = mSmallKeyNum;
            mCourseBossKeyNums[course] = mBossKeyNum;
        }
    }
    s32 isCrossBattle = mIsCrossBattle;
    mSmallKeyNum = 0;
    mBossKeyNum = 0;
    if (isCrossBattle != 0) {
        copy<5>((void*)mBottleContents, (void*)mSavedBottleContents);
        isCrossBattle = mStopFruitButton;
        mLevels[17] = mSavedStopFruitLevel;
        if (isCrossBattle != -1) {
            s32 v = isCrossBattle * 3;
            PlayerItemSlot* playerItemSlot = &mPlayer->mItemSlots[0];
            isCrossBattle = (s32)((u8*)playerItemSlot + v * 4);
            if ((s32)((u8*)playerItemSlot + v * 4) != 0) ((PlayerItemSlot*)isCrossBattle)->setItem(cItem_StopFruit, false, true);
        }
        mIsCrossBattle = false;
    }
}
