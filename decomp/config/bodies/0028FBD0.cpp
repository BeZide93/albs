void PlayerStateMgr::startBroomTransferIn(s32 mapleId)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_BroomTransferIn);
    if (arg != NULL) arg->mActorId = mapleId;
}
