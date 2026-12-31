#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::keepsHeldButtons()
{
    s32 result = sPlayerStateInfos[mState].mFlags & 0x4000;
    if (result != 0) result = 1;
    return result;
}
