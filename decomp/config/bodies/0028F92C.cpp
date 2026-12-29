void PlayerStateMgr::turnBack()
{
    if ((mMover->mGround.mCodes & 0x80) && mMover->mGround.mMaterial == cMaterial_Water) return;
    PlayerDemoArg* arg = (PlayerDemoArg*)mCurrentState->changeState(cPlayerState_OneAnm);
    if (arg != NULL) arg->mAnim = cPlayerAnim_TurnBack;
}
