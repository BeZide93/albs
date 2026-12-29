extern const s32 cActorId_EnemyWirtBody;
extern const s32 cActorId_EnemyWirtShield;
extern const s32 cActorId_EnemyUraWirtBody;
extern const s32 cActorId_EnemyUraWirtShield;
extern ActorMgr* sActorMgr;
extern sead::HeapMgr* sHeapMgr;
extern const s32 sLowerRingAngleOffset;
extern const s32 sMiddleRingAngleOffset;
extern const s32 sUpperRingAngleOffset;
extern sead::SafeString sEmptyString;
extern sead::SafeString sEnemyWirtBodyAnimNames[13];
extern sead::SafeString sEnemyWirtBodyMaterialAnimNames[1];
extern sead::Vector3f sWirtAppearCameraOffset;
extern sead::Vector3f sWirtHitOffset;
extern sead::Vector3f sWirtSunkenModelOffset;

// The callback then says how the joint lies.
static void findCallbackJoint(s32* outJoint, ActorModel* model, const char* name)
{
    s32 joint = model->findJoint(name);
    if (joint == 0xFFFF) return;
    *outJoint = joint;
    model->mSkeletonState->mTransforms[joint].mFlags |= 0x10;
}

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

static Animator* makeAnimator(ActorProfile* profile, ActorModel* model, const char* name)
{
    Animator* animator = new Animator(1, sEmptyString, 1);
    animator->loadResource(0, name, profile->mModelResources[0]);
    animator->bind(0, model);
    animator->createBuffers(-1, -1, NULL);
    playFirst(animator);
    return animator;
}

// ActorParam's constructor, which the game has inside here.
static void construct(ActorParam* param)
{
    param->mAngleX = 0;
    param->mAngleY = 0;
    param->mAngleZ = 0;
    param->mPlacementType = 0;
    param->mParentId = 0;
    (s32&)param->unk2C0 = 0;
    param->reset();
}

EnemyWirtBody::EnemyWirtBody(ActorParam* param)
    : EnemyBase(param, &sEnemyWirtBodyParam),
      mOwnHitDelegate(this, &EnemyWirtBody::onHit),
      mBossEvent(this, true, &EnemyWirtBody::startDie),
      mTimer(0xFFFF),
      mAttackCounter(0xFFFF),
      mLaserRoundCounter(0xFFFF),
      unkA94(0xFFFF)
{
    mAnimHeap.mHeap = NULL;
    for (s32 i = 0; i < 15; ++i) mShieldIds[i] = 0;
    mStateMachine.mOwner = NULL;
    mJointCallback.mOwner = this;
    mJointCallback.mRootJoint = -1;
    mJointCallback.mEyeJoint = -1;
    mJointCallback.mUpperEyelidJoint = -1;
    mJointCallback.mLowerEyelidJoint = -1;
    mJointCallback.mUpperEyelidAngle = 0;
    mJointCallback.mLowerEyelidAngle = 0;
    mSecondHitAttr = NULL;
    mTransformAnimator = NULL;
    mDieAnimator = NULL;
    mWaterAnimator = NULL;
    mRootShadow = NULL;
    mTargetRoundAngle = 0;
    mRoundAngle = 0;
    mRoundSpeed = 0;
    mTurnSpeed = 0;
    (s32&)unkAC4 = 0;
    mShieldAngle = 0;
    mLowerRingAngle = 0;
    mMiddleRingAngle = 0;
    mUpperRingAngle = 0;
    (s32&)unkAD8 = 0;
    mEyeAngle = 0;
    mUpperEyelidAngle = 0;
    mLowerEyelidAngle = 0;
    mEyelidRate = 0.0f;
    mShieldNum = 0;
    mCurrentModelOffset.x = 0.0f;
    mCurrentModelOffset.y = 0.0f;
    mCurrentModelOffset.z = 0.0f;
    mLaserEffect.mEvent = NULL;
    mWobbleTimer = 0;
    mIncreasesRoundAngle = false;
    mIsGravityOff = false;
    mIsRaised = false;
    unkD07[0] = 0;
    mLooksAtPlayer = false;
    mIsVulnerable = false;
    mIsSecondHalf = false;
    mAreEyelidsTurned = false;

    sead::Vector3f cameraTarget;
    cameraTarget.setAdd(mPosition, sWirtAppearCameraOffset);
    mAppearCameraTarget = cameraTarget;
    mBossEvent.mCameraMode = cBossCameraMode_Target;
    mBossEvent.mCameraTarget = &mAppearCameraTarget;

    if (mModel != NULL) mModel->mBoundRadius = 20.0f;
    if (mProfile != NULL && mProfile->mShapeTable.hasShadow(0) && mProfile->mShapeTable.getShadow(0) != NULL) {
        mRootShadow = createShadow(0);
        if (mRootShadow != NULL) mParts.addShadow(mRootShadow);
    }
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    mAnimHeap.create(false);

    findCallbackJoint(&mJointCallback.mRootJoint, mModel, "skl_root");
    findCallbackJoint(&mJointCallback.mEyeJoint, mModel, "eye");
    findCallbackJoint(&mJointCallback.mUpperEyelidJoint, mModel, "eyelid_up");
    findCallbackJoint(&mJointCallback.mLowerEyelidJoint, mModel, "eyelid_down");
    mEyeAngle = 0;
    mUpperEyelidAngle = 0;
    mLowerEyelidAngle = 0;
    mJointCallback.mUpperEyelidAngle = 0;
    mJointCallback.mLowerEyelidAngle = 0;
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    mCurrentModelOffset = sWirtSunkenModelOffset;
    mModelOffset = mCurrentModelOffset;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    createAnim(13);
    for (s32 i = 0; i < 13; ++i) addAnim(i, sEnemyWirtBodyAnimNames[i]);
    startAnim();
    playAnim(0, -1, 0);
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyWirtBodyMaterialAnimNames[0]);
    startMaterialAnim();
    setMaterialAnimSpeed(0.0f);
    setMaterialAnimFrame(getMaterialAnimFrameMax() * 0.5f);

    mTransformAnimator = makeAnimator(mProfile, mModel, "transform");
    mTransformAnimator->mTracks->mSpeed = 0.0f;
    mDieAnimator = makeAnimator(mProfile, mModel, "end_st");
    mDieAnimator->mTracks->mSpeed = 0.0f;
    mWaterAnimator = makeAnimator(mProfile, mModel, "water");
    for (s32 i = 0; i < 15; ++i) mShieldSlots[i] = -1;
    updateModel(NULL, 0);

    mRoundAngle = 0x80000000;
    mTargetRoundAngle = 0x80000000;
    mTargetPosition.x = 0.0f;
    mTargetPosition.y = 0.0f;
    mTargetPosition.z = 0.0f;
    mTargetPosition.setAdd(mTargetPosition, mStartPosition);
    mPosition = mTargetPosition;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mKnockBackVelocity.x = 0.0f;
    mKnockBackVelocity.y = 0.0f;
    mKnockBackVelocity.z = 0.0f;
    mStartAttackOffset = mAttackOffset;
    sead::Vector3f hitOffset;
    hitOffset.setAdd(mStartAttackOffset, sWirtHitOffset);
    mAttackOffset = hitOffset;
    mAttackShape->mFlags |= 0x8000;
    mAttackShape->mFlags |= 0x100000;

    if (getActorId() == cActorId_EnemyWirtBody) {
        u8 color[] = { 255, 80, 85, 200 };
        setPulseColor((PulseColor*)color);
    }
    setPulseFrames(10, 20, 40);
    setFastPulseFrames(10, 15, 5);

    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 21;
    mStateMachine.initialize(this, 21);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &EnemyWirtBody::enterHide, &EnemyWirtBody::executeHide, &EnemyWirtBody::exitHide);
    mStateMachine.registerState(cState_AppearPre, "cState_AppearPre", &EnemyWirtBody::enterAppearPre, &EnemyWirtBody::executeAppearPre, &EnemyWirtBody::exitAppearPre);
    mStateMachine.registerState(cState_AppearMain, "cState_AppearMain", &EnemyWirtBody::enterAppearMain, &EnemyWirtBody::executeAppearMain, &EnemyWirtBody::exitAppearMain);
    mStateMachine.registerState(cState_AppearPost, "cState_AppearPost", &EnemyWirtBody::enterAppearPost, &EnemyWirtBody::executeAppearPost, &EnemyWirtBody::exitAppearPost);
    mStateMachine.registerState(cState_EventStop, "cState_EventStop", &EnemyWirtBody::enterEventStop, &EnemyWirtBody::executeEventStop, &EnemyWirtBody::exitEventStop);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyWirtBody::enterWait, &EnemyWirtBody::executeWait, NULL);
    mStateMachine.registerState(cState_Round, "cState_Round", &EnemyWirtBody::enterRound, &EnemyWirtBody::executeRound, NULL);
    mStateMachine.registerState(cState_ToSecond, "cState_ToSecond", &EnemyWirtBody::enterToSecond, &EnemyWirtBody::executeToSecond, &EnemyWirtBody::exitToSecond);
    mStateMachine.registerState(cState_AttackReady, "cState_AttackReady", &EnemyWirtBody::enterAttackReady, &EnemyWirtBody::executeAttackReady, NULL);
    mStateMachine.registerState(cState_AttackShot, "cState_AttackShot", &EnemyWirtBody::enterAttackShot, &EnemyWirtBody::executeAttackShot, NULL);
    mStateMachine.registerState(cState_AttackRecovery, "cState_AttackRecovery", &EnemyWirtBody::enterAttackRecovery, &EnemyWirtBody::executeAttackRecovery, NULL);
    mStateMachine.registerState(cState_AttackWait, "cState_AttackWait", &EnemyWirtBody::enterAttackWait, &EnemyWirtBody::executeAttackWait, NULL);
    mStateMachine.registerState(cState_ToJump, "cState_ToJump", &EnemyWirtBody::enterToJump, &EnemyWirtBody::executeToJump, NULL);
    mStateMachine.registerState(cState_Tame, "cState_Tame", &EnemyWirtBody::enterTame, &EnemyWirtBody::executeTame, NULL);
    mStateMachine.registerState(cState_Jump, "cState_Jump", &EnemyWirtBody::enterJump, &EnemyWirtBody::executeJump, &EnemyWirtBody::exitJump);
    mStateMachine.registerState(cState_Ground, "cState_Ground", &EnemyWirtBody::enterGround, &EnemyWirtBody::executeGround, &EnemyWirtBody::exitGround);
    mStateMachine.registerState(cState_ToLaser, "cState_ToLaser", &EnemyWirtBody::enterToLaser, &EnemyWirtBody::executeToLaser, NULL);
    mStateMachine.registerState(cState_LaserReady, "cState_LaserReady", &EnemyWirtBody::enterLaserReady, &EnemyWirtBody::executeLaserReady, NULL);
    mStateMachine.registerState(cState_LaserShot, "cState_LaserShot", &EnemyWirtBody::enterLaserShot, &EnemyWirtBody::executeLaserShot, NULL);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyWirtBody::enterReaction, &EnemyWirtBody::executeReaction, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyWirtBody::enterDie, &EnemyWirtBody::executeDie, NULL);
    mStateMachine.change(cState_Hide);

    mEnemyFlags |= 0x68000;
    disablePush();
    mEnemyFlags &= ~0x1000000;
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    mSecondHitAttr = getHitAttr(1);

    for (s32 i = 0; i < 15; ++i) {
        mShieldOffsets[i].x = 0.0f;
        mShieldOffsets[i].y = 0.0f;
        mShieldOffsets[i].z = 0.0f;
    }
    mShieldAngle = mAngle;
    mLowerRingAngle = mShieldAngle + sLowerRingAngleOffset;
    mMiddleRingAngle = mShieldAngle + sMiddleRingAngleOffset;
    mUpperRingAngle = mShieldAngle + sUpperRingAngleOffset;
    updateShieldPositions(true);
    for (s32 i = 0; i < 10; ++i) {
        u32 memory[sizeof(ActorParam) / 4];
        ActorParam& shieldParam = *(ActorParam*)memory;
        construct(&shieldParam);
        shieldParam.reset();
        shieldParam.mPosition = mPosition;
        shieldParam.mAngleY = mAngle;
        bool isUra = getActorId() == cActorId_EnemyUraWirtBody;
        shieldParam.mProfile = ActorProfile::get(isUra ? cActorId_EnemyUraWirtShield : cActorId_EnemyWirtShield);
        shieldParam.mFlagKinds[0] = param->mFlagKinds[0];
        shieldParam.mFlagNums[0] = param->mFlagNums[0];
        shieldParam.mFlagKinds[1] = param->mFlagKinds[1];
        shieldParam.mFlagNums[1] = param->mFlagNums[1];
        shieldParam.mPlacementId = -1;
        shieldParam.mArgs[0] = param->mArgs[0];
        shieldParam.mArgs[1] = i;
        shieldParam.mParentId = mId;
        shieldParam.mRoom = mRoom;
        sActorMgr->requestSpawn(&shieldParam);
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
}
