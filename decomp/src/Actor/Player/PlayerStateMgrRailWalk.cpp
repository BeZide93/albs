#include "Actor/Player/PlayerStateMgrRailWalk.hpp"

#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Types.hpp"

bool PlayerStateMgr::isWalkingOnRail()
{
    if ((u16)mState != 0x97) {
        PlayerState* currentState = mCurrentState;
        if (!currentState || (u16)currentState->mNextState != 0x97) return false;
    }
    return true;
}
