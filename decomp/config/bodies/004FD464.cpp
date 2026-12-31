static void addShadow(EnemyParts* parts, Shadow* shadow)
{
    if (parts->mShadowNum >= 7) return;
    for (s32 i = 0; i < parts->mShadowNum; i++) {
        if (parts->mShadows[i] == shadow) return;
    }
    parts->mShadows[parts->mShadowNum] = shadow;
    parts->mShadowNum++;
}

EnemyBase::EnemyBase(ActorParam* param, EnemyParam* enemyParam)
    : Actor(param), mModel(NULL), mAnim(NULL), mAnimTime(0), mMaterialAnim(NULL), mShadow(NULL), mAttack(new Collider()), mAttackShape(NULL), mAttack2(NULL),
      mAttack2Shape(NULL), mBodyShape(NULL), mBody2Shape(NULL), mGuardContact(new GuardContact()), mHit(new HitInfo()), mHitCallback(&mHitDelegate),
      mHitFilter(&mHitFilterDelegate), mPushFilter(&mPushFilterDelegate), mAttackOffset(sead::Vector3f::zero), mAttackSize(sead::Vector3f::ones),
      mBodyOffset(sead::Vector3f::zero), mBodySize(sead::Vector3f::ones), mAttack2Offset(sead::Vector3f::zero), mAttack2Size(sead::Vector3f::ones),
      mBody2Offset(sead::Vector3f::zero), mBody2Size(sead::Vector3f::ones), mBody2HitAttr(NULL), mCheckedHitAttr(NULL), mCheckedBody(0), mHitBody(0),
      mCollisionOffset(sead::Vector3f::zero), mCollisionRadius(1.0f), mCurrentCollisionRadius(1.0f), mPushRate(1.0f),
      mUncorrectedPosition(sead::Vector3f::zero), mDeathKind(8), mResource(NULL), mModelScale(sead::Vector3f::ones), mScale(1.0f), mCurrentScale(1.0f),
      mShadowScale(1.0f), mAngleSpeed(0), mPitch(0), mPitchSpeed(0), mLife(4), mLifeMax(4), mPrevLife(4), mLifeBeforeFall(4),
      mReaction(new EnemyReaction(this)), mGuardDelegate(NULL, NULL), mHitDelegate(NULL, NULL),
      mHitFilterDelegate(NULL, NULL), mPushFilterDelegate(NULL, NULL), mCollisionDelegate(NULL, NULL), mSinkOffset(0.0f), mTargetSinkOffset(0.0f), mBodyMask(0x1F08), mPushMask(0x36), mCodeMask(0xDDF),
      mWallNormal(sead::Vector3f::zero), mEnemyFlags(0x1F390003), mStatus(0x3000), mPrevStatus(0x3000), mDefaultAnimBlend(10), mAnimBlend(10),
      mWasCollisionSmall(false), mIsCollisionSmall(false), mExtraSphereMask(0), mSandPillarFrames(0), mSandPillarPosition(sead::Vector3f::zero),
      mHasNormalColor(1), mStunAnim(-1), mStunSwing(-1), mFloatsWhileStunned(false), mDropItem(-1), mFaintFrames(90), mFaintFramesLeft(0),
      mCutInvincibleFrames(-1), mStabInvincibleFrames(-1), mEffectHeight(1.2f), mHookShotId(0), mPullingHookShotId(0), mAttackerId(0),
      mPushVelocity(sead::Vector3f::zero), mMoveKind(0), mOwnUpdateCollision(NULL), mOwnUpdateModel(NULL), mOwnModelPosition(NULL), mOwnBodyShape(NULL),
      mOwnBody2Shape(NULL), mOwnAttackShape(NULL), mOwnAttack2Shape(NULL), mOwnPlayAnim(NULL), mAfterAnim(NULL), mNormalColor(0xFFFFFFFF),
      mIsColorDirty(false), mKeepsCameraFocus(false), mIsAnimStarted(false), mStunPosition(sead::Vector3f::zero), mPotionDamage(0),
      mItemPosition(sead::Vector3f::zero), mIsBoss(false), mIsCheckingExtraSpheres(false), mIsInitialized(false), mLookDistanceSq(0.0f), mLookKind(2),
      mFlashAlpha(getFlashColor(0)->a), mIgnoresSameKind(false), mStaysStunned(false), mDropHeight(0.0f), mHasDeathEffect(true), mPulseKind(0),
      mCurrentPulseKind(0), mIsPulsing(false), mPulseBaseColor(0x80808080), mPulseColor(sDefaultPulseColor.unk0), mPulseRiseFrames(10), mPulseFallFrames(20),
      mPulsePauseFrames(40), mFastPulseRiseFrames(10), mFastPulseFallFrames(15), mFastPulsePauseFrames(5), unk882(0), mBreakMaterial(0), mIceReaction(0),
      mIsBeeTarget(true), mReactionNum(0), mDieModelHeight(0.0f), mIsDying(false), mFallChecksAround(false), unk89E(false), unk89F(false), mLastShockWaveId(0),
      mLastTornadoId(0), mMovement(sead::Vector3f::zero), mIsCheckingMainSphere(false), mIsInDungeonGanon(false), mIsOutsideDungeons(false),
      mIsItemUsedByPlayer(true), mIsInDungeonHera(false)
{
    mShadowOffset.x = 0.0f;
    mShadowOffset.y = 0.0f;
    mShadowOffset.z = 0.0f;
    mModelOffset.x = 0.0f;
    mModelOffset.y = 0.0f;
    mModelOffset.z = 0.0f;
    mJointModels.mOffset = 40;
    unk3CC = 1;

    for (s32 i = 0; i < 7; i++) {
        mParts.mModels[i].mModel = NULL;
        mParts.mModels[i].mFlags = 0xB;
        mParts.mModels[i].mAlpha = 1.0f;
        mParts.mShadows[i] = NULL;
        mParts.mAttacks[i] = NULL;
        mParts.mBodies[i] = NULL;
    }

    if ((enemyParam->mFlags & 1) == 0) {
        s32 resourceIndex = enemyParam->mResourceIndex;
        ModelResource* resource = mProfile->mModelResources[enemyParam->mModelIndex];
        if (resourceIndex < 0) resourceIndex = resource->findModelIndex(enemyParam->mResourceName);
        s32 partFlags = enemyParam->mPartFlags;
        mResource = mProfile->mModelResources[enemyParam->mModelIndex];
        mModel = Actor::createModel(enemyParam->mModelFlags | 1, enemyParam->mModelIndex, resourceIndex, true, 0, 0);
        u8 flags = partFlags | 4;
        mParts.addModel(mModel, &flags, -1.0f);
        mEnemyFlags |= 0x400;
    }
    if ((enemyParam->mFlags & 2) == 0) createShapes(&enemyParam->mShapes);

    typedef bool (EnemyBase::*ContactFunction)(ContactInfo*);
    mCollisionDelegate.mOwner = this;
    (ContactFunction&)mCollisionDelegate.mFunction = &EnemyBase::onCollide;
    mContactDelegate = (ContactDelegate*)&mCollisionDelegate;

    if ((enemyParam->mFlags & 4) == 0 && mProfile && mProfile->mShapeTable.hasShadow(0) && mProfile->mShapeTable.getShadow(0)) {
        mShadow = createShadow(0);
        if (mShadow) addShadow(&mParts, mShadow);
    }
    if (mDefaultHitAttr) {
        mLifeMax = mDefaultHitAttr->mLife;
        mLife = mDefaultHitAttr->mLife;
    }
    if (sStageMgr) {
        Course course = sStageMgr->mLocation.mCourse;
        if (course == cCourse_DungeonGanon) {
            mIsInDungeonGanon = true;
        } else if (course == cCourse_DungeonHera) {
            mIsInDungeonHera = true;
        }
    }
}
