EnemyHinoxCharge::EnemyHinoxCharge(ActorParam* param)
    : EnemyBase(param, &sEnemyHinoxChargeParam), mDirectionSelector(4), mEaseOutAngle(0.1f)
{
    AnimRequest animRequest;
    f32 x;
    mStateMachine.mOwner = NULL;
    mDirection = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    __aeabi_vec_ctor_nocookie_nodtor(&mBlockedDirections, (void*)&func_00323DEC, 16, 8);
    mBlockedDirections.mPositions = NULL;
    mBlockedDirections.mPositionNumMax = 0;
    mBlockedDirections.mFirstPosition = 0;
    mBlockedDirections.mPositionNum = 0;
    if (mBlockedDirections.mPositionBuffer) {
        mBlockedDirections.mPositions = &mBlockedDirections.mPositionBuffer[0];
        mBlockedDirections.mPositionNumMax = 0xA;
    }
    mBlockedDirections.mRadius = 0.0f;
    mBlockedDirections.mSpeed = 0.0f;
    mHasHitActor = false;
    mAirFrames = 0;
    mStartAngle = 0;
    mTargetAngle = 0;
    f32 x5 = sead::Vector3f::zero.x;
    f32 y = sead::Vector3f::zero.y;
    f32 z = sead::Vector3f::zero.z;
    mWalkAnim = 0;
    mWalkVelocity.x = x5;
    mWalkVelocity.y = y;
    mWalkVelocity.z = z;
    mTurnSpeed = 0.0f;
    mWalkStartPosition = *&sead::Vector3f::zero;
    mRunVelocity = *&sead::Vector3f::zero;
    f32 y2 = sead::Vector3f::zero.y;
    f32 z2 = sead::Vector3f::zero.z;
    mTargetPosition.x = sead::Vector3f::zero.x;
    mTargetPosition.y = y2;
    mTargetPosition.z = z2;
    mColorAnim = NULL;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    void* p2 = operator new(0xA8);
    void* p3 = p2;
    if (p3) {
        new (p3) Animator(1, sEmptyString.cstr(), 1);
        p2 = p3;
    }
    mColorAnim = (Animator*)p2;
    mColorAnim->loadResource(0, sEnemyHinoxChargeMaterialAnimNames[0], mProfile->mModelResources[0]);
    mColorAnim->createBuffers(-1, -1, NULL);
    createAnim(8);
    for (s32 i = 0; i < 8; i++) {
        addAnim(i, sEnemyHinoxChargeAnimNames[i]);
    }
    startAnim();
    playAnim(0, -1, 0);
    setAnimSpeed(1.0f);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 0xA;
    mStateMachine.initialize(this, 10);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &EnemyHinoxCharge::enterFall, &EnemyHinoxCharge::executeFall, NULL);
    mStateMachine.registerState(cState_RunSt, "cState_RunSt", &EnemyHinoxCharge::enterRunSt, &EnemyHinoxCharge::executeRunSt, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyHinoxCharge::enterWalk, &EnemyHinoxCharge::executeWalk, NULL);
    mStateMachine.registerState(cState_RunEd, "cState_RunEd", &EnemyHinoxCharge::enterRunEd, &EnemyHinoxCharge::executeRunEd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyHinoxCharge::enterWait, &EnemyHinoxCharge::executeWait, NULL);
    mStateMachine.registerState(cState_RotateWait, "cState_RotateWait", &EnemyHinoxCharge::enterRotateWait, &EnemyHinoxCharge::executeRotateWait, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyHinoxCharge::enterReaction, &EnemyHinoxCharge::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyHinoxCharge::enterDie, &EnemyHinoxCharge::executeDie, NULL);
    mStateMachine.registerState(cState_RunEd_PreRotate, "cState_RunEd_PreRotate", &EnemyHinoxCharge::enterRunEdPreRotate, &EnemyHinoxCharge::executeRunEdPreRotate, NULL);
    mStateMachine.registerState(cState_Standby, "cState_Standby", &EnemyHinoxCharge::enterStandby, &EnemyHinoxCharge::executeStandby, NULL);
    mBlockedDirections.initialize(1.7f, 0.04f);
    mStateMachine.change(cState_Standby);
    setEnabled(false);
    mPushRate = 0.4f;
    animRequest.mTrackNumMax = 3;
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mBlendFrames = 0xA;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mColorAnim->play(&animRequest);
}
