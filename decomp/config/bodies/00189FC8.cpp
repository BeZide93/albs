static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

static CollisionShapeCapsule* createCapsule()
{
    CollisionShapeCapsule* capsule = new CollisionShapeCapsule;
    if (capsule == NULL) return NULL;
    const f32 cMax = 3.40282347e38f;
    set(&capsule->mPosition, 0.0f, 0.0f, 0.0f);
    set(&capsule->mPrevPosition, 0.0f, 0.0f, 0.0f);
    set(&capsule->mLastPosition, 0.0f, 0.0f, 0.0f);
    capsule->mAttribute = 0;
    capsule->mFlags = 0;
    capsule->mIsPlaced = false;
    set(&capsule->mMin, cMax, cMax, cMax);
    set(&capsule->mMax, -cMax, -cMax, -cMax);
    capsule->unk4C = 0;
    capsule->unk50 = 0;
    capsule->mType = cCollisionShapeType_Capsule;
    capsule->mStart = sead::Vector3f::zero;
    capsule->mEnd = (sead::Vector3f&)sead::Vector3f::ex;
    capsule->mRadius = 0.0f;
    return capsule;
}

static EasedValue* createEasedValue(f32 from, f32 to, f32 step)
{
    EasedValue* value = new EasedValue;
    if (value == NULL) return NULL;
    value->mFrom = from;
    value->mTo = to;
    value->mStep = step;
    value->mProgress = 0.0f;
    value->mValue = from;
    value->unk14 = 0;
    value->unk18 = 0;
    return value;
}

ObjBombBase::ObjBombBase(ActorParam* param)
    : CarryObject(param, false),
      mBombModel(NULL),
      mAnimator(NULL),
      mShadow(createShadow(0)),
      unk530(0),
      mSafePosition(param->mPosition),
      mBaseScale(param->mScale),
      mContactNormal(sead::Vector3f::zero),
      mFloorMove(sead::Vector3f::zero),
      mCarrierY(param->mPosition.y),
      mScaleRate(1.0f),
      mBodyShape(NULL),
      mExplosionShape(NULL),
      mMoveDelegate(this, &ObjBombBase::onMoveContact),
      mColliderDelegate(NULL, NULL),
      mExplosionDelegate(NULL, NULL),
      mBodyDelegate(NULL, NULL),
      unk67C(0),
      mHasLanded(false),
      mWallNormal(sead::Vector3f::zero),
      mDeceleration(sead::Vector3f::zero),
      mFuseTimer(180, 1.0f),
      mModelAngleX(0),
      mDecelerationRate(NULL),
      mThrowBaseY(mPosition.y),
      mSinkOffset(0.0f),
      mKind((BombKind)param->mArgs[2]),
      mThrowerKind((BombKind)param->mArgs[2]),
      mIsJumpRequested(false),
      mHit(new HitInfo()),
      mThrowDistance(-1.0f),
      mReboundPower(0.0f),
      mJumpKind(cBombJump_Big),
      mExplosionScale(1.0f),
      mLevel(2),
      mScaleUpFrames(1),
      mIsUnderCeiling(false),
      mIsOnMovingFloor(false),
      mIsInWaterfall(false)
{

    mLevel = param->mArgs[1];
    mCurrentRoom = sMapMgr->getCurrentRoom();
    mRoomCheckFrames = 10;
    set(&mRoomChangePosition, 0.0f, 0.0f, 0.0f);
    mIsCheckingRoom = false;
    mStillFrames = 0;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mCeilingFilter = ObjBombContactDelegate(this, &ObjBombBase::isCeiling);

    if (mKind == cBombKind_Player || mKind == cBombKind_ShadowLink) {
        if (mLevel == 1) {
            mBombModel = createModel(1, 1, 0, true, 0, 0);
        } else if (mLevel == 3) {
            mBombModel = createModel(1, 3, 0, true, 0, 0);
        } else {
            mBombModel = createModel(1, 0, 0, true, 0, 0);
        }
        if (mLevel == 3) mExplosionScale *= 1.7f;
    } else if (getActorId() == cActorId_ObjBombIce) {
        mBombModel = createModel(1, 0, 0, true, 0, 0);
    } else {
        mBombModel = createModel(1, 2, 0, true, 0, 0);
    }
    mModel = mBombModel;
    mModel->mFlags |= 0x40000000;
    set(&mModel->mScale, mBaseScale.y, mBaseScale.y, mBaseScale.y);
    mShadow->setVisible(true);

    if (getActorId() != cActorId_ObjBombIce) {
        mAnimator = new Animator(1, sEmptyString, 1);
        if (mLevel == 1) {
            mAnimator->loadResource(0, "BombR", mProfile->mModelResources[1]);
        } else if (mLevel == 3) {
            mAnimator->loadResource(0, "BombM", mProfile->mModelResources[3]);
        } else {
            mAnimator->loadResource(0, "BombS", mProfile->mModelResources[0]);
        }
        mAnimator->createBuffers(-1, -1, NULL);

        AnimRequest request;
        request.mTrackNumMax = 3;
        request.mTracks = request.mTrackBuffer;
        request.mBlendFrames = 10;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = 0;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        mAnimator->mTracks->mSpeed = 0.0f;
    }
    updateModel();

    createInteractShape(0);
    mBodyShape = mInteractShape;
    mBodyShape->mAttribute = 0x240;
    mBodyShape->mFlags = (mBodyShape->mFlags & ~0x700) | 0x500;
    mBodyShape->mPosition = mPosition;
    mBodyShape->update();
    registerInteractCollider();
    if (getActorId() == cActorId_ObjBombIce) removeInteractCollider();

    mStateMachine.initialize(this, 12);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 12;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjBombBase::enterWait, &ObjBombBase::executeWait, NULL);
    mStateMachine.registerState(cState_Lifted, "cState_Lifted", &ObjBombBase::enterLifted, &ObjBombBase::executeLifted, NULL);
    mStateMachine.registerState(cState_Thrown, "cState_Thrown", &ObjBombBase::enterThrown, &ObjBombBase::executeThrown, &ObjBombBase::exitThrown);
    mStateMachine.registerState(cState_JumpThrown, "cState_JumpThrown", &ObjBombBase::enterJumpThrown, &ObjBombBase::executeJumpThrown, NULL);
    mStateMachine.registerState(cState_OnGround, "cState_OnGround", &ObjBombBase::enterOnGround, &ObjBombBase::executeOnGround, NULL);
    mStateMachine.registerState(cState_WaterFloor, "cState_WaterFloor", &ObjBombBase::enterWaterFloor, &ObjBombBase::executeWaterFloor, NULL);
    mStateMachine.registerState(cState_Explose, "cState_Explose", &ObjBombBase::enterExplose, &ObjBombBase::executeExplose, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &ObjBombBase::enterErase, &ObjBombBase::executeErase, NULL);
    mStateMachine.registerState(cState_FallValley, "cState_FallValley", &ObjBombBase::enterFallValley, &ObjBombBase::executeFallValley, NULL);
    mStateMachine.registerState(cState_ScaleUp, "cState_ScaleUp", &ObjBombBase::enterScaleUp, &ObjBombBase::executeScaleUp, NULL);
    mStateMachine.registerState(cState_DeepWaterErase, "cState_DeepWaterErase", &ObjBombBase::enterDeepWaterErase, &ObjBombBase::executeDeepWaterErase, NULL);
    mStateMachine.registerState(cState_SandValley, "cState_SandValley", &ObjBombBase::enterSandValley, &ObjBombBase::executeSandValley, NULL);

    EventPlayerArg eventArg(Actor::getEventPlayerName()->cstr(), this);
    eventArg.mVariation = mLevel == 2 || mLevel == 1 ? 0 : 1;
    createEventPlayerFromArg(&eventArg, NULL);
    if (mKind == cBombKind_ShortFuse) mFuseTimer.start(40);

    HitAttr* hitAttr = getHitAttr(0);
    HitAttr* explosionAttr = getHitAttr(1);
    mHitAttr = hitAttr;
    mDefaultHitAttr = hitAttr;
    mExplosionShape = createCapsule();
    mExplosionShape->mAttribute = 0xE0;
    mExplosionShape->mFlags |= 0x8000;
    setExplosionRadius(mExplosionScale * 0.5f);
    mExplosionShape->update();

    mColliderDelegate = ObjBombContactDelegate(this, &ObjBombBase::onColliderHit);
    s32 ownerId = mId;
    initCollider(&mCollider, mExplosionShape, hitAttr, &ownerId, mRoom, (ContactDelegate*)&mColliderDelegate, 0xFFFF);
    mCollider.mIsEnabled = false;
    mExplosionDelegate = ObjBombContactDelegate(this, &ObjBombBase::onColliderHit);
    ownerId = mId;
    initCollider(&mExplosionCollider, mExplosionShape, explosionAttr, &ownerId, mRoom, (ContactDelegate*)&mExplosionDelegate, 0xFFFF);
    mExplosionCollider.mIsEnabled = false;

    if (mKind != cBombKind_Player) mExplosionCollider.mAttr.mDamage *= 2;
    const Course course = sStageMgr->mLocation.mCourse;
    if (course == cCourse_CrossBattle || course == cCourse_TestCrossBattle) {
        const s16 damage = mLevel == 3 ? 8 : 4;
        mCollider.mAttr.mDamage = damage;
        mExplosionCollider.mAttr.mDamage = damage;
    } else if (mKind == cBombKind_Player && mLevel == 3) {
        mCollider.mAttr.mDamage = 24;
    }

    mBodyDelegate = ObjBombContactDelegate(this, &ObjBombBase::onBodyHit);
    mDecelerationRate = createEasedValue(0.012f, 0.0f, 0.04f);

    switch (param->mArgs[0]) {
    case 1:
        mThrowDistance = param->mFloatArg;
        mStateMachine.change(cState_Thrown);
        break;
    case 3:
        mScaleUpFrames = param->mArgs[3] < 1 ? 1 : param->mArgs[3];
        mStateMachine.change(cState_ScaleUp);
        break;
    default:
        mStateMachine.change(cState_Wait);
        break;
    }
}
