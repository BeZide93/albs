void EnemyBuzzBlob::enterWalk()
{
    mEnemyFlags |= 0x30;
    mTurnDirection = (getRandom()->getU32() & 2) - 1;
    mTimer.start(getRandom()->getU32(100) + 240);
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mStep = mTurnDirection != 0 ? 2 : 0;
    mTurnTimer.start(getRandom()->getU32(140) + 100);
    changeAnim(2, -1, 0);
}
