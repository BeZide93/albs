bool PlayerStateMgr::startBoyoyon(s32 angle, f32 speed)
{
    if (mState != cPlayerState_DashShot) return false;
    PlayerDamageArg* arg = (PlayerDamageArg*)mCurrentState->changeState(cPlayerState_DamageBoyoyon);
    if (arg == NULL) return false;
    arg->mAngle = angle;
    arg->mSpeed = speed;
    arg->mIsBlinkOff = false;
    arg->mCanFlutter = false;
    arg->mIsHarmless = true;
    mModel->mScaleRate = 1.0f;
    return true;
}
