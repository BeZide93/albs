static void makeIdentity(sead::Matrix33f* out)
{
    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 1.0f;
    out->m[1][2] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
}

MojGuruGuruBar::MojGuruGuruBar(ActorParam* param)
    : Actor(param),
      unk440(NULL, NULL),
      mHitInfo(NULL),
      mBaseShape(NULL),
      mSpeedEase(NULL),
      mFreezeTimer(0xFFFF),
      mIsFrozen(false),
      mIsFireFaded(false)
{

    mHitInfo = new HitInfo();
    mModel = createModel(1, 0, 0, true, 0, 0);
    mTurnsLeft = param->mArgs[0] != 0;
    mFireNum = param->mArgs[1];
    mSpeed = param->mArgs[2];
    mStopFrames = param->mArgs[3];
    mHasStopTimer = mStopFrames != 0;
    mHasFlag = param->mFlagNums[0] != 0;
    mBarAngle = mAngle;

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Stop, "cState_Stop", &MojGuruGuruBar::enterStop, &MojGuruGuruBar::executeStop, NULL);
    mStateMachine.registerState(cState_TimerStop, "cState_TimerStop", &MojGuruGuruBar::enterTimerStop, &MojGuruGuruBar::executeTimerStop, NULL);
    mStateMachine.registerState(cState_Move, "cState_Move", &MojGuruGuruBar::enterMove, &MojGuruGuruBar::executeMove, NULL);
    initSpeed();

    Course course = sStageMgr->mLocation.mCourse;
    bool isCrossBattle = course == cCourse_CrossBattle || course == cCourse_TestCrossBattle;
    mFireRate = 1.0f;
    unk580 = 1.0f;

    // The bar of fire.
    mCollider = new Collider();
    mFireDelegate = new MojGuruGuruBarContactDelegate();
    mShape = sead::DynamicCast<CollisionShapeCapsule>(createShape(0));
    mShape->mAttribute = 0x1A0;
    mShape->mFlags |= 0x8000;
    mFireDelegate->mOwner = this;
    (bool (MojGuruGuruBar::*&)(ContactInfo*))mFireDelegate->mFunction = &MojGuruGuruBar::filterFireContact;
    mShape->update();
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)mFireDelegate, 0xFFFF);
    if (isCrossBattle) mCollider->mAttr.mDamage = 2;

    // The block in the middle.
    s32 type = cCollisionShapeType_Box;
    mBaseShape = (CollisionShapeOrientedBox*)createCollisionShape(&type);
    makeIdentity(&mBaseShape->mRotation);
    mBaseShape->mSize.x = 1.0f;
    mBaseShape->mSize.y = 1.5f;
    mBaseShape->mSize.z = 1.0f;
    mBaseShape->mPosition = mPosition;
    mBaseShape->mAttribute = 0xE3;
    mBaseShape->mFlags |= 0x80;
    mBaseShape->update();
    mCollisionBody.mShape = mBaseShape;
    s32 bodyOwnerId = mId;
    mCollisionBody.setOwner(&bodyOwnerId);
    mCollisionBody.mRoom = mRoom;
    sCollisionMgr->addBody(&mCollisionBody, 0);
    mHitDelegate = MojGuruGuruBarContactDelegate(this, &MojGuruGuruBar::onHit);

    mModel->mBoundRadius = mFireNum + 1.0f;
    EventPlayerArg arg(Actor::getEventPlayerName()->cstr(), this);
    createEventPlayerFromArg(&arg, NULL);
    for (s32 i = 0; i < mFireNum; i++) {
        xlink::HandleELink* handle = &mFireEffects[safeIndex(i, 12)];
        if (mEventPlayer.mEffects == NULL) {
            handle->mEvent = NULL;
            handle->mId = 0;
        } else {
            if (handle->mEvent != NULL && handle->mEvent->mId == handle->mId) handle->mEvent->fade();
            xlink::HandleELink effect;
            xlink::UserInstanceELink::searchAndEmit(&effect, mEventPlayer.mEffects, "ObjFire");
            *handle = effect;
        }
    }
    updateTransform();
}
