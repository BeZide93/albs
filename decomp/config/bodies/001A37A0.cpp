static void setFrame(AnimTrack* track, f32 frame)
{
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
}

EnemyEyegore::EnemyEyegore(ActorParam* param)
    : EnemyBase(param, &sEnemyEyegoreParam),
      mGuardHitAttr(getHitAttr(1)),
      mGuardShape(createShape(0)),
      mGuardBody(new CollisionBody()),
      mWalkTimer(0xFFFF),
      mWaitTimer(0xFFFF),
      mHitCounter(0xFFFF),
      mCollideDelegate(this, &EnemyEyegore::onCollide),
      mOwnGuardDelegate(this, &EnemyEyegore::onGuardContact),
      mTouchDelegate(this, &EnemyEyegore::onTouch),
      mSquashTimer(0),
      mGuardCooldown(0),
      mHasWalked(false)
{
    mJointCallback.mOwner = this;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mAxis = 0;
    mJointCallback.mAngle = 0;
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;

    createAnim(9);
    for (s32 i = 0; i < 9; i++) addAnim(i, sEnemyEyegoreAnimNames[i]);
    startAnim();
    playAnim(0, -1, 0);
    mEnemyFlags &= ~0x200;

    createMaterialAnim(1);
    addMaterialAnim(0, "Eyegore");
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    if (getActorId() == cActorId_EnemyRedEyegore) {
        setMaterialAnimFrame(2.0f);
    } else if (getActorId() == cActorId_EnemyBlueEyegore) {
        setMaterialAnimFrame(1.0f);
    } else {
        setMaterialAnimFrame(0.0f);
    }
    updateMaterialAnim(1);

    mEyeMaskAnimator = new Animator(1, sEmptyString, 1);
    mEyeMaskAnimator->loadResource(0, "Eyegore_EyeMsk", mProfile->mModelResources[0]);
    mEyeMaskAnimator->bind(0, mModel);
    mEyeMaskAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mEyeMaskAnimator->play(&request);
    mEyeMaskAnimator->mTracks->mSpeed = 0.0f;
    if (mArgs[2] == 1) {
        setFrame(mEyeMaskAnimator->mTracks, 1.0f);
    } else {
        setFrame(mEyeMaskAnimator->mTracks, 0.0f);
    }
    mEyeMaskAnimator->apply(mModel, 0);

    s32 chestJoint = mModel->findJoint("chest");
    if (chestJoint != 0xFFFF) {
        mJointCallback.mChestJoint = chestJoint;
        mModel->mSkeletonState->mTransforms[chestJoint].mFlags |= 0x10;
    }
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    mSwings.init(2, &sEnemyEyegoreSwingAmplitude, &sEnemyEyegoreSwingMaxStep, 0.9f, 0.7f, &sEnemyEyegoreSwingMinStep, &sEnemyEyegoreSwingStopAmplitude);
    mJointCallback.mAxis = 2;
    updateModel(NULL, 0);
    if (mArgs[2] == 1) {
        mEventPlayer.setVariation(1);
    } else {
        mEventPlayer.setVariation(0);
    }
    mHitCounter.start(3);

    mStateMachine.initialize(this, 7);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.registerState(0, "cState_Wait", &EnemyEyegore::enterWait, &EnemyEyegore::executeWait, NULL);
    mStateMachine.registerState(1, "cState_EyeOpen", &EnemyEyegore::enterEyeOpen, &EnemyEyegore::executeEyeOpen, NULL);
    mStateMachine.registerState(2, "cState_Walk", &EnemyEyegore::enterWalk, &EnemyEyegore::executeWalk, NULL);
    mStateMachine.registerState(3, "cState_Turn", &EnemyEyegore::enterTurn, &EnemyEyegore::executeTurn, NULL);
    mStateMachine.registerState(4, "cState_EyeClose", &EnemyEyegore::enterEyeClose, &EnemyEyegore::executeEyeClose, NULL);
    mStateMachine.registerState(5, "cState_Reaction", &EnemyEyegore::enterReaction, &EnemyEyegore::executeReaction, NULL);
    mStateMachine.registerState(6, "cState_Die", &EnemyEyegore::enterDie, &EnemyEyegore::executeDie, NULL);

    f32 halfHeight = getShapeHalfSize(0, 1);
    mGuardShape->mPosition.x = mPosition.x;
    mGuardShape->mPosition.y = halfHeight + mPosition.y;
    mGuardShape->mPosition.z = mPosition.z;
    mGuardShape->update();
    mGuardBody->mShape = mGuardShape;
    s32 id = mId;
    mGuardBody->setOwner(&id);
    mGuardBody->mRoom = mRoom;
    sCollisionMgr->addBody(mGuardBody, 3);
    mGuardBody->mTouchDelegate = (TouchDelegate*)&mTouchDelegate;

    mEnemyFlags |= 0x8800;
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    setDieKnockBack(5, 6, -1, 0.23f, 0.03f, 22, false, 0x7FFF);
    setLaunchAnim(8, -1);
    mStunAnim = 7;
    mStunSwing = -1;
    mFloatsWhileStunned = false;
    setFallAnim(8);
    setExtraSphere(&sEnemyEyegoreExtraOffset, 0, 0.6f);
    mBody2Size.x = mBody2Size.y = mBody2Size.z = 0.6f;
    mBody2Offset = sEnemyEyegoreExtraOffset;
    mStateMachine.change(0);
}
