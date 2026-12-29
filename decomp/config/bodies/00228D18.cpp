EnemyTogegoma::EnemyTogegoma(ActorParam* param)
    : Actor(param),
      mHit(new HitInfo()),
      mTouchDelegate(NULL, NULL),
      mAttackDelegate(this, &EnemyTogegoma::onAttackHit),
      mBossEvent(this, true, &EnemyTogegoma::startDie),
      mModel(NULL),
      mBodyShape(NULL),
      mBodyHalfHeight(0.0f),
      mRideBody(NULL),
      mCoreShape(NULL),
      mCoreWallShape(NULL),
      mCoreWallBody(NULL),
      mMoveWallShape(NULL),
      mMoveWallBody(NULL),
      mCoreHeight(0.0f),
      mTopShape(NULL),
      mTopHitAttr(NULL),
      mAnimator(NULL),
      mEyeAnimator(NULL),
      mMaterialAnimator(NULL),
      mShadow(NULL),
      mShadowModel(NULL),
      mShadowScale(1.0f),
      mMoveAngle(0),
      mReflectAngle(0),
      mEyeAngle(0),
      mDown01Angle(0),
      mBody01Angle(0),
      mDown02Angle(0),
      mBody02Angle(0),
      mBody03Angle(0),
      mBody04Angle(0),
      mSwayAngle(0),
      mSwaySpeedRate(1.0f),
      mKnockAngle(0),
      mLife(20),
      mEyeJoint(0xFFFF),
      mDown01Joint(0xFFFF),
      mBody01Joint(0xFFFF),
      mDown02Joint(0xFFFF),
      mBody02Joint(0xFFFF),
      mBody03Joint(0xFFFF),
      mBody04Joint(0xFFFF),
      mNextState(cEnemyTogegomaState_Ready),
      mSwaySize(0.0f),
      mMaxSpeed(0.08f),
      mSpeed(0.0f),
      mCameraTarget(mPosition),
      mJumpTarget(mPosition),
      mFreezeTimer(0xFFFF),
      mShakeAngle(0),
      mShakeRate(0.0f),
      mShakeOffset(sead::Vector3f::zero),
      mLowerDiskNum(0),
      mPhase(cTogegomaPhase_OneDisk),
      mRideFrames(0),
      mDiskDamage(0),
      mShakeDelay(0),
      mKnockTimer(0),
      mPlayerHitCooldown(0),
      mBounceTimer(0),
      mHitCooldown(0),
      mPotionDamage(0),
      mIsReflecting(false),
      mIsRidden(false),
      mIsBright(true),
      mIsEyeShut(false),
      mIsEyeOpening(false),
      mIsSwaying(false),
      mSpinsSlowly(false),
      mWasBodyHit(false),
      mKeepsArrows(true),
      mIsHitByDalian(false),
      mPlaysMaterialAnim(false),
      mHasMoveWall(false)
{
    mStunEffect.mEvent = NULL;

    sead::Vector3f cameraTarget;
    cameraTarget.setAdd(mPosition, sTogegomaOpeningCameraOffset);
    mCameraTarget = cameraTarget;
    mCoreHitDelegate = EnemyTogegomaDelegate(this, &EnemyTogegoma::onCoreHit);
    mBodyHitDelegate = EnemyTogegomaDelegate(this, &EnemyTogegoma::onBodyHit);
    mCollideDelegate = EnemyTogegomaDelegate(this, &EnemyTogegoma::onContact);
    mContactDelegate = (ContactDelegate*)&mCollideDelegate;

    mModel = createModel(1, 0, 0, true, 0, 0);
    if (mModel != NULL) {
        H3dMaterialStates* materials = mModel->mMaterialStates;
        for (s32 i = 0; i < materials->mNum; i++) {
            H3dMaterialState* material = &materials->mStates[i];
            if (material != NULL) material->mFlags |= 0x400;
        }
    }
    mModel->mFlags |= 0x90000;
    updateModelMatrix();
    createCollision();
    createAnimators();
    findJoints();
    createShadowModel();

    mStateMachine.initialize(this, 18);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 18;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &EnemyTogegoma::enterWait, &EnemyTogegoma::executeWait, NULL);
    mStateMachine.registerState(cState_OpeningPre, "cState_OpeningPre", &EnemyTogegoma::enterOpeningPre, &EnemyTogegoma::executeOpeningPre, NULL);
    mStateMachine.registerState(cState_OpeningMain, "cState_OpeningMain", &EnemyTogegoma::enterOpeningMain, &EnemyTogegoma::executeOpeningMain, NULL);
    mStateMachine.registerState(cState_OpeningEnd, "cState_OpeningEnd", &EnemyTogegoma::enterOpeningEnd, &EnemyTogegoma::executeOpeningEnd, NULL);
    mStateMachine.registerState(cState_Ready, "cState_Ready", &EnemyTogegoma::enterReady, &EnemyTogegoma::executeReady, &EnemyTogegoma::exitReady);
    mStateMachine.registerState(cState_Move, "cState_Move", &EnemyTogegoma::enterMove, &EnemyTogegoma::executeMove, &EnemyTogegoma::exitMove);
    mStateMachine.registerState(cState_Tornado, "cState_Tornado", &EnemyTogegoma::enterTornado, &EnemyTogegoma::executeTornado, &EnemyTogegoma::exitTornado);
    mStateMachine.registerState(cState_Stun, "cState_Stun", &EnemyTogegoma::enterStun, &EnemyTogegoma::executeStun, &EnemyTogegoma::exitStun);
    mStateMachine.registerState(cState_Spin, "cState_Spin", &EnemyTogegoma::enterSpin, &EnemyTogegoma::executeSpin, NULL);
    mStateMachine.registerState(cState_Ride, "cState_Ride", &EnemyTogegoma::enterRide, &EnemyTogegoma::executeRide, &EnemyTogegoma::exitRide);
    mStateMachine.registerState(cState_JumpSt, "cState_JumpSt", &EnemyTogegoma::enterJumpSt, &EnemyTogegoma::executeJumpSt, NULL);
    mStateMachine.registerState(cState_JumpEd, "cState_JumpEd", &EnemyTogegoma::enterJumpEd, &EnemyTogegoma::executeJumpEd, NULL);
    mStateMachine.registerState(cState_Damage, "cState_Damage", &EnemyTogegoma::enterDamage, &EnemyTogegoma::executeDamage, NULL);
    mStateMachine.registerState(cState_Freeze, "cState_Freeze", &EnemyTogegoma::enterFreeze, &EnemyTogegoma::executeFreeze, &EnemyTogegoma::exitFreeze);
    mStateMachine.registerState(cState_Knockdown, "cState_Knockdown", &EnemyTogegoma::enterKnockdown, &EnemyTogegoma::executeKnockdown, NULL);
    mStateMachine.registerState(cState_Transform, "cState_Transform", &EnemyTogegoma::enterTransform, &EnemyTogegoma::executeTransform, NULL);
    mStateMachine.registerState(cState_Transformdown, "cState_Transformdown", &EnemyTogegoma::enterTransformdown, &EnemyTogegoma::executeTransformdown, NULL);
    mStateMachine.registerState(cState_Die, "cState_Die", &EnemyTogegoma::enterDie, &EnemyTogegoma::executeDie, NULL);
    if (param->mFlagNums[0] != 0) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Ready);
    }
    sSoundMgr->prepareBossBgm(60);
}
