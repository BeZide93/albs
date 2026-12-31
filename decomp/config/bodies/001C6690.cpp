MojTrapFloat::MojTrapFloat(ActorParam* param)
    : Actor(param),
      mModel(createModel(1, 0, 0, true, 0, 0)),
      mShadow(createShadow(0)),
      mRailMover(new RailMover(param)),
      mShape(createShape(0)),
      mShakeOffset(sead::Vector3f::zero),
      mShakePhase(0),
      mShakeRate(0.0f),
      mHitCooldown(0),
      mHitDelegate(this, &MojTrapFloat::onHit)
{

    mModel->mFlags |= 0x40000000;
    makeRotationZXY(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;

    mShape->mPosition = mPosition;
    mShape->update();
    mShape->mAttribute = 0xE4;
    mShape->mFlags |= 0x2000;
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, param->mRoom, NULL, 0xFFFF);
    mShape->mFlags |= 8;
    mShape->mFlags = mShape->mFlags & ~0x1800 | 0x1000;
    mShape->mFlags |= 0x100000;

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Move, "cState_Move", &MojTrapFloat::enterMove, &MojTrapFloat::executeMove, NULL);
    mStateMachine.registerState(cState_Stop, "cState_Stop", &MojTrapFloat::enterStop, &MojTrapFloat::executeStop, NULL);
    mStateMachine.registerState(cState_Recover, "cState_Recover", &MojTrapFloat::enterRecover, &MojTrapFloat::executeRecover, &MojTrapFloat::exitRecover);
    mStateMachine.change(cState_Move);
    updatePosition();
}
