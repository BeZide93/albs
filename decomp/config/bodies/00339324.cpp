MojWindowSunlight::MojWindowSunlight(ActorParam* param)
    : Actor(param),
      mModel(NULL),
      mAnimator(NULL),
      mWindowShape(createShape(0)),
      mLightShape(createShape(1)),
      mHitDelegate(this, &MojWindowSunlight::onHit),
      mLightDelegate(this, &MojWindowSunlight::filterLightContact),
      mLightsFloorBelow(false)
{

    mModel = createModel(1, 0, 0, true, 0, 0);
    mAnimator = new Animator(1, sEmptyString, 1);
    mAnimator->loadResource(0, "Sunlight", mProfile->mModelResources[0]);
    mAnimator->bind(0, mModel);
    mAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mAnimator->play(&request);

    sead::Vector3f center;
    makeVector(&center, mAngle, 0.0f);
    center.y = 0.0f;
    center.y += getShapeHalfSize(0, 1);
    center.setAdd(center, mPosition);
    mWindowShape->mPosition = center;
    mWindowShape->update();

    // The light lies in front of the window.
    makeVector(&center, mAngle, getShapeHalfSize(1, 2));
    center.y = 0.0f;
    center.setAdd(center, mPosition);
    mLightShape->mPosition = center;
    mLightShape->update();

    for (s32 i = 0; i < mModel->mMaterialStates->mNum; i++) {
        H3dMaterialState* state = &mModel->mMaterialStates->mStates[i];
        if (state != NULL) state->mFlags |= 0x400;
    }
    s32 ownerId = mId;
    initCollider(&mLightCollider, mLightShape, mHitAttr, &ownerId, mRoom, (ContactDelegate*)&mLightDelegate, 0xFFFF);

    mStateMachine.initialize(this, 3);
    mEventPlayer.mStateMachine = &mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojWindowSunlight::enterWait, &MojWindowSunlight::executeWait, NULL);
    mStateMachine.registerState(cState_Breaking, "cState_Breaking", &MojWindowSunlight::enterBreaking, &MojWindowSunlight::executeBreaking, NULL);
    mStateMachine.registerState(cState_Broken, "cState_Broken", &MojWindowSunlight::enterBroken, &MojWindowSunlight::executeBroken, NULL);
    if (mArgs[0] == 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Wait);
    } else {
        mStateMachine.change(cState_Broken);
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

    // The second flag may be the one that this window sets itself.
    bool isOwnFlag = mFlagNums[1] == mFlagNums[0] && mFlagKinds[1] == mFlagKinds[0];
    mLightsFloorBelow = mFlagNums[1] != 0 && (isOwnFlag || ((ActorParam*)&mParamProfile)->isFlagOn(1));
}
