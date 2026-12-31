void EnemyFallMaster::enterAirWait()
{
    mEnemyFlags |= 0x85;
    mGravity = 0.0f;
    mStateTimer.start(120);
    mIceReaction = 0;
    setFreezeFrames(-1, -1);
    changeAnim(3, -1, 0);
}
