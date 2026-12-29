#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startTelepathy(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_WaitTelepathy;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}
