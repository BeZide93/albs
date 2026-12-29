#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Types.hpp"

void PlayerMgr::damageWithIce(s32 damage)
{
    mStateMgr->damageWithIce(damage);
}

bool PlayerStateMgr::damageWithIce(s32 damage)
{
    if (!mModelEffect.mIsInvincible && !mPlayer->isDead()) {
        s16 state = mState;
        if ((sPlayerStateInfos[state].mFlags & 0x100) == 0 && state != 0x21) {
            PlayerState* currentState = mCurrentState;
            currentState->onDamage();
            s32 lifeChange = mPlayer->getDamage(damage);
            mPlayer->addLife(lifeChange, 1);
            mCurrentState->changeState(cPlayerState_DamageIce);
            return true;
        }
    }
    return false;
}

void PlayerMgr::startDieRental()
{
    mStateMgr->startDieRental();
}

bool PlayerStateMgr::startDieRental()
{
    mCurrentState->changeState(cPlayerState_DieRental);
    return true;
}
