#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerItemsCountRupees.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Field/Course.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

// Falls back to false when no bottle with a fairy is left; in StreetPass battles only the bottles in the item slots count.
bool PlayerStateMgr::startResurge()
{
    bool result = mPlayer->isDead();
    if (result) {
        if ((u16)mState == 0x99) {
            Course course = sStageMgr->mLocation.mCourse;
            Course v2 = course;
            s32 v3 = 7;
            if (v2 != v3) {
                v2 = course;
                v3 = 0x25;
            }
            PlayerObject* player = mPlayer;
            if (v2 == v3) {
                ItemId bottleItem = toBottleItem(player->mItemSlots[2].mItem);
                if ((u32)(bottleItem - 0x12) > 4 || mPlayer->mItems.getBottleContent(bottleItem) != cBottleContent_Fairy) {
                    ItemId otherBottleItem = toBottleItem(mPlayer->mItemSlots[1].mItem);
                    if ((u32)(otherBottleItem - 0x12) > 4 || mPlayer->mItems.getBottleContent(otherBottleItem) != cBottleContent_Fairy) goto L35;
                }
            } else if (player->mItems.getFairyNum() <= 0) {
                goto L35;
            }
            s32 hasChanged = (s32)mCurrentState->changeState(cPlayerState_Resurge);
            if (hasChanged != 0) hasChanged = 1;
            return hasChanged;
        }
    L35:;
        result = false;
    }
    return result;
}

bool PlayerMgr::requestWallOut(bool isForced)
{
    return mStateMgr->requestWallOut(isForced);
}

bool PlayerStateMgr::requestWallOut(bool isForced)
{
    s32 hasChanged;
    if ((sPlayerStateInfos[mState].mFlags & 128) == 0) {
        hasChanged = 0;
    } else {
        hasChanged = (s32)mCurrentState->changeState((PlayerStateId)(isForced ? 0x69 : 0x68));
        if (hasChanged != 0) hasChanged = 1;
    }
    return hasChanged;
}
