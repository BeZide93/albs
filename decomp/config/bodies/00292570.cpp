bool PlayerStateMgr::startItemGetB()
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_ItemGetB;
        arg->mHoldsSword = false;
    }
    return true;
}
