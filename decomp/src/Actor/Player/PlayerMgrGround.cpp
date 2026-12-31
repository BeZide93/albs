#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Types.hpp"

bool PlayerMgr::isOnGroundCode4()
{
    s32 result;
    PlayerMover* mover = mMover;
    u8 flags = mover->mGround.mFlags;
    if ((flags & 1) == 0) {
        if ((flags & 8) != 0) {
            if ((mover->mGround.mCodes & 4) == 0) goto LC;
        } else if (!mover->mCountsAsOnGround || (mover->mGround.mCodes & 4) == 0) {
            goto LC;
        }
    } else if ((mover->mGround.mCodes & 4) == 0) {
        goto LC;
    }
    result = 1;
    return result;
LC:;
    result = 0;
    return result;
}
