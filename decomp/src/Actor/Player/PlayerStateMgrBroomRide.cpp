#include "Actor/Player/PlayerStateMgrBroomRide.hpp"

#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

void PlayerStateMgr::startBroomRide(s32 mapleId)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_BroomRide);
    if (arg != NULL) arg->mActorId = mapleId;
}
