bool PlayerStateMgr::startSwordReplace(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_MSreplace;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}
