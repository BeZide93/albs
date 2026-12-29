EnemyGapura::EnemyGapura(ActorParam* param)
    : EnemyBase(param, &sEnemyGapuraParam),
      mDirection(1),
      mHasHitActor(false),
      mDirectionSelector(NULL),
      mLastPosition(sead::Vector3f::zero),
      mHomePosition(mPosition),
      mTargetAngle(0),
      mEaseOutAngle(NULL),
      mIsApproachingPlayer(false),
      mTurnsRight(false),
      mIsFirstWait(true),
      mAttackSpeed(0.0f),
      mModelHeight(0.0f)
{
    mVelocity.x = mVelocity.y = mVelocity.z = 0.0f;

    createAnim(19);
    for (s32 i = 0; i < 19; i++) addAnim(i, sEnemyGapuraAnimNames[i]);
    startAnim();
    playAnim(0, -1, 0);
    setAnimSpeed(1.0f);
    f32 frame = sGlobalRandom->getU32((u32)mAnim->mTracks->mEndFrame);
    AnimTrack* track = mAnim->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }

    mStateMachine.initialize(this, 11);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 11;
    mStateMachine.registerState(cState_WalkSt, "cState_WalkSt", &EnemyGapura::enterWalkSt, &EnemyGapura::executeWalkSt, NULL);
    mStateMachine.registerState(cState_WalkMd, "cState_WalkMd", &EnemyGapura::enterWalkMd, &EnemyGapura::executeWalkMd, NULL);
    mStateMachine.registerState(cState_WalkEd, "cState_WalkEd", &EnemyGapura::enterWalkEd, &EnemyGapura::executeWalkEd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyGapura::enterWait, &EnemyGapura::executeWait, NULL);
    mStateMachine.registerState(cState_AttackPlayerSt, "cState_AttackPlayerSt", &EnemyGapura::enterAttackPlayerSt, &EnemyGapura::executeAttackPlayerSt, NULL);
    mStateMachine.registerState(cState_AttackPlayerMd, "cState_AttackPlayerMd", &EnemyGapura::enterAttackPlayerMd, &EnemyGapura::executeAttackPlayerMd, NULL);
    mStateMachine.registerState(cState_AttackPlayerEd, "cState_AttackPlayerEd", &EnemyGapura::enterAttackPlayerEd, &EnemyGapura::executeAttackPlayerEd, NULL);
    mStateMachine.registerState(cState_RotateSt, "cState_RotateSt", &EnemyGapura::enterRotateSt, &EnemyGapura::executeRotateSt, NULL);
    mStateMachine.registerState(cState_Rotate, "cState_Rotate", &EnemyGapura::enterRotate, &EnemyGapura::executeRotate, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyGapura::enterReaction, &EnemyGapura::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyGapura::enterDie, &EnemyGapura::executeDie, NULL);
    mStateMachine.change(cState_Wait);

    mBlockedDirections.initialize(mCollisionRadius, 0.12f);
    mDirectionSelector = new RandomSelector(4);
    mEaseOutAngle = new EaseOutAngle(1.0f / 24);
    setLaunchAnim(18, -1);
    mStunAnim = 15;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(14, -1, 0x7FFF);
    setFallAnim(18);
    mAttackWaitTimer.mTime = 180;
    mAttackWaitTimer.mDuration = 180;
    mAttackWaitTimer.mRate = 1.0f / 180;
}
