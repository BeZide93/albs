#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerStateMgr::showsFissure()
{
    s16 state = mState;
    return state == 0x61 || state == 0x62 ? field<s8>(mCurrentState, 0xBB) : 1;
}

// State 0xB2, which is none, stands for the current one.
bool PlayerStateMgr::isGetDemoState(s32 state)
{
    if (state == 0xB2) state = mState;
    return sPlayerStateInfos[state].mGroup == cPlayerStateGroup_GetDemo ? 1 : 0;
}
