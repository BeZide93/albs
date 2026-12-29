#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool PlayerStateMgr::walkOnRail(u8 rail, u8 isReversed, f32 speed)
{
    s32 state = (s32)mCurrentState->changeState(cPlayerState_FlowRailMove);
    if (state != 0) {
        field<u8>(state, 0xC) = rail;
        field<u8>(state, 0xD) = isReversed;
        field<f32>(state, 0x10) = speed;
        state = 1;
    }
    return state;
}
