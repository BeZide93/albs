bool PlayerStateMgr::startWaitTriForce()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_WaitTriForce;
        arg->mHoldsSword = true;
    }
    return true;
}
