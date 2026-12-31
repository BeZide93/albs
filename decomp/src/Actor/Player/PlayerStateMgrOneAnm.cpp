#include "Actor/Player/PlayerStateMgrOneAnm.hpp"

#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startPullSword(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_MSdraw;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}

// Holds the sword up to the sky, as after getting the Triforce.
void PlayerMgr::startSkyward()
{
    mStateMgr->startSkyward();
}

bool PlayerStateMgr::startSkyward()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_Skyward;
        arg->mHoldsSword = true;
    }
    return true;
}

void PlayerMgr::endTelepathy(bool holdsSword)
{
    mStateMgr->endTelepathy(holdsSword);
}

bool PlayerStateMgr::endTelepathy(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_Dance;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}

void PlayerMgr::startWaitTriForce()
{
    mStateMgr->startWaitTriForce();
}

bool PlayerStateMgr::startWaitTriForce()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_WaitTriForce;
        arg->mHoldsSword = true;
    }
    return true;
}
