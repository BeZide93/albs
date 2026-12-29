EnemyJewelRock::EnemyJewelRock(ActorParam* param)
    : EnemyBase(param, &sEnemyJewelRockParam),
      mBreakMask(NULL),
      mHasBarkedAtHalfLife(false),
      mTargetAngle(mAngle),
      mRunStartPosition(mPosition),
      mTargetPosition(mPosition),
      mMoveSpeed(0.0f),
      mRunCount(0),
      mCornerIndex(0),
      mRunsForward(false),
      mTurnsBack(false),
      mHasSkippedCorner(false),
      mBiteShape(createShape(1)),
      mBiteAttack(new Collider()),
      mHitCount(0),
      mEvent(this, true, &EnemyJewelRock::startDie),
      mCameraTarget(sead::Vector3f::zero),
      mAppearTimer(90, 1.0f),
      mShakeCount(0),
      mHasAppearStarted(false),
      mIsSufferLooping(false),
      mIsMaskBroken(false),
      mHasDarkEffects(false),
      mChestOffset(sead::Vector3f::zero),
      mRestShadowOffset(mShadow->mOffset),
      mLitCandleNum(0),
      mPrevLitCandleNum(0),
      mNextState(cEnemyJewelRockState_Wait),
      mHeadDamage(0),
      mIsHitEffective(false),
      mIsHurt(false),
      mIsMaskBreakStarted(false),
      mHasShifted(false),
      mIsLit(false),
      mWasLit(false),
      mCanWeaken(false),
      mHasWeakened(false),
      mHasShownWeaken(false),
      mHitContactFilter(this, &EnemyJewelRock::filterHitContact),
      mHitContactDelegate(this, &EnemyJewelRock::onHitContact),
      mMoveContactDelegate(this, &EnemyJewelRock::onMoveContact),
      mUpdateModelDelegate(this, &EnemyJewelRock::shrinkHeadJoints)
{
    mJointCallback.mOwner = this;
    mJointCallback.mHeadJoint = 0;
    mJointCallback.mChestJoint = 0;
    mJointCallback.mTailJoint = 0;
    mJointCallback.mHeadYaw = 0;
    mJointCallback.mChestYaw = 0;
    mJointCallback.mTailYaw = 0;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    createAnim(25);
    for (s32 i = 0; i < 25; i++) addAnim(i, sEnemyJewelRockAnimNames[i]);
    startAnim();
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyJewelRockMaterialAnimNames[0]);
    startMaterialAnim();
    playMaterialAnim(0, 0);
    setMaterialAnimSpeed(0.0f);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    s32 headJoint = mModel->findJoint("head");
    s32 chestJoint = mModel->findJoint("chest");
    s32 tailJoint = mModel->findJoint("tail1");
    mJointCallback.mHeadJoint = headJoint;
    mJointCallback.mChestJoint = chestJoint;
    mJointCallback.mTailJoint = tailJoint;
    mModel->mSkeletonState->mTransforms[headJoint].mFlags |= 0x10;
    mModel->mSkeletonState->mTransforms[chestJoint].mFlags |= 0x10;
    mModel->mSkeletonState->mTransforms[tailJoint].mFlags |= 0x10;
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    const sead::Matrix34f& chest = mModel->mSkeletonState->mMatrices[chestJoint];
    mChestOffset.x = chest.m[0][3];
    mChestOffset.y = chest.m[1][3];
    mChestOffset.z = chest.m[2][3];
    mSwings.init(1, &sEnemyJewelRockSwingAmplitude, &sEnemyJewelRockSwingMinStep, 0.5f, 0.7f, &sEnemyJewelRockSwingMaxStep, &sEnemyJewelRockSwingStopAmplitude);

    mMaskHeap.create(false);
    sead::Heap* maskHeap = mMaskHeap.mHeap;
    previousHeap = maskHeap != NULL ? sHeapMgr->setCurrentHeap(maskHeap) : cUnchanged;
    mMasks[0] = new EnemyJewelRockMask(this, sEnemyJewelRockMaskModelNames[0], NULL, 0);
    mMasks[1] = new EnemyJewelRockMask(this, sEnemyJewelRockMaskModelNames[1], sEnemyJewelRockSecondMaskNames, 1);
    mBreakMask = new EnemySubModel(this, 1, "JewelRockMask", -1.0f, 1, 0, 2, true);
    mBreakMask->loadAnim(0, "JewelRockMask");
    mBreakMask->startAnim();
    mBreakMask->playAnim(0, -1);
    mBreakMask->mAnimator->mTracks->mSpeed = 0.0f;
    mBreakMask->mModel->setVisible(false);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    for (s32 i = 0; i < 2; i++) mMasks[safeIndex(i, 2)]->mModel->setVisible(i == 0);

    mBiteShape->mFlags |= 8;
    mBiteAttack->mIsEnabled = false;
    HitAttr* biteHitAttr = getHitAttr(1);
    s32 ownerId = mId;
    initCollider(mBiteAttack, mBiteShape, biteHitAttr, &ownerId, param->mRoom, NULL, 0xFFFF);
    mBiteShape->update();

    for (s32 i = 0; i < 4; i++) mModel->setMeshVisible(true, mModel->findMesh(sEnemyJewelRockLimbMeshNames[i]));
    updateModel(NULL, 0);
    for (s32 i = 0; i < 2; i++) {
        if (mMasks[safeIndex(i, 2)] != NULL) mMasks[safeIndex(i, 2)]->update(NULL, NULL, NULL);
    }
    ActorModel* breakMaskModel = mBreakMask->mModel;
    breakMaskModel->mFlags |= 0x40000000;
    makeMatrixY(&breakMaskModel->mMatrix, mAngle, &mPosition);
    mBreakMask->update();
    loadSquareRoute(mCorners, param->mRails[0]);

    for (s32 i = 0; i < 5; i++) {
        mJewelParts[safeIndex(i, 5)].mOffset = sEnemyJewelRockPartOffsets[i];
        mJewelParts[safeIndex(i, 5)].mJoint = mModel->findJoint(sEnemyJewelRockPartJointNames[i]);
        mJewelParts[safeIndex(i, 5)].mLife = i == 0 ? 48 : 24;
    }

    mHitFilter = (EnemyBaseDelegate*)&mHitContactFilter;
    mHitCallback = (EnemyBaseDelegate*)&mHitContactDelegate;
    mContactDelegate = (ContactDelegate*)&mMoveContactDelegate;
    mAfterAnim = &mUpdateModelDelegate;
    setShapeAttribute(mBodyShape, 5, 0, 1);
    setShapeAttribute(mBody2Shape, 5, 0, 1);
    mAttackSize = sEnemyJewelRockFrontSize;
    mAttack2Size = sEnemyJewelRockHipSize;
    mBodySize = sEnemyJewelRockFrontSize;
    mBody2Size = sEnemyJewelRockHipSize;
    setCollisionRadius(1.5f);

    mStateHeap.create(false);
    sead::Heap* stateHeap = mStateHeap.mHeap;
    previousHeap = stateHeap != NULL ? sHeapMgr->setCurrentHeap(stateHeap) : cUnchanged;
    mStateMachine.initialize(this, 21);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 21;
    mStateMachine.registerState(cEnemyJewelRockState_Wait, "cState_Wait", &EnemyJewelRock::enterWait, &EnemyJewelRock::executeWait, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Turn, "cState_Turn", &EnemyJewelRock::enterTurn, &EnemyJewelRock::executeTurn, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Run, "cState_Run", &EnemyJewelRock::enterRun, &EnemyJewelRock::executeRun, &EnemyJewelRock::exitRun);
    mStateMachine.registerState(cEnemyJewelRockState_Sight, "cState_Sight", &EnemyJewelRock::enterSight, &EnemyJewelRock::executeSight, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_TailSt, "cState_TailSt", &EnemyJewelRock::enterTailSt, &EnemyJewelRock::executeTailSt, &EnemyJewelRock::exitTailSt);
    mStateMachine.registerState(cEnemyJewelRockState_Tail, "cState_Tail", &EnemyJewelRock::enterTail, &EnemyJewelRock::executeTail, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_PreBark, "cState_PreBark", &EnemyJewelRock::enterPreBark, &EnemyJewelRock::executePreBark, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Bark, "cState_Bark", &EnemyJewelRock::enterBark, &EnemyJewelRock::executeBark, &EnemyJewelRock::exitBark);
    mStateMachine.registerState(cEnemyJewelRockState_Bite, "cState_Bite", &EnemyJewelRock::enterBite, &EnemyJewelRock::executeBite, &EnemyJewelRock::exitBite);
    mStateMachine.registerState(cEnemyJewelRockState_Suffer, "cState_Suffer", &EnemyJewelRock::enterSuffer, &EnemyJewelRock::executeSuffer, &EnemyJewelRock::exitSuffer);
    mStateMachine.registerState(cEnemyJewelRockState_Break, "cState_Break", &EnemyJewelRock::enterBreak, &EnemyJewelRock::executeBreak, &EnemyJewelRock::exitBreak);
    mStateMachine.registerState(cEnemyJewelRockState_ShiftSt, "cState_ShiftSt", &EnemyJewelRock::enterShiftSt, &EnemyJewelRock::executeShiftSt, &EnemyJewelRock::exitShiftSt);
    mStateMachine.registerState(cEnemyJewelRockState_Shift, "cState_Shift", &EnemyJewelRock::enterShift, &EnemyJewelRock::executeShift, &EnemyJewelRock::exitShift);
    mStateMachine.registerState(cEnemyJewelRockState_ShiftEd, "cState_ShiftEd", &EnemyJewelRock::enterShiftEd, &EnemyJewelRock::executeShiftEd, &EnemyJewelRock::exitShiftEd);
    mStateMachine.registerState(cEnemyJewelRockState_Weaken, "cState_Weaken", &EnemyJewelRock::enterWeaken, &EnemyJewelRock::executeWeaken, &EnemyJewelRock::exitWeaken);
    mStateMachine.registerState(cEnemyJewelRockState_Hide, "cState_Hide", &EnemyJewelRock::enterHide, &EnemyJewelRock::executeHide, &EnemyJewelRock::exitHide);
    mStateMachine.registerState(cEnemyJewelRockState_Interval, "cState_Interval", &EnemyJewelRock::enterInterval, &EnemyJewelRock::executeInterval, &EnemyJewelRock::exitInterval);
    mStateMachine.registerState(cEnemyJewelRockState_Fall, "cState_Fall", &EnemyJewelRock::enterFall, &EnemyJewelRock::executeFall, &EnemyJewelRock::exitFall);
    mStateMachine.registerState(cEnemyJewelRockState_Land, "cState_Land", &EnemyJewelRock::enterLand, &EnemyJewelRock::executeLand, &EnemyJewelRock::exitLand);
    mStateMachine.registerState(cEnemyJewelRockState_Reaction, "cState_Reaction", &EnemyJewelRock::enterReaction, &EnemyJewelRock::executeReaction, NULL);
    mStateMachine.registerState(cEnemyJewelRockState_Die, "cState_Die", &EnemyJewelRock::enterDie, &EnemyJewelRock::executeDie, NULL);
    mStateMachine.change(cEnemyJewelRockState_Hide);
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mEnemyFlags |= 0x100000;
    mIceReaction = 4;
    setFreezeFrames(-1, -1);
    disablePush();
    sSoundMgr->prepareBossBgm(60);
    setEffectHeight(2.5f);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    mRestShadowOffset.y = 0.0f;
}
