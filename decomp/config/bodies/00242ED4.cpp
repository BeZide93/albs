// As AnimRequest's constructor does it for the first animation, with ten frames of blending.
static void playFirst(Animator* animator)
{
    AnimRequest request;
    request.mTrackNumMax = 3;
    request.mTracks = request.mTrackBuffer;
    request.mBlendFrames = 10;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    AnimRequestTrack& track = request.mTracks[0];
    track.mAnim = 0;
    track.mStartFrame = 0.0f;
    track.mSpeed = 1.0f;
    track.mEndFrame = -1.0f;
    track.mWeight = 1.0f;
    track.mLoops = -1;
    animator->play(&request);
}

static void setFrame(Animator* animator, f32 frame)
{
    AnimTrack* track = animator->mTracks;
    if (track->mFrame != frame) {
        track->mFrame = frame;
        track->mIsFrameSet = true;
    }
}

static void placeBody(CollisionBody* body, ActorParam* param, sead::Vector3f* position, s32 ownerId, s32 room)
{
    sead::Matrix33f rotation;
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    body->mModel->setRotation(&rotation);
    body->mModel->setPosition(position);
    body->mModel->setScale(&param->mScale);
    body->setOwner(&ownerId);
    body->mRoom = room;
    body->update();
    sCollisionMgr->addStaticBody(body, 2);
}

WaterModelBase::WaterModelBase(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mFlowAnimator(NULL),
      mFordAnimator(NULL),
      mSwitchAnimator(NULL),
      mClosedBody(NULL),
      mOpenBody(NULL),
      mFixedBody(NULL),
      mSplashPosition(param->mPosition),
      mWaitTimer(0xFFFF)
{
    mIsFlagInverted = param->mArgs[1] != 0;
    mFlags |= 2;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;

    mModel = createModel(1, 0, 0, true, 0, 0);
    mModel->setPriority(0x24);
    mFlowAnimator = new Animator(1, sEmptyString, 1);
    mFlowAnimator->loadResource(0, "WaterFlow", mProfile->mModelResources[0]);
    mFlowAnimator->createBuffers(-1, -1, NULL);
    playFirst(mFlowAnimator);
    if (getActorId() == cActorId_MojWaterModel1) {
        mFordAnimator = new Animator(1, sEmptyString, 1);
        mFordAnimator->loadResource(0, "dgn_WaterFordB1Nd", mProfile->mModelResources[0]);
        mFordAnimator->createBuffers(-1, -1, NULL);
        playFirst(mFordAnimator);
    }
    mSwitchAnimator = new Animator(1, sEmptyString, 1);
    mSwitchAnimator->loadResource(0, "switch", mProfile->mModelResources[0]);
    mSwitchAnimator->createBuffers(-1, -1, NULL);
    playFirst(mSwitchAnimator);
    mEventPlayer.mAnimator = mSwitchAnimator;
    mEventPlayer.unk34 = 1;

    if (getActorId() == cActorId_MojWaterModel1) {
        mClosedBody = new CollisionBody();
        mOpenBody = new CollisionBody();
        mFixedBody = new CollisionBody();
        mClosedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nd_1.kcl"));
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nd_2.kcl"));
        mFixedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nd_3.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel2) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Ne.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel3) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Nf.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel4) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowF1Sa.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel5) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Sa.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel6) {
        mClosedBody = new CollisionBody();
        mClosedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Ea.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel7) {
        mClosedBody = new CollisionBody();
        mClosedBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowB1Eb.kcl"));
    } else if (getActorId() == cActorId_MojWaterModel8) {
        mOpenBody = new CollisionBody();
        mOpenBody->loadModel(sead::FormatFixedSafeString<64>("Actor/WaterFlowF1Sb.kcl"));
    }
    if (mClosedBody != NULL) placeBody(mClosedBody, param, &mPosition, mId, mRoom);
    if (mOpenBody != NULL) placeBody(mOpenBody, param, &mPosition, mId, mRoom);
    if (mFixedBody != NULL) placeBody(mFixedBody, param, &mPosition, mId, mRoom);

    mStateMachine.initialize(this, 6);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.registerState(cState_Close, "cState_Close", &WaterModelBase::enterClose, &WaterModelBase::executeClose, NULL);
    mStateMachine.registerState(cState_WaitToOpen, "cState_WaitToOpen", &WaterModelBase::enterWaitToOpen, &WaterModelBase::executeWaitToOpen, NULL);
    mStateMachine.registerState(cState_ToOpen, "cState_ToOpen", &WaterModelBase::enterToOpen, &WaterModelBase::executeToOpen, NULL);
    mStateMachine.registerState(cState_Open, "cState_Open", &WaterModelBase::enterOpen, &WaterModelBase::executeOpen, NULL);
    mStateMachine.registerState(cState_WaitToClose, "cState_WaitToClose", &WaterModelBase::enterWaitToClose, &WaterModelBase::executeWaitToClose, NULL);
    mStateMachine.registerState(cState_ToClose, "cState_ToClose", &WaterModelBase::enterToClose, &WaterModelBase::executeToClose, NULL);
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted && !isFlagOn(0)) || mSwitchAnimator == NULL) {
        mStateMachine.change(cState_Open);
        if (mSwitchAnimator != NULL) setFrame(mSwitchAnimator, mSwitchAnimator->mTracks->mEndFrame);
    } else {
        mStateMachine.change(cState_Close);
        if (mSwitchAnimator != NULL) setFrame(mSwitchAnimator, 0.0f);
    }

    if (mFlowAnimator != NULL) {
        mFlowAnimator->update();
        mFlowAnimator->apply(mModel, 0);
    }
    if (mFordAnimator != NULL) {
        mFordAnimator->update();
        mFordAnimator->apply(mModel, 0);
    }
    if (mSwitchAnimator != NULL) {
        mSwitchAnimator->update();
        mSwitchAnimator->apply(mModel, 0);
    }
    mModel->updateMatrix();
    mModel->mFlags |= 0x40000000;
    makeRotation(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}
