#include "Actor/Player/PlayerStateMgrBell.hpp"

#include "Actor/Player/BellPlace.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateInfo.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startBell(s32 a1, s32 a2, s32 a3)
{
    s32 v;
    s32 canRingBell = mCanRingBell;
    if (canRingBell != 0) {
        canRingBell = sPlayerStateInfos[mState].mFlags & 0x10000;
        if (canRingBell != 0) {
            canRingBell = mMover->isOnGround();
            if (canRingBell != 0) {
                if (!canRingBellHere((s32)mBellEvent, v, a2, a3)) {
                    mCurrentState->changeState(cPlayerState_MissBell);
                } else {
                    mCurrentState->changeState(cPlayerState_BellWait);
                }
                canRingBell = 1;
            }
        }
    }
    return canRingBell;
}
