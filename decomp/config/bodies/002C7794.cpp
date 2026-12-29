// The two ends of the roller have models of their own.
static s32 getSegmentModelIndex(s32 segment, s32 length)
{
    if (segment == 0) return 2;
    return segment == length - 1 ? 1 : 0;
}

MojNeedleRoller::MojNeedleRoller(ActorParam* param)
    : Actor(param),
      mAngleCos(1.0f),
      mAngleSin(0.0f),
      mRollAngle(0),
      mShape((CollisionShapeOrientedBox*)createShape(0)),
      mAttackShape((CollisionShapeOrientedBox*)createShape(0)),
      mCollisionBody(new CollisionBody()),
      mWallDelegate(this, &MojNeedleRoller::onWallContact),
      mLength(0),
      mSpeed(0.03f),
      mIceTimer(0),
      mWallCheckTimer(0),
      mRestTimer(0),
      mRestFrames(0),
      mIsReversed(false),
      mHasHitWall(false),
      mIsHitByIce(false),
      mIsSolid(false),
      mHitDelegate(this, &MojNeedleRoller::onHit)
{
    mModels.mPtrNum = 0;
    mModels.mPtrNumMax = 0;
    mModels.mPtrs = NULL;
    mContactDelegate = (ContactDelegate*)&mWallDelegate;

    mLength = param->mArgs[0];
    if (mLength <= 0) mLength = 5;
    switch (param->mArgs[1]) {
    case 1:
        mSpeed = 0.08f;
        break;
    case 2:
        mSpeed = 0.03f;
        break;
    default:
        mSpeed = 0.05f;
        break;
    }
    if (param->mArgs[2] == 1) mIsSolid = true;
    mRestFrames = param->mArgs[3];

    sead::allocatePtrArrayBuffer(&mModels, mLength, NULL, 4);
    mSegments.allocBuffer(mLength);

    // The first ten models lie in the roller's own heap.
    sead::Heap* const cUnchanged = (sead::Heap*)1;
    mModelHeap.create(false);
    sead::Heap* modelHeap = mModelHeap.mHeap;
    sead::Heap* previousHeap = modelHeap != NULL ? sHeapMgr->setCurrentHeap(modelHeap) : cUnchanged;
    s32 segment = 0;
    for (; segment < 10 && segment < mLength; segment++) {
        mModels.pushBack(createModel(1, 0, getSegmentModelIndex(segment, mLength), true, 0, 0));
    }
    if (previousHeap != cUnchanged) sHeapMgr->setCurrentHeap(previousHeap);
    for (; segment < mLength; segment++) {
        mModels.pushBack(createModel(1, 0, getSegmentModelIndex(segment, mLength), true, 0, 0));
    }

    sinCos(&mAngleSin, &mAngleCos, mAngle);
    mShape->mSize.x = mLength * 0.5f;
    mShape->mSize.z = 0.4f;
    mAttackShape->mSize.x = mShape->mSize.x;
    mAttackShape->mSize.z = 0.6f;

    mCollisionBody->mShape = mShape;
    mCollisionBody->update();
    s32 bodyOwnerId = mId;
    mCollisionBody->setOwner(&bodyOwnerId);
    mCollisionBody->mRoom = mRoom;
    sCollisionMgr->addBody(mCollisionBody, 2);
    mCollisionBody->mIsEnabled = mIsSolid;
    updateSegments();

    s32 ownerId = mId;
    initCollider(&mCollider, mAttackShape, mHitAttr, &ownerId, mRoom, NULL, 0xFFFF);
    mShape->mFlags |= 8;
    mShape->mFlags |= 0x100000;
    mAttackShape->mFlags |= 8;
    mAttackShape->mFlags |= 0x100000;

    mStateMachine.initialize(this, 4);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojNeedleRoller::enterWait, &MojNeedleRoller::executeWait, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojNeedleRoller::enterMove, &MojNeedleRoller::executeMove, NULL);
    mStateMachine.registerState(cState_Ice, "cState_Ice", &MojNeedleRoller::enterIce, &MojNeedleRoller::executeIce, NULL);
    mStateMachine.registerState(cState_Vibration, "cState_Vibration", &MojNeedleRoller::enterVibration, &MojNeedleRoller::executeVibration, NULL);
    if (param->mFlagNums[0] != 0) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Move);
    }
}
