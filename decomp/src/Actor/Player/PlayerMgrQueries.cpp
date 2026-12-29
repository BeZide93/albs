#include "Actor/Player/PlayerMgrQueries.hpp"

#include "Actor/Enemy/EnemyStalStates.hpp"
#include "Actor/Item/BottleContent.hpp"
#include "Actor/Item/ItemId.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerItemsCountRupees.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStatePushPull.hpp"
#include "Collision/HitKind.hpp"
#include "Field/Course.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MenuMgrSave.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

bool PlayerMgr::hasFairyLeft()
{
    return mStateMgr->hasFairyLeft();
}

bool PlayerStateMgr::hasFairyLeft()
{
    Course course = sStageMgr->mLocation.mCourse;
    PlayerObject* player = mPlayer;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        ItemId item = toBottleItem(player->mItemSlots[2].mItem);
        if ((u32)(item - 0x12) <= 4 && mPlayer->mItems.getBottleContent(item) == cBottleContent_Fairy) return true;
        ItemId item2 = toBottleItem(mPlayer->mItemSlots[1].mItem);
        if ((u32)(item2 - 0x12) <= 4 && mPlayer->mItems.getBottleContent(item2) == cBottleContent_Fairy) return true;
    } else if (player->mItems.getFairyNum() > 0) {
        return true;
    }
    return false;
}

bool PlayerStateMgr::showsPackage()
{
    PlayerObject* player = mPlayer;
    if (player->mItems.mLevels[36] != 0 && player->mItems.mLevels[0] == 0 && player->mCarriedId == 0) {
        PlayerStateInfo* group = &sPlayerStateInfos[mState];
        if ((group->mFlags & 0x200) == 0 || group->mGroup == cPlayerStateGroup_Talk) return true;
    }
    return false;
}

bool PlayerMgr::hasDashedInto(s32* actorId)
{
    return mStateMgr->hasDashedInto(actorId);
}

bool PlayerStateMgr::hasDashedInto(s32* actorId)
{
    if ((u16)mState == 0x46) {
        s32 actorId2 = *actorId;
        if (actorId2 != 0) {
            PlayerMover* mover = mMover;
            s32 i = 0;
            s32 actorIdNum = mover->mPrevWalls.mActorIdNum;
            for (;;) {
                if (actorIdNum <= i) return false;
                if (actorId2 == mover->mPrevWalls.mActorIds[i]) break;
                i++;
            }
        }
        return true;
    }
    return false;
}

bool PlayerMgr::isPullStarting()
{
    return mStateMgr->isPullStarting();
}

bool PlayerStateMgr::isPullStarting()
{
    s16 state = mState;
    if (state == 0x50 || state == 0x52) return ((PlayerStateHookShot*)mCurrentState)->isPullStarting();
    if (state != 0x75 && state != 0x77) return false;
    return ((PlayerStatePushPull*)mCurrentState)->isPullStarting();
}

bool PlayerMgr::isPushing()
{
    return mStateMgr->isPushing();
}

bool PlayerStateMgr::isPushing()
{
    s32 result;
    if ((u16)mState == 0x74 && ((PlayerStatePushPull*)mCurrentState)->isPushStarting()) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

s32 PlayerMgr::getHeldActorId()
{
    return mStateMgr->getHeldActorId();
}

s32 PlayerStateMgr::getHeldActorId()
{
    s32 actorId;
    PlayerStateGroup group = sPlayerStateInfos[mState].mGroup;
    if (group == cPlayerStateGroup_PushPull) {
        actorId = field<s32>(mCurrentState, 0x70);
    } else {
        if (group == cPlayerStateGroup_HookShot) return ((PlayerStateHookShot*)mCurrentState)->getHeldActorId();
        actorId = 0;
    }
    return actorId;
}

// True when the player holds the shield toward the attack and the shield can stop it.
bool PlayerStateMgr::isGuarded(sead::Vector3f* attackDirection, sead::Vector3f* hitPosition, s32 codes, ColliderAttr* attr)
{
    s32 angleDiff;
    f32 x;
    s32 result;
    if ((codes & 0x8000) == 0 && ((codes & 0x20000) == 0 || (u32)mPlayer->mItems.mLevels[1] > 2)) {
        if ((codes & 0x40000) == 0 && attr) {
            HitKind hitKind = attr->mHitKind;
            s8 damageKind = attr->mDamageKind;
            s32 element = (s8)attr->mElement;
            if (hitKind == cHitKind_Fire || hitKind == cHitKind_Ice || hitKind == cHitKind_Rod || damageKind == 2 || damageKind == 3 || damageKind == 4 || damageKind == 6 || element == 1) goto L47;
        }
        PlayerObject* player = mPlayer;
        s32 angleTo = getAngleTo(&player->mPosition, hitPosition, player->mAngle);
        if (attackDirection->x != 0.0f || attackDirection->y != 0.0f || attackDirection->z != 0.0f) angleTo = angleOf(*attackDirection) + (s32)(s32)0x80000000;
        angleDiff = angleTo - mPlayer->mAngle;
        if ((u32)absAngle(&angleDiff) <= 0x471C71C7) {
            s16 state = mState;
            if ((state == 0x27 || state == 0x31 || state == 0x32) && mInput->isShieldHeld()) {
                result = 1;
                return result;
            }
        }
    }
L47:;
    result = 0;
    return result;
}
