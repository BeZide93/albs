bool PlayerStateMgr::startKinStaAbsorb()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_MMabsorb;
        arg->mHoldsSword = false;
    }
    return true;
}
