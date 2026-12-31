bool PlayerStateMgr::startSkyward()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_Skyward;
        arg->mHoldsSword = true;
    }
    return true;
}
