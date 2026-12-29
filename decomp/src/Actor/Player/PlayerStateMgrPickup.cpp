#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateSword.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"

bool PlayerStateMgr::onPickupItemTouch()
{
    if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_Sword) {
        PlayerState* currentState = mCurrentState;
        if (currentState) return ((PlayerStateSword*)currentState)->onPickupItemTouch();
    }
    return false;
}
