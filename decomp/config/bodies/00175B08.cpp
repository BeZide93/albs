MojSunlight::MojSunlight(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mAnimator(NULL),
      mShape(createShape(0)),
      mContactFilter(this, &MojSunlight::filterContact)
{

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "Sunlight", mProfile->mModelResources[0]);
    mAnimator->bind(0, mModel);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);

    // The light lies in front of where it comes in.
    sead::Vector3f center;
    makeVector(&center, mAngle, getShapeHalfSize(0, 2));
    center.y = 0.0f;
    center.setAdd(center, mPosition);
    mShape->mPosition = center;
    mShape->update();
    s32 ownerId = mId;
    initCollider(&mCollider, mShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mContactFilter, 0xFFFF);

    mStateMachine.initialize(this, 4);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 4;
    mStateMachine.registerState(cState_Hide, "cState_Hide", &MojSunlight::enterHide, &MojSunlight::executeHide, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSunlight::enterWait, &MojSunlight::executeWait, NULL);
    mStateMachine.registerState(cState_Long, "cState_Long", &MojSunlight::enterLong, &MojSunlight::executeLong, NULL);
    mStateMachine.registerState(cState_ToLong, "cState_ToLong", &MojSunlight::enterToLong, &MojSunlight::executeToLong, NULL);
    if (mArgs[0] == 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Hide);
    } else if (!isFlagOn(1)) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Long);
    }

    mModel->mFlags |= 0x40000000;
    makeRotation(&mModel->mMatrix, 0, mAngle, 0);
    mModel->mFlags |= 0x40000000;
    mModel->mMatrix.m[0][3] = mPosition.x;
    mModel->mMatrix.m[1][3] = mPosition.y;
    mModel->mMatrix.m[2][3] = mPosition.z;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}
