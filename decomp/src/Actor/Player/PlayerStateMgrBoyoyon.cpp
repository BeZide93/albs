#include "Actor/Player/PlayerStateMgrBoyoyon.hpp"

#include "Actor/Player/PlayerDamageArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startBoyoyon(s32 angle, f32 speed)
{
    if (mState != cPlayerState_DashShot) return false;
    PlayerDamageArg* arg = (PlayerDamageArg*)mCurrentState->changeState(cPlayerState_DamageBoyoyon);
    if (arg == NULL) return false;
    arg->mAngle = angle;
    arg->mSpeed = speed;
    arg->mIsBlinkOff = false;
    arg->mCanFlutter = false;
    arg->mIsHarmless = true;
    mModel->mScaleRate = 1.0f;
    return true;
}

void PlayerMgr::startRingBell()
{
    mStateMgr->startRingBell();
}

bool PlayerStateMgr::startRingBell()
{
    mCurrentState->changeState(cPlayerState_RingBell);
    return true;
}
