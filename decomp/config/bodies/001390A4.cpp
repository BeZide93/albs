MojIceCube::MojIceCube(ActorParam* param)
    : Actor(param)
{
    mModel = createModel(1, 0, 0, true, 0, 1);
    mCollisionBody = new CollisionBody();
    mHitShape = createShape(0);
    mHit = new HitInfo();
    mScale = param->mScale;
    mHitShape->mAttribute = 0x123;
    mHitDelegate = MojIceCubeDelegate(this, &MojIceCube::onHit);

    mModel->mFlags |= 0x40000000;
    makeMatrixY(&mModel->mMatrix, mAngle, &mPosition);
    mModel->setPriority(0x24);

    if (mCollisionBody != NULL) {
        mCollisionBody->loadModel(sead::FormatFixedSafeString<64>("Actor/BlockIce.kcl"));
        sead::Matrix33f rotation;
        makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
        mCollisionBody->mModel->setRotation(&rotation);
        mCollisionBody->mModel->setPosition(&mPosition);
        mCollisionBody->mModel->setScale(&param->mScale);
        s32 actorId = mId;
        mCollisionBody->setOwner(&actorId);
        mCollisionBody->mRoom = mRoom;
        mCollisionBody->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 2);
    }

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojIceCube::enterWait, &MojIceCube::executeWait, NULL);
    mStateMachine.registerState(cState_Melt, "cState_Melt", &MojIceCube::enterMelt, &MojIceCube::executeMelt, NULL);
    mStateMachine.registerState(cState_Erase, "cState_Erase", &MojIceCube::enterErase, &MojIceCube::executeErase, NULL);
    if (param->mFlagNums[0] != 0 && isFlagOn(0)) {
        mStateMachine.change(cState_Erase);
    } else {
        mStateMachine.change(cState_Wait);
    }

    if (mHitShape != NULL) {
        sead::Vector3f offset = {0.0f, ((CollisionShapeCylinder*)mHitShape)->mSize.y * 0.5f, 0.0f};
        sead::Vector3f position;
        position.setAdd(mPosition, offset);
        mHitShape->mPosition = position;
        mHitShape->update();
    }
    if (mCollisionBody != NULL) {
        mCollisionBody->mModel->setPosition(&mPosition);
        mCollisionBody->update();
    }
    if (mModel != NULL) {
        mModel->mFlags |= 0x40000000;
        mModel->mScale = mScale;
    }
}
