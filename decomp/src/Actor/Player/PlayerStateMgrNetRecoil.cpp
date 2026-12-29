#include "Actor/Object/PullSwitchBase.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateItem.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerMgr::startNetRecoil(sead::Vector3f* position, f32 power)
{
    return mStateMgr->startNetRecoil(position, power);
}

bool PlayerStateMgr::startNetRecoil(sead::Vector3f* position, f32 power)
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Item) return false;
    return ((PlayerStateItem*)mCurrentState)->startNetRecoil(position, power);
}

bool PlayerMgr::startWalkToTarget(sead::Vector3f* target, s32 angle)
{
    return mStateMgr->startWalkToTarget(target, angle);
}

bool PlayerStateMgr::startWalkToTarget(sead::Vector3f* target, s32 angle)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_DemoWalkToTarget);
    if (arg != NULL) {
        arg->mTargetPosition = *target;
        arg->mTargetAngle = angle;
    }
    return true;
}

void PlayerMgr::startHookShotPull(PullSwitchBase* pullSwitch)
{
    mStateMgr->startHookShotPull(pullSwitch);
}

void PlayerStateMgr::startHookShotPull(PullSwitchBase* pullSwitch)
{
    s32* state = mCurrentState->changeState(cPlayerState_HookShotGraspPull);
    if (state) *state = (s32)pullSwitch;
}

bool PlayerMgr::forceOutOfWall(s32 damage)
{
    return mStateMgr->forceOutOfWall(damage);
}

bool PlayerStateMgr::forceOutOfWall(s32 damage)
{
    s32 isStarted = sPlayerStateInfos[mState].mFlags & 128;
    if (isStarted != 0) {
        isStarted = (s32)mCurrentState->changeState(cPlayerState_PreWallOutForceDamege);
        s32 state = isStarted;
        if (state != 0) {
            field<s32>(state, 0x1C) = mPlayer->getDamage(damage);
            isStarted = 1;
        }
    }
    return isStarted;
}

// The Shadow Link's purple potion.
void PlayerMgr::damageWithPotion(s32 damage)
{
    mStateMgr->damageWithPotion(damage);
}

bool PlayerStateMgr::damageWithPotion(s32 damage)
{
    if (!mPlayer->isDead()) {
        s16 state = mState;
        if (((sPlayerStateInfos[state].mFlags & 0x100) == 0 || state == 0x2F) && bits(mPlayer->mWallInfo.mScale) == 0x3F800000) {
            PlayerState* currentState = mCurrentState;
            currentState->onDamage();
            s32 lifeChange = mPlayer->getDamage(damage);
            mPlayer->addLife(lifeChange, 1);
            mCurrentState->changeState(cPlayerState_DamageNormalF);
            return true;
        }
    }
    return false;
}
