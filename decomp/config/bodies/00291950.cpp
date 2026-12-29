bool PlayerStateMgr::startWarpHoleOut(StageLocation* location, s32 warpHoleId)
{
    if (mPlayer->isDead() || !canLeave(false)) return false;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_WarpHoleOut);
    if (arg == NULL) return false;
    arg->mActorId = warpHoleId;
    mWarpLocation.mCourse = location->mCourse;
    mWarpLocation.mStage = location->mStage;
    mWarpLocation.mEntrance = location->mEntrance;
    mWarpLocation.mHasEntrance = location->mEntrance >= 0;
    return true;
}
