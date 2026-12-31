static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

ObjMediumGanonBallChild::ObjMediumGanonBallChild(ActorParam* param)
    : Actor(param),
      mShadow(createShadow(0)),
      mOwnContactDelegate(this, &ObjMediumGanonBallChild::onContact),
      unk484(sead::Vector3f::zero),
      mShadowScale(sead::Vector3f::ones),
      mSpeed(0.0f),
      mPlayerHeight(mStartPosition.y),
      mHasHitWall(false),
      mLifeTimer(0, 1.0f),
      mSlowdownTimer(0xFFFF, 1.0f / 65535.0f),
      unk46C(0, 1.0f)
{
    set(&mCollisionOffset, 0.0f, 0.5f, 0.0f);
    mColor.r = cColorElementMin;
    mColor.g = cColorElementMin;
    mColor.b = cColorElementMin;
    mColor.a = cColorElementMax;
    mBallEffect.mEvent = NULL;

    mShape = createShape(0);
    mShape->mFlags |= 8;
    mShape->mFlags |= 0x10000;
    mCollider = new Collider();
    mShape->mPosition = mPosition;
    mShape->update();
    s32 ownerId = mId;
    initCollider(mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mOwnContactDelegate, 0xFFFF);

    mStateMachine.initialize(this, 2);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.registerState(cState_Attack, "cState_Attack", &ObjMediumGanonBallChild::enterAttack, &ObjMediumGanonBallChild::executeAttack, &ObjMediumGanonBallChild::exitAttack);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjMediumGanonBallChild::enterDelete, &ObjMediumGanonBallChild::executeDelete, &ObjMediumGanonBallChild::exitDelete);
    mStateMachine.change(cState_Attack);

    if (mShadowScale.x != 0.0f || mShadowScale.y != 0.0f || mShadowScale.z != 0.0f) {
        mShadow->setPosition(&mPosition);
        sead::Vector3f shadowScale;
        set(&shadowScale, mShadowScale.x, 1.0f, mShadowScale.z);
        mShadow->setScale(&shadowScale);
    }

    // The color and the height of the ball that it comes from.
    Actor* parent = sActorMgr->mTable.findById(mParentId);
    if (parent != NULL && parent->getActorId() == cActorId_ObjMediumGanonBall) {
        const ObjMediumGanonBall* ball = sead::DynamicCast<ObjMediumGanonBall>(parent);
        mColor = ball->mColor;
        mPlayerHeight = ball->mPlayerHeight;
    }
}
