#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"

bool PlayerStateMgr::startRSWait()
{
    mCurrentState->changeState(cPlayerState_RSWait);
    return true;
}
