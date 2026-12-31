static inline void clear(sead::Vector3f* vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

static void clearIds(ActorIdRingBuffer* ids)
{
    ids->mIds = NULL;
    ids->mCapacity = 0;
    ids->mFirst = 0;
    ids->mNum = 0;
}

static void allocIds(ActorIdRingBuffer* ids, s32 capacity)
{
    s32* buffer = new ((sead::Heap*)NULL, 4) s32[capacity];
    if (buffer == NULL) return;
    for (s32 i = 0; i < capacity; i++) constructActorHandle(&buffer[i]);
    ids->mIds = buffer;
    ids->mCapacity = capacity;
    ids->mFirst = 0;
    ids->mNum = 0;
}

EnemyShadowLink::EnemyShadowLink(ActorParam* param)
    : EnemyBase(param, &sEnemyShadowLinkParam),
      mEntry(sShadowLinkMgr->mOpponent),
      mLinkModel(this),
      mMove(cShadowLinkMove_Toward),
      mStance(cShadowLinkStance_Normal),
      mHitFlags(0),
      mPlayerDistance(0.0f),
      mDangerDistance(0.0f),
      mCircleStep(0.0f),
      mCircleAngle(0),
      mMoveAngle(0),
      mTargetAngle(0),
      mSandRodAngle(0),
      mShadowContactDelegate(this, &EnemyShadowLink::onMoveContact),
      mSweepContactDelegate(this, &EnemyShadowLink::onSweepContact),
      mFriction(0.0f),
      mFrictionRate(0.0f),
      mIceFrictionRate(1.0f),
      mNearestAppleRedDistance(10000.0f),
      mNearestAppleGreenDistance(10000.0f),
      mClashTimer(0),
      mMoveTimer(0),
      mNoHitTimer(0),
      mStanceTimer(0),
      unkAF8(0),
      unkAFA(0),
      unkAFC(0),
      mRespawnTimer(0),
      mFrame(0),
      unkB02(0),
      mSandPillarTimer(0),
      mAvoidFrames(0),
      mCheckedAppleRedNum(0),
      mCheckedAppleGreenNum(0),
      mBoomerangId(0),
      mBombId(0),
      mWallActorId(0),
      mFairyId(0),
      mAppleGreenId(0),
      mAppleRedId(0),
      mNearestAppleGreenId(0),
      mNearestAppleRedId(0),
      mHeartId(0),
      mAttackerParentId(0),
      mIsOnGround(true),
      mIsOnCrackedIce(false),
      mWasOnCrackedIce(false),
      mIsIceAhead(false),
      mTouchesCode6(false),
      mIsPushingWall(false),
      mTouchesSandPillar(false),
      mIsSandPillarAhead(false),
      mIsOnSandPillar(false),
      mAvoidsSandPillar(false),
      mIsHit(false),
      mStopsMove(false),
      mIsInDanger(false),
      mAvoidsPlayer(false),
      mIsInvincible(false),
      mHasGravity(true),
      mIsResultWanted(false),
      mIsHookShotDone(false),
      mIsBeeNear(false),
      mWantsOtherWeapon(false),
      mAI(this),
      mWeapons(this),
      mGroundShadow(NULL),
      mOwnHitDelegate(NULL, NULL),
      mAttackDelegate(NULL, NULL),
      mOwnHitFilterDelegate(NULL, NULL)
{
    unk934[0] = 0;
    unk937[0] = 0;
    field<s32>(this, 0xA28) = 0;
    clear(&mSafePosition);
    clear(&mFaceDirection);
    clear(&mMoveDirection);
    clear(&mCarryMove);
    clear(&mTargetPosition);
    clear(&mWalkVelocity);
    clear(&mPlayerForward);
    clear(&mFromPlayer);
    clear(&mToPlayer);
    clear(&mPushedWallNormal);
    clear(&mSandPillarNormal);
    clear(&mCrackedIcePosition);
    clear(&mIceAheadPosition);
    clear(&mPlayerFront);
    clear(&mSandRodPosition);
    clear(&mGoalPosition);
    clear(&mMoveInput);
    clearIds(&mAppleRedIds);
    clearIds(&mAppleGreenIds);

    mFlags |= 8;
    setLife(mEntry->mLife);
    mWeapons.mItemX = mEntry->mItemX;
    mWeapons.mItemY = mEntry->mItemY;
    mWeapons.setLevelX(mEntry->mItemLevelX);
    mWeapons.setLevelY(mEntry->mItemLevelY);
    if (mEntry->mHasGanbariPowerUp) mMagic.setExtended(true);
    sShadowLinkMgr->startFight(mId);
    for (s32 i = 0; i < 32; i++) mHitCounts[i] = 0;

    mModel = mLinkModel.mModel;
    mAnim = mLinkModel.mUpperAnimator;
    mEnemyFlags |= 0x80000700;
    mGroundShadow = ActorProfile::get(cActorId_PlayerObject)->mShapeTable.createShadow(this, 0);
    if (mGroundShadow->isVisible()) mGroundShadow->setPosition(&mPosition);
    mContactDelegate = (ContactDelegate*)&mShadowContactDelegate;
    mBodyMask |= 4;
    mEnemyFlags |= 0x8000;
    setMoveKind(5);
    mEnemyFlags &= ~0x80100;
    updateModel(NULL, false);
    mWeapons.loadModels();

    mStateHeap.create(false);
    sead::Heap* const none = (sead::Heap*)1;
    sead::Heap* previousHeap = mStateHeap.mHeap != NULL ? sHeapMgr->setCurrentHeap(mStateHeap.mHeap) : none;
    mStateMgr = new ShadowLinkStateMgr(this);
    mStateMgr->init();
    if (previousHeap != none) sHeapMgr->setCurrentHeap(previousHeap);

    chooseCircle();
    mAttackDelegate = EnemyShadowLinkDelegate(this, &EnemyShadowLink::onAttackContact);
    mOwnHitDelegate = EnemyShadowLinkDelegate(this, &EnemyShadowLink::onOwnHit);
    mOwnHitFilterDelegate = EnemyShadowLinkDelegate(this, &EnemyShadowLink::filterOwnHit);
    setAttackDelegate((ContactDelegate*)&mAttackDelegate);
    mHitCallback = (EnemyBaseDelegate*)&mOwnHitDelegate;
    mHitFilter = (EnemyBaseDelegate*)&mOwnHitFilterDelegate;
    disablePush();
    updateModel(NULL, false);
    sSoundMgr->mShadowLink = this;
    mSmoothPosition = mPosition;
    allocIds(&mAppleRedIds, 20);
    allocIds(&mAppleGreenIds, 20);
    mEventPlayer.unk3A = 0;
}
