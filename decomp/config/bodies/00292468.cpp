bool PlayerStateMgr::endTelepathy(bool holdsSword)
{
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) {
        arg->mAnim = cPlayerAnim_Dance;
        arg->mHoldsSword = holdsSword;
    }
    return true;
}
