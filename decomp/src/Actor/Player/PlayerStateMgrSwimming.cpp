#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGetDemo.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/Player/PlayerStateTypes.hpp"
#include "Types.hpp"

bool PlayerStateMgr::isSwimming()
{
    bool isSwimming;
    s16 state = mState;
    PlayerStateGroup group = sPlayerStateInfos[state].mGroup;
    if (group != cPlayerStateGroup_Swim && state != 0x1D && state != 0x1E && state != 0x5A) {
        if (group == cPlayerStateGroup_StageChange) {
            PlayerState* currentState = mCurrentState;
            PlayerStateStageChange* playerStateStageChange = sead::DynamicCast<PlayerStateStageChange>(currentState);
            if (playerStateStageChange) {
                isSwimming = playerStateStageChange->mIsSwimming;
                return isSwimming;
            }
        }
        if (sPlayerStateInfos[mState].mGroup == cPlayerStateGroup_GetDemo) {
            PlayerState* currentState2 = mCurrentState;
            PlayerStateGetDemo* playerStateGetDemo = sead::DynamicCast<PlayerStateGetDemo>(currentState2);
            if (playerStateGetDemo) return playerStateGetDemo->isSwimming();
        }
        return false;
    }
    isSwimming = true;
    return isSwimming;
}
