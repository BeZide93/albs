bool PlayerStateMgr::startTelepathy(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_WaitTelepathy;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}
