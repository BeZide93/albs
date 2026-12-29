void PlayerStateMgr::startBroomRide(s32 mapleId)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_BroomRide);
    if (arg != NULL) arg->mActorId = mapleId;
}
