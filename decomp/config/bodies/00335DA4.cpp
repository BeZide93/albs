MojPushPull::MojPushPull(ActorParam* param)
    : PushPullActor(param),
      mModel(NULL),
      mAnimator(NULL),
      mShadow(createShadow(0)),
      mTopBody(new CollisionBody()),
      mTopShape(createShape(1)),
      mCurrentRoom(0),
      mHitCooldown(0),
      mIsFalling(false),
      mHasAppeared(false),
      mIsFallSoundPending(false),
      mIsFallSoundPlayed(false),
      mHitDelegate(this, &MojPushPull::onHit),
      mBodyDelegate(this, &MojPushPull::onBodyContact),
      mOwnSweepDelegate(this, &MojPushPull::onSweepContact)
{

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "Gimos", mProfile->mModelResources[0]);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);
    AnimTrack* track = mAnimator->mTracks;
    if (track->mFrame != 1.0f) {
        track->mFrame = 1.0f;
        track->mIsFrameSet = true;
    }
    mAnimator->apply(mModel, 0);

    createShapes(0);
    createCollisionBody();
    mBodyShape->mAttribute = 0xA4;

    // Another body on top.
    sead::Vector3f topPosition = mPosition;
    topPosition.y += getShapeHalfSize(0, 1) * 2.0f;
    mTopShape->mPosition = topPosition;
    mTopShape->mAttribute = 0xA4;
    mTopShape->update();
    mTopBody->mShape = mTopShape;
    mTopBody->update();
    s32 ownerId = mId;
    mTopBody->setOwner(&ownerId);
    mTopBody->mRoom = param->mRoom;
    sCollisionMgr->addBody(mTopBody, 2);

    mMoveSpeed = 0.04f;
    mMinFacingDot = 0.7f;
    mMaxAxisAngle = sMojPushPullMaxAxisAngle;
    mHeightTolerance = 0.1f;
    mContactDelegate = (ContactDelegate*)&mBodyDelegate;
    mSweepDelegate = (ContactDelegate*)&mOwnSweepDelegate;
    if (getActorId() == cActorId_MojPushPullLowralStatue && sMapMgr != NULL) mCurrentRoom = sMapMgr->getCurrentRoom();
    mContactOptions |= 1;

    mStateMachine.initialize(this, 6);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojPushPull::enterWait, &MojPushPull::executeWait, &MojPushPull::exitWait);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojPushPull::enterMove, &MojPushPull::executeMove, NULL);
    mStateMachine.registerState(cState_Revert, "cState_Revert", &MojPushPull::enterRevert, &MojPushPull::executeRevert, NULL);
    mStateMachine.registerState(cState_Valley, "cState_Valley", &MojPushPull::enterValley, &MojPushPull::executeValley, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojPushPull::enterAppear, &MojPushPull::executeAppear, NULL);
    mStateMachine.registerState(cState_Slope, "cState_Slope", &MojPushPull::enterSlope, &MojPushPull::executeSlope, NULL);
    mStateMachine.change(cState_Wait);

    mModel->mFlags |= 0x40000000;
    makeRotation(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
    mShadow->setPosition(&mPosition);
}
