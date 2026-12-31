bool PlayerStateMgr::startWaitAnim()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_Wait;
        arg->mHoldsSword = false;
    }
    return true;
}
