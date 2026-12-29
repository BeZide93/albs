MojTreasureBoxBase::MojTreasureBoxBase(ActorParam* param, const char* animName)
    : InteractActor(param),
      mLandTimer(0),
      mHasLight(false),
      mIsAlwaysInRange(false),
      mState(cTreasureBoxState_Wait),
      mModel(NULL),
      mAnimator(NULL),
      mHalfHeight(1.0f),
      mCollisionBody(new CollisionBody()),
      mCameraEvent(new CameraEvent("\225\363\224\240\203\103\203\170\203\223\203\147" /* 宝箱イベント */, mId, 7, true)),
      mBaseActorId(0),
      mSandDiver((EnemyBase*)this, &mPosition, false, 0.7f, 0.5f),
      mCameraEndFrames(0),
      mShadow(NULL)
{
    unk475 = 0;
    mIsTalkRequested = (sMiniGameMgr->mFlags & 8) != 0;
    unk477 = 0;

    if (animName == NULL) {
        mModel = createModel(0, 0, 0, true, 0, 0);
    } else {
        mModel = createModel(1, 0, 0, true, 0, 0);
        mAnimator = new Animator(1, sEmptyString, 1);
        mAnimator->loadResource(0, animName, mProfile->mModelResources[0]);
        mAnimator->createBuffers(-1, -1, NULL);
        AnimRequest request(0, 10, false);
        mAnimator->play(&request);
    }

    mContactDelegate = (ContactDelegate*)&mBodyDelegate;
    createInteractShape(0);
    registerInteractCollider();
    if (mInteractShape != NULL) mHalfHeight = getShapeHalfSize(0, 1);
    mInteractShape->mAttribute = 0x60;
    mInteractShape->mFlags = mInteractShape->mFlags & ~0x700 | 0x200;
    mInteractShape->mFlags = mInteractShape->mFlags & ~0x1800 | 0x1000;
    mInteractShape->mFlags |= 0x80;
    mCollisionBody->mShape = mInteractShape;
    s32 ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->update();
    mCollisionBody->mRoom = mRoom;
    sCollisionMgr->addBody(mCollisionBody, 1);

    mHasLight = mArgs[2] == 1;
    TreasureBoxState state = cTreasureBoxState_Wait;
    bool hasAppearFlag = mFlagNums[0] != 0;
    bool isAppearFlagOn = isFlagOn(0);
    if (mArgs[3] == 1) {
        state = cTreasureBoxState_Buried;
        removeInteractCollider();
    } else if (mArgs[3] == 2) {
        state = cTreasureBoxState_PlacedInSand;
    }
    if (mIsTalkRequested) {
        state = cTreasureBoxState_MiniGame;
    } else if (state == cTreasureBoxState_Wait) {
        if (hasAppearFlag && !isAppearFlagOn) state = cTreasureBoxState_Hidden;
    } else if (hasAppearFlag && isAppearFlagOn) {
        // Out of the sand already.
        if (state == cTreasureBoxState_Buried) {
            registerInteractCollider();
        } else {
            mPosition.y += 2.5f;
        }
        state = cTreasureBoxState_Wait;
    }
    changeState(state);

    if (isFlagOn(1)) {
        // It has been opened.
        unk475 = 1;
        if (mAnimator != NULL) {
            AnimTrack* track = mAnimator->mTracks;
            if (track->mFrame != 0.0f) {
                track->mFrame = 0.0f;
                track->mIsFrameSet = true;
            }
        }
        mModel->setMeshVisible(false, 0);
        mModel->setMeshVisible(false, 1);
        setFlag(1, true);
        removeInteractCollider();
        if (mIsTalkRequested) sMiniGameMgr->mTreasureNum++;
    }
    updateModel();

    mBaseActorId = 0;
    mBodyDelegate = MojTreasureBoxDelegate(this, &MojTreasureBoxBase::onBodyContact);
    registerEventReceiver();
    if (mArgs[1] != 2) mFlags |= 9;
    if (mArgs[3] == 1) mIsAlwaysInRange = true;
}
