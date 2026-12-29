bool PlayerStateMgr::startWarpFloorOut(StageLocation* location, s32 warpFloorId)
{
    if (mPlayer->isDead() || !canLeave(false)) return false;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_WarpFloorOut);
    if (arg == NULL) return false;
    arg->mActorId = warpFloorId;
    arg->mWarpsInStage = false;
    mWarpLocation.mCourse = location->mCourse;
    mWarpLocation.mStage = location->mStage;
    mWarpLocation.mEntrance = location->mEntrance;
    mWarpLocation.mHasEntrance = location->mEntrance >= 0;
    return true;
}
