#include "Actor/Player/PlayerObjectKandelaar.hpp"

#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::hasKandelaarOut()
{
    return mPlayer->hasKandelaarOut();
}

bool PlayerObject::hasKandelaarOut()
{
    s32 i = 0;
    while (mItemSlots[i].mItem != 0xC) {
        i++;
        if (i < 3) continue;
        return false;
    }
    if (!&mItemSlots[i] || (u16)mStateMgr->mState == 0x9C) return false;
    return true;
}
