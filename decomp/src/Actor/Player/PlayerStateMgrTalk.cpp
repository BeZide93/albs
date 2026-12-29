#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateTalk.hpp"

void PlayerStateMgr::keepItemOut()
{
    if (sPlayerStateInfos[mState].mGroup != cPlayerStateGroup_Talk) return;
    ((PlayerStateTalk*)mCurrentState)->keepItemOut();
}
