#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDamage.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Types.hpp"

void PlayerMgr::requestStageChange()
{
    mStateMgr->requestStageChange();
}

void PlayerStateMgr::requestStageChange()
{
    if ((u16)mState != 0x22) return;
    PlayerState* currentState = mCurrentState;
    PlayerStateDamage* playerStateDamage = sead::DynamicCast<PlayerStateDamage>(currentState);
    playerStateDamage->requestStageChange();
}

void PlayerMgr::damageWithFire(bool isFromBehind, s32 angle, s32 damage, f32 speed)
{
    mStateMgr->damageWithFire(isFromBehind, damage, angle, speed);
}

bool PlayerStateMgr::damageWithFire(bool isFromBehind, s32 damage, s32 angle, f32 speed)
{
    if (mModelEffect.mIsInvincible || mPlayer->isDead() || (sPlayerStateInfos[mState].mFlags & 0x100) != 0) return false;
    PlayerState* currentState = mCurrentState;
    currentState->onDamage();
    s32 lifeChange = mPlayer->getDamage(damage);
    mPlayer->addLife(lifeChange, 1);
    s32* nextState = mCurrentState->changeState((PlayerStateId)(isFromBehind ? 32 : 0x1F));
    if (nextState) {
        *nextState = angle;
        (f32&)nextState[1] = speed;
    }
    return true;
}
