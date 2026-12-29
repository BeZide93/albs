#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDamage.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateSword.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PlayerMgr::setGrabMatrix(sead::Matrix34f* matrix)
{
    mStateMgr->setGrabMatrix(matrix);
}

void PlayerStateMgr::setGrabMatrix(sead::Matrix34f* matrix)
{
    if ((u16)mState != 0x22) return;
    PlayerState* currentState = mCurrentState;
    PlayerStateDamage* playerStateDamage = sead::DynamicCast<PlayerStateDamage>(currentState);
    playerStateDamage->setGrabMatrix(matrix);
}

bool PlayerMgr::startSwordRecoil(sead::Vector3f* position, bool spins, f32 speed)
{
    return mStateMgr->startSwordRecoil(position, spins, speed);
}

bool PlayerStateMgr::startSwordRecoil(sead::Vector3f* position, bool spins, f32 speed)
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Sword) return false;
    return ((PlayerStateSword*)mCurrentState)->startRecoil(position, spins, speed);
}

bool PlayerMgr::startSwordRecoil(bool spins, f32 speed)
{
    return mStateMgr->startSwordRecoil(spins, speed);
}

bool PlayerStateMgr::startSwordRecoil(bool spins, f32 speed)
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Sword) return false;
    return ((PlayerStateSword*)mCurrentState)->startRecoil(NULL, spins, speed);
}
