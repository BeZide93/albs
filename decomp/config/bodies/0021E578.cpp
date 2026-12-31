EnemyRopeBase::EnemyRopeBase(ActorParam* param)
    : EnemyRopeType(param, &sEnemyRopeParam),
      mDirection(0),
      mHasHitActor(false),
      mDirectionSelector(NULL),
      mAirFrames(0),
      mStartAngle(0),
      mTargetAngle(0),
      mEaseOutAngle(NULL),
      mWalkVelocity(sead::Vector3f::zero),
      mWalkAnim(0),
      mTurnSpeed(0.0f),
      mIsRunning(false)
{
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mEaseOutAngle = new EaseOutAngle(0.1f);

    createAnim(8);
    for (s32 i = 0; i < 8; i++) addAnim(i, sEnemyRopeAnimNames[i]);
    startAnim();
    playAnim(3, -1, false);
    setAnimSpeed(1.0f);
    f32 frame = sGlobalRandom->getU32((u32)mAnim->mTracks->mEndFrame);
    AnimTrack* track = mAnim->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }

    mStateMachine.initialize(this, 8);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 8;
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyRopeBase::enterFall, &EnemyRopeBase::executeFall, NULL);
    mStateMachine.registerState(cState_FallAnimWait, "cState_FallAnimWait", &EnemyRopeBase::enterFallAnimWait, &EnemyRopeBase::executeFallAnimWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyRopeBase::enterWalk, &EnemyRopeBase::executeWalk, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyRopeBase::enterWait, &EnemyRopeBase::executeWait, NULL);
    mStateMachine.registerState(cState_SwitchWait, "cState_SwitchWait", &EnemyRopeBase::enterSwitchWait, &EnemyRopeBase::executeSwitchWait, NULL);
    mStateMachine.registerState(cState_RotateWait, "cState_RotateWait", &EnemyRopeBase::enterRotateWait, &EnemyRopeBase::executeRotateWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyRopeBase::enterReaction, &EnemyRopeBase::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyRopeBase::enterDie, &EnemyRopeBase::executeDie, NULL);

    mBlockedDirections.initialize(1.1f, 0.04f);
    mDirectionSelector = new RandomSelector(4);
    if (param->mFlagNums[0] != 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_SwitchWait);
    } else {
        f32 height = mPosition.y - sMapMgr->getGroundHeightAt(&mPosition, -1);
        mStateMachine.change(height < getGravity() ? cState_Wait : cState_Fall);
    }

    setLaunchAnim(6, -1);
    mStunAnim = 5;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setKnockBackAnim(4, -1, 0x7FFF);
    setDieKnockBack(7, -1, -1, 0.3f, 0.0f, 12, false, 0x7FFF);
    setSandPillarAnims(6, 6);
    mEnemyFlags |= 0x8000;
}
