void EnemyJellyGiibo::enterMove()
{
    sead::Vector3f* playerPosition = Actor::getPlayerPosition();
    f32 height = playerPosition->y - mPosition.y;
    if (!(height > 0.0f)) height = -height;
    if (height < 0.5f) {
        sead::Vector3f toPlayer;
        toPlayer.setSub(*playerPosition, mPosition);
        mTargetAngle = angleOf(toPlayer);
    } else {
        mTargetAngle = sPadMgr->mRandom.getU32();
    }
    mMoveAngle = mTargetAngle;
    setVelocity(mMoveAngle, 0.03f);
    mMoveFrames = sPadMgr->mRandom.getU32(60) + 120;
}
