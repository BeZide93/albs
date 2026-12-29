// Links the blocks of a buffer into a list of free ones: each begins with a pointer to the next.
static void* linkBlocks(void* buffer, s32 blockSize, s32 num)
{
    u8* block = (u8*)buffer;
    for (s32 i = 0; i < num - 1; i++) *(void**)(block + i * blockSize) = block + (i + 1) * blockSize;
    *(void**)(block + (num - 1) * blockSize) = NULL;
    return buffer;
}

static Shadow* createShadow(Actor* actor)
{
    void* memory = operator new(0x20);
    return memory != NULL ? new (memory) Shadow(actor, 0) : NULL;
}

// Another shadow, below this joint.
static void addShadow(EnemyMediumGanon* ganon, const char* jointName)
{
    Shadow* shadow = createShadow(ganon);
    s32 joint = ganon->mModel->findJoint(jointName);
    if (ganon->mShadowNum >= ganon->mShadowNumMax) return;
    EnemyMediumGanonShadow* entry = (EnemyMediumGanonShadow*)ganon->mFreeShadows;
    if (entry != NULL) {
        ganon->mFreeShadows = *(void**)entry;
        entry->mJoint = joint;
        entry->mShadow = shadow;
    }
    if (ganon->mShadowNum < ganon->mShadowNumMax) ganon->mShadows[ganon->mShadowNum++] = entry;
}

// Lets the joint callback turn this joint.
static void enableCallback(EnemyMediumGanon* ganon, s32 joint)
{
    ganon->mModel->mSkeletonState->mTransforms[joint].mFlags |= 0x10;
    ganon->mModel->mJointCallback = (JointCallback*)&ganon->mJointCallback;
}

EnemyMediumGanon::EnemyMediumGanon(ActorParam* param)
    : EnemyBase(param, &sEnemyMediumGanonParam),
      mEvent(this, true, &EnemyMediumGanon::startDie),
      mWait(this),
      mArrowEventTimer(0xFFFF),
      unkB60(6, 1.0f),
      mLightChangeTimer(30, 1.0f),
      mLightSet(-1),
      mStep(0),
      mTridentJoint(-1),
      mHandJoint(-1),
      mWalkSpeed(0.0f),
      mAlpha(1.0f),
      mFlatShapeHalfHeight(0.0f),
      mGravity(getGravity()),
      mMoveStart(mStartPosition),
      mMoveTarget(mStartPosition),
      mWarpAwayBase(mStartPosition),
      mRecoilVelocity(sead::Vector3f::zero),
      mWallMoveStart(sead::Vector3f::zero),
      mWallMoveMiddle(sead::Vector3f::zero),
      mCameraFocus(mPosition),
      mCameraAddDistance(0.0f),
      unkC0C(sead::Vector3f::zero),
      mEdgeDistance(0.0f),
      mRecoilRate(0.0f),
      mStunStartLife(getLifeMax()),
      unkC24(0),
      mCameraStep(0),
      mCameraAngle(0),
      mTargetCameraAngle(0),
      unkC34(0),
      mCameraDistance(0.0f),
      mCameraStartDistance(0.0f),
      mCameraAt(sead::Vector3f::zero),
      mQuakeOffset(sead::Vector3f::zero),
      mQuakeAngle(0),
      mQuakeSpeed(0),
      mQuakeHeight(0.0f),
      mTargetQuakeHeight(0.0f),
      unkC80(0),
      unkC84(0),
      mTargetAngle(0),
      mFloatPhase(0),
      mTridentId(0),
      mGuardedArrowId(0),
      mEventArrowId(0),
      mCameraTagId(0),
      mBodyHitDelegate(this, &EnemyMediumGanon::onBodyHit),
      mBodyFilterDelegate(this, &EnemyMediumGanon::filterBodyHit),
      mFlatContactDelegate(this, &EnemyMediumGanon::onFlatContact),
      mWallCameraDelegate(this, &EnemyMediumGanon::updateWallCamera),
      mDieCameraDelegate(this, &EnemyMediumGanon::updateDie1stCamera),
      mArrowCameraDelegate(this, &EnemyMediumGanon::updateArrowCamera),
      mShadowNum(0),
      mShadowNumMax(0),
      mShadows(NULL),
      mFreeShadows(NULL),
      mShadowBuffer(NULL),
      mIsBallHit(false),
      mIsDodging(false),
      mWarpsInDark(false),
      mHasBlockedSword(false),
      unkD41(0),
      unkD42(0),
      mIsFloating(false),
      mHasGuardedArrow(false),
      mIsSecondBattle(false),
      mStageChangeStep(0),
      mSwingsRight(false),
      mPhase(0),
      mFloatHeight(2.0f),
      mFireTimer(0xFFFF),
      mFade(3),
      mFlatAnimator(NULL),
      mFlatLineAnimator(NULL),
      mFlatModel(NULL),
      mFlatTexture(NULL),
      mWallModel(NULL),
      mWallTextureOffset(0.0f),
      mWallTracer(NULL),
      mPrevWallPosition(mPosition),
      mWallPosition(mPosition),
      mWallTarget(mPosition),
      mPrevWallTarget(mPosition),
      mWallOutPosition(mPosition),
      mIsOnWall(false),
      mIsInWall(false),
      mWallJumpHeight(0.0f),
      mWallJumpSpeed(0.0f),
      mRunSpeed(0.0f),
      mWallSpeed(0.0f),
      mWalkPhase(0),
      mWaitAngle(0),
      mPlayerAngle(0),
      mIsFlatMirrored(false),
      mIsArrowInFront(false),
      mIsArrowBehind(false),
      mWall(0)
{
    mJointCallback.mOwner = this;
    mJointCallback.mModel = NULL;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mChestJoint = -1;
    mJointCallback.mAngle = 0;
    mJointCallback.mTargetAngle = 0;
    mJointCallback.mTargetActorId = 0;
    mJointCallback.mMode = 0;
    mJointCallback.mArmAngle = 0;
    mJointCallback.mTargetHeadRate = 0.7f;
    mJointCallback.mHeadRate = 0.7f;
    mShake.mSpring = sead::Vector3f::zero;
    mShake.mOffset = sead::Vector3f::zero;
    mShake.mVelocity = sead::Vector3f::zero;
    mShake.mAngle = 0;
    mBallIds[0] = 0;
    mBallIds[1] = 0;
    mRushEffect.mEvent = NULL;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mModelHeap.create(false);
    sead::Heap* modelHeap = mModelHeap.mHeap;
    sead::Heap* previousHeap = modelHeap != NULL ? sHeapMgr->setCurrentHeap(modelHeap) : cUnchanged;
    ModelResource* resource = mProfile->mModelResources[sEnemyMediumGanonParam.mModelIndex];
    s32 resourceIndex = sEnemyMediumGanonParam.mResourceIndex;
    if (resourceIndex < 0) resourceIndex = resource->findModelIndex(sEnemyMediumGanonParam.mResourceName);
    createModel(sEnemyMediumGanonParam.mModelFlags, sEnemyMediumGanonParam.mModelIndex, resourceIndex, sEnemyMediumGanonParam.mPartFlags);
    mJointCallback.mModel = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mGuardHitAttr = getHitAttr(1);
    if (mArgs[1] == 1) {
        setShapeAttribute(mBodyShape, 7, 0, 1);
        setShapeAttribute(mBody2Shape, 7, 0, 1);
        changeHitAttr(mGuardHitAttr);
        disableAttack();
        mIsSecondBattle = true;
        setLife(0x120);
        mAppearCameraDelegate = EnemyMediumGanonCameraDelegate(this, &EnemyMediumGanon::updateAppear2ndCamera);
        setMediumGanonBgm2nd();
    } else {
        mIsSecondBattle = false;
        sPlayerMgr->setWallInDisabled(true);
        s32 id = mId;
        spawnMediumGanonTrident(&mPosition, &id);
        mAppearCameraDelegate = EnemyMediumGanonCameraDelegate(this, &EnemyMediumGanon::updateAppear1stCamera);
        setMediumGanonBgm1st();
    }
    sPlayerMgr->setEscapeDisabled(true);
    mJointCallback.mTargetHeadRate = 1.0f;

    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    mFlatShape = createShape(1);
    mFlatShapeHalfHeight = getShapeHalfSize(1, 1);
    mFlatShape->mPosition.x = mWallPosition.x;
    mFlatShape->mPosition.y = mWallPosition.y + mFlatShapeHalfHeight;
    mFlatShape->mPosition.z = mWallPosition.z;
    mFlatShape->update();

    // room for 8 shadows, followed by the array of pointers to them
    u8* buffer = (u8*)operator new[](0x180, NULL, 4);
    if (buffer != NULL) {
        mFreeShadows = linkBlocks(buffer, 0x2C, 8);
        mShadowBuffer = buffer;
        ((sead::PtrArrayImpl*)&mShadowNum)->setBuffer(8, buffer + 0x160);
    }
    addShadow(this, "chest");
    addShadow(this, "arm_l1");
    addShadow(this, "arm_l2");
    addShadow(this, "wrist_l");
    addShadow(this, "arm_r1");
    addShadow(this, "arm_r2");
    addShadow(this, "wrist_r");
    for (s32 i = 0; i < 7; i++) {
        EnemyMediumGanonShadow* shadow = (u32)i < (u32)mShadowNum ? mShadows[i] : NULL;
        shadow->mOffset = sMediumGanonShadowParams[i * 3];
        shadow->mDirection = sMediumGanonShadowParams[i * 3 + 1];
        shadow->mScale = sMediumGanonShadowParams[i * 3 + 2];
    }
    for (EnemyMediumGanonShadow **it = mShadows, **end = mShadows + mShadowNum; it != end; it++) {
        EnemyMediumGanonShadow* entry = *it;
        entry->mShadow->mScale = sead::Vector3f::ones;
        entry->mShadow->updateScale2();
        mParts.addShadow(entry->mShadow);
    }
    createAnim(43);
    for (s32 i = 0; i < 43; i++) addAnim(i, sEnemyMediumGanonAnimNames[i]);
    startAnim();
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mMaterialAnimHeap.create(false);
    sead::Heap* materialAnimHeap = mMaterialAnimHeap.mHeap;
    previousHeap = materialAnimHeap != NULL ? sHeapMgr->setCurrentHeap(materialAnimHeap) : cUnchanged;
    createMaterialAnim(4);
    for (s32 i = 0; i < 4; i++) addMaterialAnim(i, sEnemyMediumGanonMaterialAnimNames[i]);
    startMaterialAnim();
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    s32 joint = mModel->findJoint("head");
    if (joint != 0xFFFF) {
        mJointCallback.mHeadJoint = joint;
        enableCallback(this, joint);
    }
    joint = mModel->findJoint("chest");
    if (joint != 0xFFFF) {
        mJointCallback.mChestJoint = joint;
        enableCallback(this, joint);
    }
    joint = mModel->findJoint("arm_r1");
    if (joint != 0xFFFF) {
        mJointCallback.mArmJoint = joint;
        enableCallback(this, joint);
    }
    joint = mModel->findJoint("trident");
    if (joint != 0xFFFF) mTridentJoint = joint;
    joint = mModel->findJoint("wrist_l");
    if (joint != 0xFFFF) mHandJoint = joint;
    joint = mModel->findJoint("skl_root");
    if (joint != 0xFFFF) mRootJoint = joint;
    updateModel(NULL, false);
    updateShapes();
    updateShadows();
    mWallRing.set(param->mRails[0], mPosition.y);
    mWarpAwayBase = mWallRing.mCenter;

    mStateMachine.initialize(this, 35);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 35;
    mStateMachine.registerState(cState_Appear1st, "cState_Appear1st", &EnemyMediumGanon::enterAppear1st, &EnemyMediumGanon::executeAppear1st, NULL);
    mStateMachine.registerState(cState_Appear2nd, "cState_Appear2nd", &EnemyMediumGanon::enterAppear2nd, &EnemyMediumGanon::executeAppear2nd, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyMediumGanon::enterWait, &EnemyMediumGanon::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &EnemyMediumGanon::enterWalk, &EnemyMediumGanon::executeWalk, NULL);
    mStateMachine.registerState(cState_Guard, "cState_Guard", &EnemyMediumGanon::enterGuard, &EnemyMediumGanon::executeGuard, NULL);
    mStateMachine.registerState(cState_AttackTsuki, "cState_AttackTsuki", &EnemyMediumGanon::enterAttackTsuki, &EnemyMediumGanon::executeAttackTsuki, &EnemyMediumGanon::exitAttackTsuki);
    mStateMachine.registerState(cState_AttackLongTsuki, "cState_AttackLongTsuki", &EnemyMediumGanon::enterAttackLongTsuki, &EnemyMediumGanon::executeAttackLongTsuki, &EnemyMediumGanon::exitAttackLongTsuki);
    mStateMachine.registerState(cState_AttackHarai, "cState_AttackHarai", &EnemyMediumGanon::enterAttackHarai, &EnemyMediumGanon::executeAttackHarai, &EnemyMediumGanon::exitAttackHarai);
    mStateMachine.registerState(cState_WarpToPlayer, "cState_WarpToPlayer", &EnemyMediumGanon::enterWarpToPlayer, &EnemyMediumGanon::executeWarpToPlayer, &EnemyMediumGanon::exitWarpToPlayer);
    mStateMachine.registerState(cState_WarpAway, "cState_WarpAway", &EnemyMediumGanon::enterWarpAway, &EnemyMediumGanon::executeWarpAway, &EnemyMediumGanon::exitWarpAway);
    mStateMachine.registerState(cState_WarpAway2nd, "cState_WarpAway2nd", &EnemyMediumGanon::enterWarpAway2nd, &EnemyMediumGanon::executeWarpAway2nd, &EnemyMediumGanon::exitWarpAway2nd);
    mStateMachine.registerState(cState_WarpAwayDark, "cState_WarpAwayDark", &EnemyMediumGanon::enterWarpAwayDark, &EnemyMediumGanon::executeWarpAwayDark, &EnemyMediumGanon::exitWarpAwayDark);
    mStateMachine.registerState(cState_ThrowTrident, "cState_ThrowTrident", &EnemyMediumGanon::enterThrowTrident, &EnemyMediumGanon::executeThrowTrident, &EnemyMediumGanon::exitThrowTrident);
    mStateMachine.registerState(cState_RallyWait, "cState_RallyWait", &EnemyMediumGanon::enterRallyWait, &EnemyMediumGanon::executeRallyWait, &EnemyMediumGanon::exitRallyWait);
    mStateMachine.registerState(cState_ShootBall, "cState_ShootBall", &EnemyMediumGanon::enterShootBall, &EnemyMediumGanon::executeShootBall, &EnemyMediumGanon::exitShootBall);
    mStateMachine.registerState(cState_PreHitBall, "cState_PreHitBall", &EnemyMediumGanon::enterPreHitBall, &EnemyMediumGanon::executePreHitBall, &EnemyMediumGanon::exitPreHitBall);
    mStateMachine.registerState(cState_HitBall, "cState_HitBall", &EnemyMediumGanon::enterHitBall, &EnemyMediumGanon::executeHitBall, &EnemyMediumGanon::exitHitBall);
    mStateMachine.registerState(cState_ShootMBall, "cState_ShootMBall", &EnemyMediumGanon::enterShootMBall, &EnemyMediumGanon::executeShootMBall, &EnemyMediumGanon::exitShootMBall);
    mStateMachine.registerState(cState_RallyMBall, "cState_RallyMBall", &EnemyMediumGanon::enterRallyMBall, &EnemyMediumGanon::executeRallyMBall, &EnemyMediumGanon::exitRallyMBall);
    mStateMachine.registerState(cState_ToWall, "cState_ToWall", &EnemyMediumGanon::enterToWall, &EnemyMediumGanon::executeToWall, &EnemyMediumGanon::exitToWall);
    mStateMachine.registerState(cState_WallIn, "cState_WallIn", &EnemyMediumGanon::enterWallIn, &EnemyMediumGanon::executeWallIn, &EnemyMediumGanon::exitWallIn);
    mStateMachine.registerState(cState_WallWaitFirst, "cState_WallWaitFirst", &EnemyMediumGanon::enterWallWaitFirst, &EnemyMediumGanon::executeWallWaitFirst, &EnemyMediumGanon::exitWallWaitFirst);
    mStateMachine.registerState(cState_WallWait2, "cState_WallWait2", &EnemyMediumGanon::enterWallWait2, &EnemyMediumGanon::executeWallWait2, &EnemyMediumGanon::exitWallWait2);
    mStateMachine.registerState(cState_WallWaitLast, "cState_WallWaitLast", &EnemyMediumGanon::enterWallWaitLast, &EnemyMediumGanon::executeWallWaitLast, &EnemyMediumGanon::exitWallWaitLast);
    mStateMachine.registerState(cState_WallSummons, "cState_WallSummons", &EnemyMediumGanon::enterWallSummons, &EnemyMediumGanon::executeWallSummons, &EnemyMediumGanon::exitWallSummons);
    mStateMachine.registerState(cState_WallAttack, "cState_WallAttack", &EnemyMediumGanon::enterWallAttack, &EnemyMediumGanon::executeWallAttack, &EnemyMediumGanon::exitWallAttack);
    mStateMachine.registerState(cState_WallJump, "cState_WallJump", &EnemyMediumGanon::enterWallJump, &EnemyMediumGanon::executeWallJump, &EnemyMediumGanon::exitWallJump);
    mStateMachine.registerState(cState_WallOut, "cState_WallOut", &EnemyMediumGanon::enterWallOut, &EnemyMediumGanon::executeWallOut, &EnemyMediumGanon::exitWallOut);
    mStateMachine.registerState(cState_WallOutLast, "cState_WallOutLast", &EnemyMediumGanon::enterWallOutLast, &EnemyMediumGanon::executeWallOutLast, &EnemyMediumGanon::exitWallOutLast);
    mStateMachine.registerState(cState_WallArrowEvent, "cState_WallArrowEvent", &EnemyMediumGanon::enterWallArrowEvent, &EnemyMediumGanon::executeWallArrowEvent, &EnemyMediumGanon::exitWallArrowEvent);
    mStateMachine.registerState(cState_Stun, "cState_Stun", &EnemyMediumGanon::enterStun, &EnemyMediumGanon::executeStun, &EnemyMediumGanon::exitStun);
    mStateMachine.registerState(cState_StunLast, "cState_StunLast", &EnemyMediumGanon::enterStunLast, &EnemyMediumGanon::executeStunLast, &EnemyMediumGanon::exitStunLast);
    mStateMachine.registerState(cState_AttackMagic, "cState_AttackMagic", &EnemyMediumGanon::enterAttackMagic, &EnemyMediumGanon::executeAttackMagic, &EnemyMediumGanon::exitAttackMagic);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyMediumGanon::enterReaction, &EnemyMediumGanon::executeReaction, &EnemyMediumGanon::exitReaction);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyMediumGanon::enterDie, &EnemyMediumGanon::executeDie, NULL);
    if (mIsSecondBattle) {
        mStateMachine.change(cState_Appear2nd);
    } else {
        mStateMachine.change(cState_Appear1st);
    }

    createFlat();
    mEnemyFlags |= 0x68000;
    disablePush();
    mHitCallback = (EnemyBaseDelegate*)&mBodyHitDelegate;
    mHitFilter = (EnemyBaseDelegate*)&mBodyFilterDelegate;
    setExtraSphere(&sMediumGanonExtraSphereOffset, 0, 2.2f);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    disableAttack();
    mAttackShape->mFlags |= 0x10000;
    mEnemyFlags |= 0x100000;
    ActorModel* model = mParts.mModelNum != 0 ? mParts.mModels[0].mModel : NULL;
    model->mFlags |= 0x90000;
    mIceReaction = 5;
    setFreezeFrames(-1, -1);
    setPulseColor(getDefaultPulseColor());
    setPulseFrames(0, 0, 0);
    setFastPulseFrames(0, 0, 0);
    registerEventReceiver();
}
