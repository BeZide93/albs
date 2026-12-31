#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateHookShot.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PlayerStateMgr::startBroomTransferIn(s32 mapleId)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_BroomTransferIn);
    if (arg != NULL) arg->mActorId = mapleId;
}

void PlayerMgr::moveByHookShot(sead::Vector3f* move)
{
    mStateMgr->moveByHookShot(move);
}

void PlayerStateMgr::moveByHookShot(sead::Vector3f* move)
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_HookShot) {
        PlayerState* currentState = mCurrentState;
        if (currentState) ((PlayerStateHookShot*)currentState)->moveByHookShot(move);
    }
}
