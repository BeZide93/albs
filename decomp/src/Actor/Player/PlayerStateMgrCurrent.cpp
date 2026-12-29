#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Types.hpp"

s32 PlayerStateMgr::getStateAngle()
{
    PlayerState* currentState = mCurrentState;
    if (currentState) currentState = (PlayerState*)currentState->mTargetAngle;
    return (s32)currentState;
}
