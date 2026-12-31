bool PlayerStateMgr::startPullSword(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_MSdraw;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}
