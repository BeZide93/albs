static f32 abs(f32 value)
{
    return value > 0.0f ? value : -value;
}

void EnemyReaction::enterFall()
{
    enum { cFallKind_Valley, cFallKind_Water, cFallKind_Lava, cFallKind_SinkingSand };

    begin();
    mFlags = (mFlags & ~8) | 1;
    mEnemy->mStatus &= ~1;
    switch (mStateMachine.mState) {
    case cRT_FallToWater:
    case cRT_FallToWaterNoStruggle:
        mFallKind = cFallKind_Water;
        break;
    case cRT_FallToLava:
    case cRT_FallToLavaNoStruggle:
        mFallKind = cFallKind_Lava;
        break;
    case cRT_FallToSinkingSand:
    case cRT_FallToSinkingSandNoStruggle:
        mFallKind = cFallKind_SinkingSand;
        break;
    default:
        mFallKind = cFallKind_Valley;
        break;
    }
    mEnemy->mDeathKind = mFallKind;
    mEnemy->mViewDistanceSq = -1.0f;
    mTimer.start(30);
    mFallPitch = (mEnemy->mEnemyFlags & 0x800) != 0 ? mEnemy->mPitch : 0;
    mEnemy->mEnemyFlags |= 0x800;
    mEnemy->mPitchSpeed = 0;
    mEnemy->mAngleSpeed = 0;
    mFallStartHeight = mEnemy->mPosition.y;
    mFallFrames = 0;
    mEnemy->mLifeBeforeFall = mEnemy->mLife;
    if (mEnemy->mMoveKind != 5) mEnemy->disablePush();

    if (mFallKind == cFallKind_Water && abs(mFallGroundHeight) < 0.25f) {
        fallIntoWater(mEnemy);
        mFallShrinkTimer.start(12);
        mTimer.start(30);
        mEnemy->mFlags |= 2;
        mStep = 2;
        mFallMoveTimer.start(10);
    } else if (mStateMachine.mState == cRT_Fall || mStateMachine.mState == cRT_FallToWater) {
        mStep = 0;
        mFallMoveTimer.start(30);
    } else {
        mStep = 1;
        mTimer.start(45);
        mFallMoveTimer.start(10);
        if (mFallKind == cFallKind_Valley || (mFallKind != cFallKind_Lava && abs(mFallGroundHeight) > 2.5f)) mEnemy->playSE("SE_EN_FALL", NULL);
    }

    s32 frames = mFallMoveTimer.mDuration - mFallMoveTimer.mTime;
    mVelocity.x = (mFallPosition.x - mEnemy->mPosition.x) / frames;
    mVelocity.z = (mFallPosition.z - mEnemy->mPosition.z) / frames;

    mEnemy->getAnim();
    mEnemy->getAnimFrame();
    mEnemy->mIsAnimStarted = false;
    mDamage.mDamage = 0;
    switch (mFallKind) {
    case cFallKind_Water:
        notifyStart(cRT_FallToWater, 31, 0, 0);
        break;
    case cFallKind_Lava:
        notifyStart(cRT_FallToLava, 31, 0, 0);
        break;
    case cFallKind_SinkingSand:
        notifyStart(cRT_FallToSinkingSand, 31, 0, 0);
        break;
    default:
        notifyStart(cRT_Fall, 31, 0, 0);
        break;
    }
    if (mFallAnim >= 0) mEnemy->changeAnim(mFallAnim, 10, false);
    mEnemy->getAnim();
    mEnemy->getAnimFrame();
    mEnemy->pauseAttack();
}
