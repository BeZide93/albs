#include "Actor/AreaLoad.hpp"
#include "Actor/Player/PlayerDemoArg.hpp"
#include "Actor/Player/PlayerStateId.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Types.hpp"

bool PlayerStateMgr::startWarpSagesOut(StageLocation* location)
{
    if (mPlayer->isDead() || !canLeave(false)) return false;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_WarpSagesOut);
    if (arg == NULL) return false;
    arg->mActorId = 0;
    arg->mWarpsInStage = false;
    mWarpLocation.mCourse = location->mCourse;
    mWarpLocation.mStage = location->mStage;
    mWarpLocation.mEntrance = location->mEntrance;
    mWarpLocation.mHasEntrance = location->mEntrance >= 0;
    return true;
}
