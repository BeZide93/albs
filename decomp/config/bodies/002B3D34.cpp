static s32 randomAngle()
{
    return getRandom()->getU32();
}

void EnemySalamander::enterWalk00()
{
    const s32 degree = 0xB60B60;
    mMoveAngle = !mHasWalked && mArgs[1] >= 0 ? mArgs[1] * degree : randomAngle();
    mHasWalked = true;
    playAnim(1, -1, false);
    setAnimSpeed(1.0f);
    playMaterialAnim(0, false);
    setMaterialAnimSpeed(0.0f);
    setMaterialAnimFrame(0.0f);
    if (mFlameAnim != NULL) mFlameAnim->mTracks->mSpeed = 1.0f;
    mStateTimer.start(180 + getRandom()->getU32(120));
    mFireTimer.start(1);
    changeHitAttr(mDefaultHitAttr);
    mIsTurning = false;
}
