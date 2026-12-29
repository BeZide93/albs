#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDamageArg.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateDamage.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Collision/Material.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

bool PlayerStateMgr::lieDown()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_DieEd;
        arg->mHoldsSword = false;
    }
    return true;
}

bool PlayerMgr::grabByLikeLike(sead::Matrix34f* matrix, bool struggles, s32 damage)
{
    return mStateMgr->grabByLikeLike(matrix, struggles, damage);
}

bool PlayerStateMgr::grabByLikeLike(sead::Matrix34f* matrix, bool struggles, s32 damage)
{
    if (mState != cPlayerState_DamageGrabLikeLike && mState != cPlayerState_DamageChewUpLikeLike) {
        if ((sPlayerStateInfos[mState].mFlags & 0x100) || mPlayer->mWallInfo.mScale != 1.0f) return false;
        PlayerDamageArg* arg = (PlayerDamageArg*)mCurrentState->changeState(cPlayerState_DamageGrabLikeLike);
        if (arg == NULL) return false;
        arg->mLikeLikeDamage = damage;
        return true;
    }
    sead::DynamicCast<PlayerStateDamage>(mCurrentState)->setLikeLikeMatrix(matrix, struggles);
    return true;
}

void PlayerMgr::turnBack()
{
    mStateMgr->turnBack();
}

void PlayerStateMgr::turnBack()
{
    if ((mMover->mGround.mCodes & 0x80) && mMover->mGround.mMaterial == cMaterial_Water) return;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) arg->mAnim = cPlayerAnim_TurnBack;
}
