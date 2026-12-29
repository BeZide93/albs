#include "Actor/Player/PlayerAnimId.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startKinStaAbsorb()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_MMabsorb;
        arg->mHoldsSword = false;
    }
    return true;
}
