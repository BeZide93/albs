static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

static Rail* railOf(s32 index)
{
    if (index < 0 || !sMapMgr->hasRails()) return NULL;
    const sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)rails->mPtrNum > (u32)index ? (Rail*)rails->mPtrs[index] : NULL;
}

EnemyDeguRock::EnemyDeguRock(ActorParam* param)
    : EnemyBase(param, &sEnemyDeguRockParam),
      mLavaFlowAnimator(NULL),
      mLavaMaterialAnimator(NULL),
      mEruptionAttack(NULL),
      mEruptionHitChecker(NULL),
      mHotBlastAttack(NULL),
      mEruptionScale(sead::Vector3f::ones),
      mTargetPointNum(0),
      mCollideDelegate(this, &EnemyDeguRock::onCollide),
      mFilterPushDelegate(this, &EnemyDeguRock::filterPush),
      mTouchedNormal(sead::Vector3f::zero),
      mTouchesWall(false),
      mLavaContactDelegate(this, &EnemyDeguRock::onLavaContact),
      mBody2ShapeDelegate(this, &EnemyDeguRock::updateBody2Shape),
      mNoShapeDelegate(this, &EnemyDeguRock::updateNoShape),
      mStep(0),
      unkA6D(0),
      mEvent(this, true, &EnemyDeguRock::startDie),
      mCameraAt(mPosition),
      mHeadHitNum(0),
      mTargetPoint(-1),
      mTargetPosition(sead::Vector3f::zero),
      mIsUpper(false),
      mIsOnUpperFloor(false),
      unkBA6(0),
      mSwimSpeed(0.0f),
      mLowerHitNum(0),
      unkBC8(0),
      mSpinMoveAngle(0),
      mTargetSpinMoveRate(1.0f),
      mSpinMoveRate(1.0f),
      mSpinRate(1.0f),
      unkBF4(0),
      mSpinTargetPosition(sead::Vector3f::zero),
      mWalkSpeed(0.0f),
      mPlayerFrontFrames(0),
      mPlayerBehindFrames(0),
      mPlayerNearFrames(0),
      mPlayerBesideFrames(0),
      mPlayerFrontSideFrames(0),
      unkC1E(0),
      mIsHeadWallChecked(false),
      mHeadAttackTarget(sead::Vector3f::zero),
      mHeadAttackTurnSpeed(0),
      unkC34(0.0f),
      mHeadAttackNum(0),
      mHeadAttackAngle(0),
      mHeadAttackTargetAngle(0),
      mHeadAttacksLeft(0),
      mWavesNeck(false),
      mHeadAttackReach(1.0f),
      unkC5C(0),
      unkC78(0),
      mSideStepTarget(sead::Vector3f::zero),
      mStepLookPosition(mSideStepTarget),
      mNeckStretch(0.0f),
      mTargetNeckStretch(0.0f),
      mTargetSwingAngle(0),
      mTargetWaveSize(0),
      mTargetWavePhase(0),
      mEmptyDelegate(this, &EnemyDeguRock::doNothing),
      mHeadSphereOffset(sead::Vector3f::zero),
      mAfterAnimDelegate(this, &EnemyDeguRock::updateLavaAnims),
      mSpinHitNormal(sead::Vector3f::zero),
      mSpinHitPosition(sead::Vector3f::zero),
      mHasSpinHitLava(false),
      mStepTiltPhase(0),
      mDefaultBodySize(sead::Vector3f::ones),
      mTurnsInPlace(false),
      mIsHotBlastDue(false),
      mAttacksAfterBackStep(true),
      mCameraShakePhase(0),
      mCameraShakeSize(0.0f),
      mShakenCameraAt(sead::Vector3f::zero),
      mCameraStartAt(sead::Vector3f::zero),
      mEndAnimator(NULL),
      mShadowModel(NULL),
      mCameraDelegate(this, &EnemyDeguRock::updateEventCamera),
      mCameraStartAngle(0),
      mCameraAngleOffset(0),
      mFaceShadow(NULL),
      mEruptAnimFrames(0),
      mIsFireOut(false)
{
    mJointCallback.mOwner = this;
    mJointCallback.mHeadPosition = sead::Vector3f::zero;
    mJointCallback.mFacePosition = sead::Vector3f::zero;
    mJointCallback.mFaceJoint = -1;
    mJointCallback.unk24 = 0;
    mJointCallback.mFaceYaw = 0;
    mJointCallback.mLooksAtPlayer = false;
    mJointCallback.mHeadJoint = -1;
    mJointCallback.mHeadYaw = 0;
    mJointCallback.mSwingAngle = 0;
    mJointCallback.mWaveSize = 0;
    mJointCallback.mWavePhase = 0;
    mJointCallback.mIsSwinging = false;
    mJointCallback.mIsIceKnockBack = false;
    mJointCallback.mModel = NULL;
    mJointCallback.mForeheadJoint = -1;
    mJointCallback.mNeckStretch = 0.0f;
    mJointCallback.mTilt = 0;
    mJointCallback.mStartTilt = 0;
    mJointCallback.mTargetTilt = 0;
    mJointCallback.mTiltDirection = 0;
    mJointCallback.mTiltCurve = 0;
    mJointCallback.mRootJoint = -1;
    for (s32 i = 0; i < 6; i++) mJointCallback.mNeckJoints[i] = -1;
    for (s32 i = 0; i < 6; i++) mNeckShadows[i] = NULL;

    createAnim(33);
    for (s32 i = 0; i < 33; i++) addAnim(i, sEnemyDeguRockAnimNames[i]);
    startAnim();
    playAnim(0, 1, 0);
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    createMaterialAnim(1);
    addMaterialAnim(0, sEnemyDeguRockMaterialAnimNames[0]);
    startMaterialAnim();
    playMaterialAnim(0, 0);
    setMaterialAnimSpeed(0.0f);

    mEndAnimator = new Animator(1, sEmptyString, 1);
    mEndAnimator->loadResource(0, "end_st", mProfile->mModelResources[0]);
    mEndAnimator->bind(0, mModel);
    mEndAnimator->createBuffers(-1, -1, NULL);
    AnimRequest endRequest(0, 10, false);
    mEndAnimator->play(&endRequest);
    mEndAnimator->mTracks->mSpeed = 0.0f;

    mLavaFlowAnimator = new Animator(1, sEmptyString, 1);
    mLavaFlowAnimator->loadResource(0, "lava_flow", mProfile->mModelResources[0]);
    mLavaFlowAnimator->bind(0, mModel);
    mLavaFlowAnimator->createBuffers(-1, -1, NULL);
    AnimRequest lavaFlowRequest(0, 10, false);
    mLavaFlowAnimator->play(&lavaFlowRequest);

    mLavaMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 i = 0; i < 2; i++) {
        mLavaMaterialAnimator->loadResource(i, sEnemyDeguRockLavaMaterialAnimNames[i], mProfile->mModelResources[0]);
        mLavaMaterialAnimator->bind(i, mModel);
    }
    mLavaMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest lavaMaterialRequest(0, 10, false);
    mLavaMaterialAnimator->play(&lavaMaterialRequest);
    mLavaMaterialAnimator->mTracks->mSpeed = 0.0f;
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    f32 startY = mPosition.y;
    const Rail* rail = railOf(param->mRails[0]);
    if (rail != NULL) {
        mTargetPointNum = rail->mPoints.mPtrNum;
        for (s32 i = 0; (u32)i < (u32)mTargetPointNum; i++) {
            mTargetPoints[i] = pointOf(rail, i)->mPosition;
            mTargetPoints[i].y = startY;
        }
    }

    mEruptionAttack = createAttackCollider(this, 1, getHitAttr(1), &mPosition, false);
    mEruptionAttack->disable();
    mEruptionHitChecker = createHitChecker(this, 1, getHitAttr(1));
    if (mEruptionHitChecker != NULL) mEruptionHitChecker->mLayerMask |= 0x1000;
    mEruptionHitChecker->setPosition(&mPosition, &sead::Vector3f::ones);
    mHotBlastAttack = createAttackCollider(this, 2, getHitAttr(3), &mPosition, false);
    mHotBlastAttack->mShape->mFlags |= 0x40000;
    mHotBlastAttack->mShape->mFlags |= 0x20000;
    mHotBlastAttack->disable();

    sead::Vector3f headPosition = mPosition;
    sead::Vector3f forward;
    makeVector(&forward, mAngle, 3.0f);
    forward.y = 0.0f;
    headPosition.setAdd(headPosition, forward);
    headPosition.y += 0.2f;
    mJointCallback.mHeadJoint = mModel->findJoint("head");
    mModel->mSkeletonState->mTransforms[mJointCallback.mHeadJoint].mFlags |= 0x10;
    mJointCallback.mHeadPosition = headPosition;
    mJointCallback.mFaceJoint = mModel->findJoint("head_face");
    mModel->mSkeletonState->mTransforms[mJointCallback.mFaceJoint].mFlags |= 0x10;
    mJointCallback.mFacePosition = headPosition;
    mJointCallback.mModel = mModel;
    mJointCallback.findJoints();
    mModel->mJointCallback = (JointCallback*)&mJointCallback;
    mOwnBody2Shape = &mBody2ShapeDelegate;
    mOwnAttack2Shape = &mBody2ShapeDelegate;
    mBody2HitAttr = getHitAttr(2);
    updateModel(NULL, 0);
    createShadows();

    mStateMachine.initialize(this, 46);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 46;
    mStateMachine.registerState(cState_OpeningStart, "cState_OpeningStart", &EnemyDeguRock::enterOpeningStart, &EnemyDeguRock::executeOpeningStart, &EnemyDeguRock::exitOpeningStart);
    mStateMachine.registerState(cState_OpeningLookMaguma, "cState_OpeningLookMaguma", &EnemyDeguRock::enterOpeningLookMaguma, &EnemyDeguRock::executeOpeningLookMaguma, &EnemyDeguRock::exitOpeningLookMaguma);
    mStateMachine.registerState(cState_OpeningFloat, "cState_OpeningFloat", &EnemyDeguRock::enterOpeningFloat, &EnemyDeguRock::executeOpeningFloat, &EnemyDeguRock::exitOpeningFloat);
    mStateMachine.registerState(cState_OpeningFloating, "cState_OpeningFloating", &EnemyDeguRock::enterOpeningFloating, &EnemyDeguRock::executeOpeningFloating, &EnemyDeguRock::exitOpeningFloating);
    mStateMachine.registerState(cState_OpeningVibe, "cState_OpeningVibe", &EnemyDeguRock::enterOpeningVibe, &EnemyDeguRock::executeOpeningVibe, &EnemyDeguRock::exitOpeningVibe);
    mStateMachine.registerState(cState_OpeningErupt, "cState_OpeningErupt", &EnemyDeguRock::enterOpeningErupt, &EnemyDeguRock::executeOpeningErupt, &EnemyDeguRock::exitOpeningErupt);
    mStateMachine.registerState(cState_OpeningEruptFinish, "cState_OpeningEruptFinish", &EnemyDeguRock::enterOpeningEruptFinish, &EnemyDeguRock::executeOpeningEruptFinish, &EnemyDeguRock::exitOpeningEruptFinish);
    mStateMachine.registerState(cState_OpeningEndWait, "cState_OpeningEndWait", &EnemyDeguRock::enterOpeningEndWait, &EnemyDeguRock::executeOpeningEndWait, &EnemyDeguRock::exitOpeningEndWait);
    mStateMachine.registerState(cState_LowerWait, "cState_LowerWait", &EnemyDeguRock::enterLowerWait, &EnemyDeguRock::executeLowerWait, &EnemyDeguRock::exitLowerWait);
    mStateMachine.registerState(cState_LowerNoFireMoveToTarget, "cState_LowerNoFireMoveToTarget", &EnemyDeguRock::enterLowerNoFireMoveToTarget, &EnemyDeguRock::executeLowerNoFireMoveToTarget, &EnemyDeguRock::exitLowerNoFireMoveToTarget);
    mStateMachine.registerState(cState_LowerMoveToTarget, "cState_LowerMoveToTarget", &EnemyDeguRock::enterLowerMoveToTarget, &EnemyDeguRock::executeLowerMoveToTarget, &EnemyDeguRock::exitLowerMoveToTarget);
    mStateMachine.registerState(cState_ToDive, "cState_ToDive", &EnemyDeguRock::enterToDive, &EnemyDeguRock::executeToDive, &EnemyDeguRock::exitToDive);
    mStateMachine.registerState(cState_DiveToCenter, "cState_DiveToCenter", &EnemyDeguRock::enterDiveToCenter, &EnemyDeguRock::executeDiveToCenter, &EnemyDeguRock::exitDiveToCenter);
    mStateMachine.registerState(cState_Vibe, "cState_Vibe", &EnemyDeguRock::enterVibe, &EnemyDeguRock::executeVibe, &EnemyDeguRock::exitVibe);
    mStateMachine.registerState(cState_JumpToUpper, "cState_JumpToUpper", &EnemyDeguRock::enterJumpToUpper, &EnemyDeguRock::executeJumpToUpper, &EnemyDeguRock::exitJumpToUpper);
    mStateMachine.registerState(cState_JumpToUpperEndWait, "cState_JumpToUpperEndWait", &EnemyDeguRock::enterJumpToUpperEndWait, &EnemyDeguRock::executeJumpToUpperEndWait, &EnemyDeguRock::exitJumpToUpperEndWait);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyDeguRock::enterWait, &EnemyDeguRock::executeWait, &EnemyDeguRock::exitWait);
    mStateMachine.registerState(cState_WalkToPlayer, "cState_WalkToPlayer", &EnemyDeguRock::enterWalkToPlayer, &EnemyDeguRock::executeWalkToPlayer, &EnemyDeguRock::exitWalkToPlayer);
    mStateMachine.registerState(cState_PrepareSideStep, "cState_PrepareSideStep", &EnemyDeguRock::enterPrepareSideStep, &EnemyDeguRock::executePrepareSideStep, &EnemyDeguRock::exitPrepareSideStep);
    mStateMachine.registerState(cState_SideStep, "cState_SideStep", &EnemyDeguRock::enterSideStep, &EnemyDeguRock::executeSideStep, &EnemyDeguRock::exitSideStep);
    mStateMachine.registerState(cState_SideStepAfter, "cState_SideStepAfter", &EnemyDeguRock::enterSideStepAfter, &EnemyDeguRock::executeSideStepAfter, &EnemyDeguRock::exitSideStepAfter);
    mStateMachine.registerState(cState_PrepareCarapaceAttack, "cState_PrepareCarapaceAttack", &EnemyDeguRock::enterPrepareCarapaceAttack, &EnemyDeguRock::executePrepareCarapaceAttack, &EnemyDeguRock::exitPrepareCarapaceAttack);
    mStateMachine.registerState(cState_CarapaceAttack, "cState_CarapaceAttack", &EnemyDeguRock::enterCarapaceAttack, &EnemyDeguRock::executeCarapaceAttack, &EnemyDeguRock::exitCarapaceAttack);
    mStateMachine.registerState(cState_CarapaceAttackAfter, "cState_CarapaceAttackAfter", &EnemyDeguRock::enterCarapaceAttackAfter, &EnemyDeguRock::executeCarapaceAttackAfter, &EnemyDeguRock::exitCarapaceAttackAfter);
    mStateMachine.registerState(cState_PrepareHeadAttack, "cState_PrepareHeadAttack", &EnemyDeguRock::enterPrepareHeadAttack, &EnemyDeguRock::executePrepareHeadAttack, &EnemyDeguRock::exitPrepareHeadAttack);
    mStateMachine.registerState(cState_HeadAttack, "cState_HeadAttack", &EnemyDeguRock::enterHeadAttack, &EnemyDeguRock::executeHeadAttack, &EnemyDeguRock::exitHeadAttack);
    mStateMachine.registerState(cState_HeadAttackAfter, "cState_HeadAttackAfter", &EnemyDeguRock::enterHeadAttackAfter, &EnemyDeguRock::executeHeadAttackAfter, &EnemyDeguRock::exitHeadAttackAfter);
    mStateMachine.registerState(cState_PrepareBackStep, "cState_PrepareBackStep", &EnemyDeguRock::enterPrepareBackStep, &EnemyDeguRock::executePrepareBackStep, &EnemyDeguRock::exitPrepareBackStep);
    mStateMachine.registerState(cState_BackStep, "cState_BackStep", &EnemyDeguRock::enterBackStep, &EnemyDeguRock::executeBackStep, &EnemyDeguRock::exitBackStep);
    mStateMachine.registerState(cState_BackStepAfter, "cState_BackStepAfter", &EnemyDeguRock::enterBackStepAfter, &EnemyDeguRock::executeBackStepAfter, &EnemyDeguRock::exitBackStepAfter);
    mStateMachine.registerState(cState_PrepareStraightStep, "cState_PrepareStraightStep", &EnemyDeguRock::enterPrepareStraightStep, &EnemyDeguRock::executePrepareStraightStep, &EnemyDeguRock::exitPrepareStraightStep);
    mStateMachine.registerState(cState_StraightStep, "cState_StraightStep", &EnemyDeguRock::enterStraightStep, &EnemyDeguRock::executeStraightStep, &EnemyDeguRock::exitStraightStep);
    mStateMachine.registerState(cState_StraightStepAfter, "cState_StraightStepAfter", &EnemyDeguRock::enterStraightStepAfter, &EnemyDeguRock::executeStraightStepAfter, &EnemyDeguRock::exitStraightStepAfter);
    mStateMachine.registerState(cState_PrepareTurnStep, "cState_PrepareTurnStep", &EnemyDeguRock::enterPrepareTurnStep, &EnemyDeguRock::executePrepareTurnStep, &EnemyDeguRock::exitPrepareTurnStep);
    mStateMachine.registerState(cState_TurnStep, "cState_TurnStep", &EnemyDeguRock::enterTurnStep, &EnemyDeguRock::executeTurnStep, &EnemyDeguRock::exitTurnStep);
    mStateMachine.registerState(cState_TurnStepAfter, "cState_TurnStepAfter", &EnemyDeguRock::enterTurnStepAfter, &EnemyDeguRock::executeTurnStepAfter, &EnemyDeguRock::exitTurnStepAfter);
    mStateMachine.registerState(cState_PrepareHotBlast, "cState_PrepareHotBlast", &EnemyDeguRock::enterPrepareHotBlast, &EnemyDeguRock::executePrepareHotBlast, &EnemyDeguRock::exitPrepareHotBlast);
    mStateMachine.registerState(cState_HotBlast, "cState_HotBlast", &EnemyDeguRock::enterHotBlast, &EnemyDeguRock::executeHotBlast, &EnemyDeguRock::exitHotBlast);
    mStateMachine.registerState(cState_HotBlastAttack, "cState_HotBlastAttack", &EnemyDeguRock::enterHotBlastAttack, &EnemyDeguRock::executeHotBlastAttack, &EnemyDeguRock::exitHotBlastAttack);
    mStateMachine.registerState(cState_HotBlastAttackAfter, "cState_HotBlastAttackAfter", &EnemyDeguRock::enterHotBlastAttackAfter, &EnemyDeguRock::executeHotBlastAttackAfter, &EnemyDeguRock::exitHotBlastAttackAfter);
    mStateMachine.registerState(cState_PrepareFaint, "cState_PrepareFaint", &EnemyDeguRock::enterPrepareFaint, &EnemyDeguRock::executePrepareFaint, &EnemyDeguRock::exitPrepareFaint);
    mStateMachine.registerState(cState_Faint, "cState_Faint", &EnemyDeguRock::enterFaint, &EnemyDeguRock::executeFaint, &EnemyDeguRock::exitFaint);
    mStateMachine.registerState(cState_FaintAfter, "cState_FaintAfter", &EnemyDeguRock::enterFaintAfter, &EnemyDeguRock::executeFaintAfter, &EnemyDeguRock::exitFaintAfter);
    mStateMachine.registerState(cState_Reaction, "cState_Reaction", &EnemyDeguRock::enterReaction, &EnemyDeguRock::executeReaction, &EnemyDeguRock::exitReaction);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyDeguRock::enterDie, &EnemyDeguRock::executeDie, &EnemyDeguRock::exitDie);
    mStateMachine.registerState(cState_DieAfter, "cState_DieAfter", &EnemyDeguRock::enterDieAfter, &EnemyDeguRock::executeDieAfter, &EnemyDeguRock::exitDieAfter);
    mModelOffset.y = -2.5f;
    mStateMachine.change(cState_OpeningStart);

    mAfterAnim = &mAfterAnimDelegate;
    setShapeAttribute(mBodyShape, 5, 0, 1);
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;
    disablePush();
    setMoveKind(3);
    mEnemyFlags &= ~0x80000;
    mEnemyFlags |= 0x100000;
    mStatus |= 8;
    setFreezeFrames(30, -1);
    setKnockBackTurn(0, 0x7FFF);
    setDieTurn(0, 0x7FFF, false);
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    mDefaultBodySize = mBodySize;
    mBodySize.x = mDefaultBodySize.x * 0.75f;
    mBodySize.y = mDefaultBodySize.y;
    mBodySize.z = mDefaultBodySize.z * 0.75f;
    mAttackShape->mFlags |= 0x100000;
    unk89F = true;
}
