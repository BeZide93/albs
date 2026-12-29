#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTalk.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void PlayerStateMgr::endTalk()
{
    PlayerState* currentState = mCurrentState;
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Talk) {
        ((PlayerStateTalk*)currentState)->endTalk();
        return;
    }
    if (!currentState) return;
    mModel->setLookAt(false, (sead::Vector3f*)&sead::Vector3f::zero, 0.1f, 0.5f);
    mCurrentState->changeState((PlayerStateId)(!(mInput->mStickPower > 0.0f) ? 0 : 1));
}

bool PlayerMgr::belchByLikeLike()
{
    return mStateMgr->belchByLikeLike();
}

bool PlayerStateMgr::belchByLikeLike()
{
    s32 isBelched;
    if ((u16)mState == 0x23 && mCurrentState->changeState(cPlayerState_DamageBelchLikeLike)) {
        isBelched = 1;
    } else {
        isBelched = 0;
    }
    return isBelched;
}
