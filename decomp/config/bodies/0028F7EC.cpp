bool PlayerStateMgr::lieDown()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_DieEd;
        arg->mHoldsSword = false;
    }
    return true;
}
