static CollisionShape* createSphere()
{
    s32 type = cCollisionShapeType_Sphere;
    return createCollisionShape(&type);
}

static inline void clear(sead::Vector3f* vector)
{
    vector->x = 0.0f;
    vector->y = 0.0f;
    vector->z = 0.0f;
}

ObjJavelin::ObjJavelin(ActorParam* param)
    : Actor(param),
      mThrowGuide(&mPosition, NULL),
      mLineDelegate(NULL),
      mModel(NULL),
      mShadow(new Shadow(this, 0)),
      mShape(createSphere()),
      mState(cJavelinState_Fly),
      mStateTimer(0),
      mPitch(0),
      mRoll(0),
      mHitActorId(0),
      mRotationRate(0.1f),
      mShadowRate(0.0f),
      mIsPlayerTouched(false)
{
    mDefaultLineDelegate.mListener = static_cast<ObjJavelin_40C*>(this);
    (bool (ObjJavelin_40C::*&)(ContactInfo*))mDefaultLineDelegate.mFunction = &ObjJavelin_40C::onLineContact;
    mHitDelegate = ObjJavelinDelegate(this, &ObjJavelin::onHit);
    mMoveDelegate = ObjJavelinDelegate(this, &ObjJavelin::onMoveContact);
    clear(&mHitActorPosition);
    clear(&mHitPosition);
    clear(&mTipOffset);
    clear(&mLineStart);

    f32 scale = 1.0f;
    Actor* parent = param->mParentId != 0 ? sActorMgr->mTable.findById(param->mParentId) : NULL;
    const ActorProfile* profile = parent != NULL ? parent->mProfile : NULL;
    if (profile != NULL) {
        if (profile->mId == cActorId_EnemyShooterSpear) {
            mDefaultHitAttr = mHitAttr = getHitAttr(0);
        } else if (profile->mId == cActorId_EnemyMoriblinShooterSpear) {
            mDefaultHitAttr = mHitAttr = getHitAttr(1);
        } else {
            mDefaultHitAttr = mHitAttr = getHitAttr(2);
            scale = 1.1f;
        }
        const ModelResource* resource = profile->mModelResources[0];
        if (resource != NULL) {
            ModelCreateArg arg((ModelData*)resource->mModels.at(param->mArgs[1]));
            mModel = createActorModel(&arg);
            Actor* owner = mModel != NULL ? sead::DynamicCast<Actor>(parent) : NULL;
            if (owner != NULL) {
                mModel->setGroundMaterial(owner->getModelGroundMaterial());
                mModel->setGroundKind(owner->getModelGroundKind());
            }
        }
    }
    if (mModel == NULL) {
        mIsDead = true;
        return;
    }

    mModel->mFlags |= 0x40000000;
    mModel->mScale.x = scale;
    mModel->mScale.y = scale;
    mModel->mScale.z = scale;
    mShadow->setVisible(true);
    makeVector(&mVelocity, mAngle, 0.1f);
    mVelocity.y = 0.0f;
    mShape->mPosition = param->mPosition;
    ((CollisionShapeSphere*)mShape)->mRadius = 0.2f;
    mHitDelegate = ObjJavelinDelegate(this, &ObjJavelin::onHit);
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mHitDelegate, 0xFFFF);
    makeVector(&mCollider.mAttr.mAttackDirection, param->mAngleY, 1.0f);
    mCollider.mAttr.mAttackDirection.y = 0.0f;
    mContactDelegate = (ContactDelegate*)&mMoveDelegate;
    mLineDelegate = &mDefaultLineDelegate;
    mContactOptions |= 1;
    updateModel(false);
    changeState(cJavelinState_Fly);
}
