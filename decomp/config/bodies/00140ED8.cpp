static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

static RailPoint* pointOf(const Rail* rail, s32 index)
{
    return rail->mPoints.mPtrs != NULL ? rail->mPoints.at(index) : NULL;
}

static Rail* railOf(s32 index)
{
    if (!sMapMgr->hasRails()) return NULL;
    const sead::PtrArrayImpl* rails = sMapMgr->getRails();
    return (u32)rails->mPtrNum > (u32)index ? (Rail*)rails->mPtrs[index] : NULL;
}

static bool isOnOtherFloor(s32 floor)
{
    const f32 cUpperFloorY = 5.0f;
    if (floor == 1) return sPlayerMgr->mPlayerPosition->y < cUpperFloorY;
    if (floor == 2) return sPlayerMgr->mPlayerPosition->y >= cUpperFloorY;
    return false;
}

ObjGoroIwa::ObjGoroIwa(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mShadow(NULL),
      mCollider(new Collider()),
      mShape(createShape(0)),
      mHit(new HitInfo()),
      mBodyShape(NULL),
      mCollisionBody(NULL),
      mRadius(0.0f),
      mRailAngle(0),
      mHitCooldown(0),
      mPointIndex(1),
      mAcceleration(0.0f),
      mPendingFall(0.0f),
      mCounter(0),
      mTwinkleState(0),
      mStartDelay(param->mArgs[2]),
      mLavaY(0.0f),
      mModelScale(1.0f),
      mShrinkRate(1.0f / 45.0f),
      mIsGoingDown(false),
      mIsVisible(true),
      mIsOutOfRange(false),
      mMovesThisFrame(true),
      mIsWallHit(false),
      mIsStopped(false),
      mIsStill(false),
      mWaitsForPlayer(false)
{
    set(&mShapeOffset, 0.0f, 0.0f, 0.0f);
    mHitDelegate = ObjGoroIwaDelegate(this, &ObjGoroIwa::onHit);
    mMoveDelegate = ObjGoroIwaDelegate(this, &ObjGoroIwa::onMoveContact);
    set(&mPrevRollPosition, 0.0f, 0.0f, 0.0f);
    set(&mLastMovePosition, 0.0f, 0.0f, 0.0f);
    set(&mGroundNormal, 0.0f, 1.0f, 0.0f);
    set(&mWallNormal, 0.0f, 0.0f, 1.0f);
    set(&mRailDirection, 0.0f, 0.0f, 1.0f);
    set(&mSegmentStart, 0.0f, 0.0f, 0.0f);
    set(&mSegmentEnd, 0.0f, 0.0f, 0.0f);
    mTwinkleEffect.mEvent = NULL;

    if ((u16)param->mArgs[1] == 1 && isFlagOn(0) || isOnOtherFloor((s32)param->mFloatArg)) {
        mIsDead = true;
        return;
    }

    mTwinkleState = (u16)param->mArgs[1] == 1;
    mModel = createModel(0, param->mArgs[1], 0, true, 0, 0);
    if (mModel == NULL) {
        mIsDead = true;
        return;
    }
    mModel->setPriority(0x74);
    mModel->mFlags |= 0x40000000;
    makeMatrixY(&mModel->mMatrix, mAngle, &mPosition);
    if (getActorId() != cActorId_ObjGoroIwa) mModelScale = 2.0f;
    set(&mModel->mScale, mModelScale, mModelScale, mModelScale);
    mModel->mFlags |= 0x40000000;

    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mShape->mFlags |= 0x100000;
    mDefaultHitAttr = mHitAttr = getHitAttr(0);
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);
    set(&mShapeOffset, 0.0f, 0.0f, 0.0f);
    mRadius = getShapeHalfSize(0, 1);

    s32 railIndex = param->mRails[0];
    s32 pointIndex = param->mRails[1];
    if (railIndex < 0 || pointIndex < 0) {
        mIsDead = true;
        return;
    }
    mRail = railOf(railIndex);
    const RailPoint* point = mRail != NULL ? pointOf(mRail, pointIndex) : NULL;
    if (point == NULL || point->mIsLast) {
        mIsDead = true;
        return;
    }

    mViewDistanceSq = 196.0f;
    s32 kind = 0;
    s32 actorId = getActorId();
    if (actorId == cActorId_ObjGoroIwa) {
        kind = mRail->mArgs[0];
        mShape->mAttribute = 0xA0;
        mShape->mFlags &= ~0x1F00;
        ActorStageWork* stageWork = sActorMgr->mStageWork;
        mMovesThisFrame = stageWork->mMovesNextGoroIwa;
        stageWork->mMovesNextGoroIwa = !stageWork->mMovesNextGoroIwa;
    } else if (actorId == cActorId_ObjGoroIron) {
        kind = 2;
        mShape->mAttribute = 0xE0;
        mShape->mFlags &= ~0x1F00;
    } else if (actorId == cActorId_ObjGoroNeedle) {
        kind = 3;
        createCollisionBody();
        mShape->mAttribute = 0xE0;
        mShape->mFlags &= ~0x1F00;
    }
    mRollParam = &sObjGoroIwaParams[kind];

    sead::Vector3f start = point->mPosition;
    start.y += mRadius;
    mPrevPosition = start;
    mPosition = start;
    mShape->mFlags |= 0x2000;
    mShape->mPosition = mPosition;
    mShape->update();
    mSegmentStart = start;
    mPointIndex = pointIndex + 1;
    mShadow = createShadow(0);
    if (mShadow == NULL) {
        mIsDead = true;
        return;
    }
    mShadow->followActor();
    mRotation = sIdentityQuat;

    mStateMachine.initialize(this, 7);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.registerState(cState_RailTrail, "cState_RailTrail", &ObjGoroIwa::enterRailTrail, &ObjGoroIwa::executeRailTrail, NULL);
    mStateMachine.registerState(cState_Free, "cState_Free", &ObjGoroIwa::enterFree, &ObjGoroIwa::executeFree, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &ObjGoroIwa::enterWait, &ObjGoroIwa::executeWait, &ObjGoroIwa::exitWait);
    mStateMachine.registerState(cState_Wait2, "cState_Wait2", &ObjGoroIwa::enterWait2, &ObjGoroIwa::executeWait2, &ObjGoroIwa::exitWait2);
    mStateMachine.registerState(cState_Invisible, "cState_Invisible", &ObjGoroIwa::enterInvisible, &ObjGoroIwa::executeInvisible, NULL);
    mStateMachine.registerState(cState_Fall, "cState_Fall", &ObjGoroIwa::enterFall, &ObjGoroIwa::executeFall, &ObjGoroIwa::exitFall);
    mStateMachine.registerState(cState_Lava, "cState_Lava", &ObjGoroIwa::enterLava, &ObjGoroIwa::executeLava, NULL);
    if (point->mArgs[1] != 0) {
        mSegmentEnd = start;
        mPointIndex--;
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_RailTrail);
        mVelocity.setMul(mRailDirection, mRollParam->mStartSpeed);
    }

    mCalcsOutOfRange = true;
    mPrevRollPosition = mPosition;
    mLastMovePosition = mPosition;
    if ((u16)param->mArgs[3] != 0) {
        mWaitsForPlayer = true;
        set(&mVelocity, 0.0f, 0.0f, 0.0f);
    }
    mStartDelay = param->mArgs[2];
    if (mStartDelay != 0) {
        const RailPoint* firstPoint = pointOf(mRail, 0);
        if (firstPoint == NULL) {  // the wrong way around, so the way from the first point is never taken off
            f32 x = firstPoint->mPosition.x - mPosition.x;
            f32 z = firstPoint->mPosition.z - mPosition.z;
            mStartDelay -= (s32)(__builtin_sqrtf(x * x + z * z) / mRollParam->mMaxSpeed);
        }
    }
}
