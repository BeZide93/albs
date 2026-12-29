static inline void set(sead::Vector3f* vector, f32 x, f32 y, f32 z)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
}

ObjMediumGanonBall::ObjMediumGanonBall(ActorParam* param)
    : Actor(param),
      mShadow(createShadow(0)),
      mSwordDelegate(this, &ObjMediumGanonBall::onSwordContact),
      mEarlySwingDelegate(this, &ObjMediumGanonBall::onEarlySwing),
      mAttackDelegate(this, &ObjMediumGanonBall::onAttackContact),
      mAcceleration(sead::Vector3f::zero),
      mMoveStart(sead::Vector3f::zero),
      mRallyNum(0),
      mLevel((u16)mArgs[2] == 1 ? 3 : mArgs[0]),
      mColorLevel(0),
      mHitChance(0),
      mCanReflect(true),
      mHitsGanon(false),
      mIsPair((u16)mArgs[2] == 1),
      mIsConstructing(true),
      mSpeed(0.0f),
      mSpeedTimer(0, 1.0f),
      mGuardTimer(0, 1.0f),
      unk49C(0xFFFF, 1.0f / 65535.0f),
      mEarlySwingTimer(0, 1.0f),
      unk4B4(0, 1.0f),
      mMoveSoundTimer(20, 1.0f)
{
    mEffect.mEvent = NULL;
    set(&mCollisionOffset, 0.0f, 0.5f, 0.0f);
    mColor.r = 0.4f;
    mColor.g = 0.2f;
    mColor.b = 0.8f;
    mColor.a = 1.0f;

    if ((u8)mStateMachine.mState == cState_Parent) sActorMgr->mTable.findById(mParentId);
    mShadow->setPosition(&mPosition);

    mAttackShape = createShape(0);
    mAttackShape->mFlags |= 0x70008;
    mSwordShape = createShape(0);
    mCollider = new Collider();
    mEarlySwingShape = createShape(1);
    mEarlySwingShape->mFlags |= 0x70;
    updateShapes();
    s32 ownerId = mId;
    initCollider(mCollider, mAttackShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mAttackDelegate, 0xFFFF);

    mStateMachine.initialize(this, 7);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 7;
    mStateMachine.registerState(cState_Parent, "cState_Parent", &ObjMediumGanonBall::enterParent, &ObjMediumGanonBall::executeParent, NULL);
    mStateMachine.registerState(cState_MoveToPlayer, "cState_MoveToPlayer", &ObjMediumGanonBall::enterMoveToPlayer, &ObjMediumGanonBall::executeMoveToPlayer, NULL);
    mStateMachine.registerState(cState_MoveToGanon, "cState_MoveToGanon", &ObjMediumGanonBall::enterMoveToGanon, &ObjMediumGanonBall::executeMoveToGanon, NULL);
    mStateMachine.registerState(cState_ReflectFail, "cState_ReflectFail", &ObjMediumGanonBall::enterReflectFail, &ObjMediumGanonBall::executeReflectFail, NULL);
    mStateMachine.registerState(cState_Idle, "cState_Idle", &ObjMediumGanonBall::enterIdle, &ObjMediumGanonBall::executeIdle, &ObjMediumGanonBall::exitIdle);
    mStateMachine.registerState(cState_HitGanon, "cState_HitGanon", &ObjMediumGanonBall::enterHitGanon, &ObjMediumGanonBall::executeHitGanon, &ObjMediumGanonBall::exitHitGanon);
    mStateMachine.registerState(cState_Delete, "cState_Delete", &ObjMediumGanonBall::enterDelete, &ObjMediumGanonBall::executeDelete, &ObjMediumGanonBall::exitDelete);
    mStateMachine.change(cState_Parent);

    EnemyMediumGanon* ganon = (EnemyMediumGanon*)sActorMgr->mTable.findById(mParentId);
    if (ganon != NULL) {
        s32 index = mArgs[1];
        if (index == 0) {
            ganon->mBallIds[0] = mId;
        } else if (index == 1) {
            ganon->mBallIds[1] = mId;
        }
    }
    if ((u8)mStateMachine.mState == cState_Parent) sActorMgr->mTable.findById(mParentId);
    mShadow->setPosition(&mPosition);
    mIsConstructing = false;
}
