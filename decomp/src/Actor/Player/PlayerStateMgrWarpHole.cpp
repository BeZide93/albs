#include "Actor/Player/PlayerStateMgrWarpHole.hpp"

#include "Actor/AreaLoad.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateSword.hpp"
#include "Actor/Player/PlayerStateTalk.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerStateMgr::damageWithDizziness(s32 damage)
{
    s32 nextState = 0x16;
    if (!mModelEffect.mIsInvincible && !mPlayer->isDead()) {
        s16 state = mState;
        if ((sPlayerStateInfos[state].mFlags & 0x100) == 0 && state != 0x16) {
            if (state == 0x21) {
                if (damage == 0) return false;
                nextState = 0xB;
            }
            if (bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
                PlayerState* currentState = mCurrentState;
                currentState->onDamage();
                s32 lifeChange = mPlayer->getDamage(damage);
                mPlayer->addLife(lifeChange, 1);
                mCurrentState->changeState((PlayerStateId)nextState);
                return true;
            }
        }
    }
    return false;
}

void PlayerMgr::loseShield()
{
    mStateMgr->loseShield();
}

bool PlayerStateMgr::loseShield()
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Shield) return false;
    return mPlayer->mItems.loseShield();
}

void PlayerMgr::startSwordCompete()
{
    mStateMgr->startSwordCompete();
}

bool PlayerStateMgr::startSwordCompete()
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Sword) {
        PlayerState* currentState = mCurrentState;
        if (currentState) return ((PlayerStateSword*)currentState)->startCompete();
    }
    return false;
}

bool PlayerMgr::startWarpHoleOut(StageLocation* location, s32 warpHoleId)
{
    return mStateMgr->startWarpHoleOut(location, warpHoleId);
}

bool PlayerStateMgr::startWarpHoleOut(StageLocation* location, s32 warpHoleId)
{
    if (mPlayer->isDead() || !canLeave(false)) return false;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_WarpHoleOut);
    if (arg == NULL) return false;
    arg->mActorId = warpHoleId;
    mWarpLocation.mCourse = location->mCourse;
    mWarpLocation.mStage = location->mStage;
    mWarpLocation.mEntrance = location->mEntrance;
    mWarpLocation.mHasEntrance = location->mEntrance >= 0;
    return true;
}

void PlayerStateTalk::keepItemOut()
{
    mPutsItemAway = false;
    mStateMgr->holdSword();
}

void PlayerStateMgr::holdSword()
{
    mHeldItem = 0;
}
