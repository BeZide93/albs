/// Which of the two copies it is, below 0 for the real one.
static s32 getCopyIndex(EnemyMedium* medium)
{
    s32 kind = (u8)medium->mArgs[1];
    return kind >= 2 && kind < 4 ? kind - 2 : -1;
}

EnemyMedium::EnemyMedium(ActorParam* param)
    : EnemyBase(param, &sEnemyMediumParam),
      mTargetWall(0),
      mIsNeighborWall(false),
      mIntoWallAngle(0),
      mWallSpeed(0.0f),
      mMoveTargetWall(0),
      mAttacksNext(false),
      unk919(0),
      mIsFireForward(false),
      mStunHitAttr(NULL),
      mTrioHitAttr(NULL),
      mNormalHitAttr(mDefaultHitAttr),
      mBarrierHitAttr(NULL),
      mWallStuckFrames(0),
      mStick(new EnemyMediumStick(this, sEnemyMediumStickAnimNames, 17)),
      mSideAnimator(NULL),
      mSideLineAnimator(NULL),
      mFrontAnimator(NULL),
      mFrontLineAnimator(NULL),
      mSideModel(NULL),
      mFrontModel(NULL),
      mFlatTexture(NULL),
      mWallModel(NULL),
      mWallTracer(NULL),
      mIsOnWall(false),
      mIsFlatVisible(false),
      mIsInWall(false),
      mWallSpeedRate(1.0f),
      mParentPlacementActorId(0),
      mStartsWithEvent(false),
      mStunStartLife(mLife),
      mCanLeaveEntryWall(false),
      mIsPassChecked(false),
      mHeadJoint(0),
      mEntryWall(-1),
      mExitWall(-1),
      mWallMoveNum(0),
      mSummonsFirst(false),
      mIsAngry(false),
      mCameraEvent(NULL),
      mVanishPosition(sead::Vector3f::zero),
      mRequestsEndDemo(false),
      mIsStunned(false),
      mFloatPhase(0),
      mAngryAnimator(NULL),
      mAngryEvent(this, false, NULL),
      mAngryCameraAt(sead::Vector3f::zero),
      mAngryCameraStartAt(sead::Vector3f::zero),
      mAngryCameraDelegate(this, &EnemyMedium::updateAngryCamera),
      mAngryCameraStartAngle(0),
      mAngryCameraAngleOffset(0),
      mVanishedClone(-1),
      unkF9C(0),
      mStunPhase(cMediumStunPhase_None),
      mStartAnimFrame(0.0f),
      mTargetHeadAngle(0xF05B05B1),
      mWallEntryPosition(sead::Vector3f::zero)
{
    mHeadCallback.mMedium = this;
    mHeadCallback.mJoint = 0;
    mHeadCallback.mAngle = 0xF05B05B1;

    if (isFlagOn(1)) {
        mIsDead = true;
        return;
    }
    mClonePlacementIds[0] = -1;
    mClonePlacementIds[1] = -1;
    mMainPlacementId = -1;

    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mAnimHeap.create(false);
    sead::Heap* animHeap = mAnimHeap.mHeap;
    sead::Heap* previousHeap = animHeap != NULL ? sHeapMgr->setCurrentHeap(animHeap) : cUnchanged;
    mWallRing.set(param->mRails[0], mPosition.y);
    if (param->mLinks[0] > 0) {
        ActorBase* parent = sActorMgr->mTable.findByPlacementId(param->mLinks[0], 0);
        if (parent != NULL) mParentPlacementActorId = parent->mId;
    }
    createAnim(17);
    for (s32 i = 0; i < 17; i++) addAnim(i, sEnemyMediumAnimNames[i]);
    startAnim();
    mAngryAnimator = new Animator(1, sEmptyString, 1);
    mAngryAnimator->loadResource(0, "angry", mProfile->mModelResources[0]);
    mAngryAnimator->bind(0, mModel);
    mAngryAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAngryAnimator->play(&request);
    mAngryAnimator->mTracks->mSpeed = 0.0f;
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    mHeadCallback.mJoint = mModel->findJoint("head");
    mModel->mSkeletonState->mTransforms[mHeadCallback.mJoint].mFlags |= 0x10;
    mModel->mJointCallback = (JointCallback*)&mHeadCallback;
    if (getCopyIndex(this) >= 0) {
        mTargetHeadAngle = 0;
        mHeadCallback.mAngle = 0;
    } else {
        mHeadCallback.mAngle = mTargetHeadAngle;
    }
    mTargetTiltBackRate = mProfile->mShapeTable.mTiltBackRate;

    mStateHeap.create(false);
    sead::Heap* stateHeap = mStateHeap.mHeap;
    previousHeap = stateHeap != NULL ? sHeapMgr->setCurrentHeap(stateHeap) : cUnchanged;
    mStateMachine.initialize(this, 31);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 31;
    mStateMachine.registerState(cEnemyMediumState_StartEventEndWait, "cState_StartEventEndWait", &EnemyMedium::enterStartEventEndWait, &EnemyMedium::executeStartEventEndWait, &EnemyMedium::exitStartEventEndWait);
    mStateMachine.registerState(cEnemyMediumState_EndEventEndWait, "cState_EndEventEndWait", &EnemyMedium::enterEndEventEndWait, &EnemyMedium::executeEndEventEndWait, &EnemyMedium::exitEndEventEndWait);
    mStateMachine.registerState(cEnemyMediumState_StartWait, "cState_StartWait", &EnemyMedium::enterStartWait, &EnemyMedium::executeStartWait, &EnemyMedium::exitStartWait);
    mStateMachine.registerState(cEnemyMediumState_Wait, "cState_Wait", &EnemyMedium::enterWait, &EnemyMedium::executeWait, &EnemyMedium::exitWait);
    mStateMachine.registerState(cEnemyMediumState_ChantToWall, "cState_ChantToWall", &EnemyMedium::enterChantToWall, &EnemyMedium::executeChantToWall, &EnemyMedium::exitChantToWall);
    mStateMachine.registerState(cEnemyMediumState_ToWall, "cState_ToWall", &EnemyMedium::enterToWall, &EnemyMedium::executeToWall, &EnemyMedium::exitToWall);
    mStateMachine.registerState(cEnemyMediumState_WallIn, "cState_WallIn", &EnemyMedium::enterWallIn, &EnemyMedium::executeWallIn, &EnemyMedium::exitWallIn);
    mStateMachine.registerState(cEnemyMediumState_WallWait, "cState_WallWait", &EnemyMedium::enterWallWait, &EnemyMedium::executeWallWait, &EnemyMedium::exitWallWait);
    mStateMachine.registerState(cEnemyMediumState_WallWaitForWallMove, "cState_WallWaitForWallMove", &EnemyMedium::enterWallWaitForWallMove, &EnemyMedium::executeWallWaitForWallMove, &EnemyMedium::exitWallWaitForWallMove);
    mStateMachine.registerState(cEnemyMediumState_WallWaitForWallOut, "cState_WallWaitForWallOut", &EnemyMedium::enterWallWaitForWallOut, &EnemyMedium::executeWallWaitForWallOut, &EnemyMedium::exitWallWaitForWallOut);
    mStateMachine.registerState(cEnemyMediumState_WallMove, "cState_WallMove", &EnemyMedium::enterWallMove, &EnemyMedium::executeWallMove, &EnemyMedium::exitWallMove);
    mStateMachine.registerState(cEnemyMediumState_WallOut, "cState_WallOut", &EnemyMedium::enterWallOut, &EnemyMedium::executeWallOut, &EnemyMedium::exitWallOut);
    mStateMachine.registerState(cEnemyMediumState_ChantFireMagic, "cState_ChantFireMagic", &EnemyMedium::enterChantFireMagic, &EnemyMedium::executeChantFireMagic, &EnemyMedium::exitChantFireMagic);
    mStateMachine.registerState(cEnemyMediumState_FireMagic, "cState_FireMagic", &EnemyMedium::enterFireMagic, &EnemyMedium::executeFireMagic, &EnemyMedium::exitFireMagic);
    mStateMachine.registerState(cEnemyMediumState_ChantThunderMagic, "cState_ChantThunderMagic", &EnemyMedium::enterChantThunderMagic, &EnemyMedium::executeChantThunderMagic, &EnemyMedium::exitChantThunderMagic);
    mStateMachine.registerState(cEnemyMediumState_ThunderMagic, "cState_ThunderMagic", &EnemyMedium::enterThunderMagic, &EnemyMedium::executeThunderMagic, &EnemyMedium::exitThunderMagic);
    mStateMachine.registerState(cEnemyMediumState_ChantSoldierMagic, "cState_ChantSoldierMagic", &EnemyMedium::enterChantSoldierMagic, &EnemyMedium::executeChantSoldierMagic, &EnemyMedium::exitChantSoldierMagic);
    mStateMachine.registerState(cEnemyMediumState_SoldierMagic, "cState_SoldierMagic", &EnemyMedium::enterSoldierMagic, &EnemyMedium::executeSoldierMagic, &EnemyMedium::exitSoldierMagic);
    mStateMachine.registerState(cEnemyMediumState_Flinch, "cState_Flinch", &EnemyMedium::enterFlinch, &EnemyMedium::executeFlinch, &EnemyMedium::exitFlinch);
    mStateMachine.registerState(cEnemyMediumState_FlinchRevival, "cState_FlinchRevival", &EnemyMedium::enterFlinchRevival, &EnemyMedium::executeFlinchRevival, &EnemyMedium::exitFlinchRevival);
    mStateMachine.registerState(cEnemyMediumState_Reaction, "cState_Reaction", &EnemyMedium::enterReaction, &EnemyMedium::executeReaction, &EnemyMedium::exitReaction);
    mStateMachine.registerState(cEnemyMediumState_Die, "cState_Die", &EnemyMedium::enterDie, &EnemyMedium::executeDie, &EnemyMedium::exitDie);
    mStateMachine.registerState(cEnemyMediumState_Hide, "cState_Hide", &EnemyMedium::enterHide, &EnemyMedium::executeHide, &EnemyMedium::exitHide);
    mStateMachine.registerState(cEnemyMediumState_Dummy, "cState_Dummy", &EnemyMedium::enterDummy, &EnemyMedium::executeDummy, &EnemyMedium::exitDummy);
    mStateMachine.registerState(cEnemyMediumState_Guard, "cState_Guard", &EnemyMedium::enterGuard, &EnemyMedium::executeGuard, &EnemyMedium::exitGuard);
    mStateMachine.registerState(cEnemyMediumState_PrepareAngry, "cState_PrepareAngry", &EnemyMedium::enterPrepareAngry, &EnemyMedium::executePrepareAngry, &EnemyMedium::exitPrepareAngry);
    mStateMachine.registerState(cEnemyMediumState_AngryWait, "cState_AngryWait", &EnemyMedium::enterAngryWait, &EnemyMedium::executeAngryWait, &EnemyMedium::exitAngryWait);
    mStateMachine.registerState(cEnemyMediumState_Angry, "cState_Angry", &EnemyMedium::enterAngry, &EnemyMedium::executeAngry, &EnemyMedium::exitAngry);
    mStateMachine.registerState(cEnemyMediumState_AngryEnd, "cState_AngryEnd", &EnemyMedium::enterAngryEnd, &EnemyMedium::executeAngryEnd, &EnemyMedium::exitAngryEnd);
    mStateMachine.registerState(cEnemyMediumState_EventHide, "cState_EventHide", &EnemyMedium::enterEventHide, &EnemyMedium::executeEventHide, &EnemyMedium::exitEventHide);
    mStateMachine.registerState(cEnemyMediumState_ToWallForAngry, "cState_ToWallForAngry", &EnemyMedium::enterToWall, &EnemyMedium::executeToWall, &EnemyMedium::exitToWall);
    if (getCopyIndex(this) >= 0) {
        mEventPlayer.setVariation(1);
        mStateMachine.change(cEnemyMediumState_Hide);
    } else {
        if (isMainAngry()) {
            mEventPlayer.setVariation(2);
        } else {
            mEventPlayer.setVariation(0);
        }
        mParts.setTiltBackRate(1.2f);
        mTargetTiltBackRate = 1.2f;
        if (!mWallRing.mIsSet) {
            mStateMachine.change(cEnemyMediumState_Dummy);
        } else if (mFlagNums[0] != 0) {
            mStartsWithEvent = true;
            mStateMachine.change(cEnemyMediumState_StartEventEndWait);
        } else {
            mStateMachine.change(cEnemyMediumState_StartWait);
        }
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);

    createFlat();
    mNormalHitAttr = mDefaultHitAttr;
    mStunHitAttr = getHitAttr(2);
    mTrioHitAttr = getHitAttr(1);
    mBarrierHitAttr = getHitAttr(3);
    if ((u8)mArgs[1] != 0) mNormalHitAttr = mTrioHitAttr;
    changeHitAttr(mNormalHitAttr);
    mBodyMask &= ~8;
    disablePush();
    mIsBoss = true;
    mEnemyFlags &= ~0x80000;
    if (getCopyIndex(this) >= 0) mEnemyFlags &= ~2;
    setFreezeFrames(-1, 30);
    mHeadJoint = mModel->findJoint("head");
    setMoveKind(1);
    mEnemyFlags &= ~0x80000;
    mEnemyFlags |= 0x100000;
    mBarrier = createHitChecker(this, 1, mBarrierHitAttr);
    if (mBarrier != NULL) mBarrier->mLayerMask |= 0x1000;
    mSummonsFirst = (u8)mArgs[1] == 0;
    sead::Vector3f sphereOffset;
    sphereOffset.x = 0.0f;
    sphereOffset.y = 1.0f;
    sphereOffset.z = -0.6f;
    setExtraSphere(&sphereOffset, 0, 0.7f);
    if (getCopyIndex(this) < 0) {
        mCameraEvent = new CameraEvent("\203\201\203\146\203\102\203\105\203\200\203\160\203\217\201\133\203\101\203\142\203\166\203\103\203\170\203\223\203\147" /* メディウムパワーアップイベント */, mId, 0, true);
        registerEventReceiver();
    }
    mIceReaction = 3;
    setFreezeFrames(-1, -1);
    setKnockBackTurn(-1, 0x7FFF);
    setDieTurn(-1, 0x7FFF, false);
    if (getCopyIndex(this) < 0) sSoundMgr->prepareLocationBgm();
}
