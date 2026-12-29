static void set(sead::Vector3f* out, f32 x, f32 y, f32 z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

MiniGameRSMgr::MiniGameRSMgr(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mAnimator(NULL),
      mHitFrames(0),
      mHitBallId(0),
      mStateFrames(0),
      mShotNum(0),
      mPotStreak(0),
      mMissNum(0),
      mFastShotNum(0),
      mHasSwung(false),
      mHasSwungInGame(false),
      mShape(createShape(0)),
      mWaitEvent(NULL),
      mTalkEvent(NULL),
      mIsEventPending(false),
      mIsTalkPending(false),
      mIsRestartRequested(false),
      mIsExitRequested(false),
      unk4E2(0)
{
    mScaleSpring.reset(1.0f);
    set(&mCameraTarget.mValue, 0.0f, 0.0f, 0.0f);
    set(&mCameraTarget.mVelocity, 0.0f, 0.0f, 0.0f);
    set(&mTargetUp, 0.0f, 1.0f, 0.0f);
    set(&mHitDirection, 0.0f, 1.0f, 0.0f);
    set(&mUp.mValue, 0.0f, 1.0f, 0.0f);
    set(&mUp.mVelocity, 0.0f, 0.0f, 0.0f);
    mCameraRequest[0] = 0;
    mCameraRequest[1] = 0;
    mOwnContactDelegate = MiniGameRSContactDelegate(this, &MiniGameRSMgr::onBallContact);

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(3, sEmptyString, 1);
    for (s32 i = 0; i < 3; i++) {
        mAnimator->loadResource_00169688(i, sMiniGameRSMgrAnimNames[i], mProfile->mModelResources[0]);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);

    // The camera behind Link, turned to the field.
    sMiniGameRSCameraParam.mDistance = 10.0f;
    sMiniGameRSCameraParam.mFovy = 40.0f;
    sMiniGameRSCameraParam.mAngleX = 0x4FA4FA4;
    sMiniGameRSCameraParam.mAtOffset.x = -1.0f;
    sMiniGameRSCameraParam.mAtOffset.y = 2.0f;
    sMiniGameRSCameraParam.mAtOffset.z = -2.75f;
    sMiniGameRSCameraParam.mStereoParam.mLevelDistance = 5.0f;
    sMiniGameRSCameraParam.mStereoParam.mFactor = 0.4f;
    sead::Vector3f target;
    target.setAdd(*sPlayerMgr->mPlayerPosition, sMiniGameRSCameraOffset);
    mCameraTarget.mValue = target;
    sead::Vector3f limit = {-1.0f, 0.0f, -1.0f};
    sCameraMgr->mCamera->moveTo((CameraRequest*)&mCameraRequest, &mCameraTarget.mValue, &sMiniGameRSCameraParam, 0, 0, &limit);

    changeState(cMiniGameRSState_Init);
    updateModel();
    mShape->mPosition = mPosition;
    mShape->update();

    mWaitEvent = new WaitEvent(mId, 0);
    mEndLabel.mStringTop = "FieldDark_2A_GameMaster_End_00";
    mTalkEvent = new TalkEvent();
    mActionDelegate = MiniGameRSActionDelegate(this, &MiniGameRSMgr::updateAction);
    mTalkEvent->mFlowPlayer.mEventHandler = &mActionDelegate;
    mBranchDelegate = MiniGameRSBranchDelegate(this, &MiniGameRSMgr::evaluateBranch);
    mTalkEvent->mFlowPlayer.mBranchHandler = (FlowBranchHandler*)&mBranchDelegate;
    registerEventReceiver();
    sPlayerMgr->setLowLifeSoundOff(true);
}
