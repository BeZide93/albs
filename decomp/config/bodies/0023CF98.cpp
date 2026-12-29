MiniGameRSPot::MiniGameRSPot(ActorParam* param)
    : CarryObject(param, true),
      mPotModel(NULL),
      mMaterialAnimator(NULL),
      mState(0),
      mShape(sead::DynamicCast<CollisionShapeCylinder>(createShape(0))),
      mShapeOffsetY(0.5f - getShapeHalfSize(0, 1)),
      unk508(0),
      unk50C(0xFFFF),
      unk510(1.0f / 0xFFFF),
      mBaseScale(param->mScale),
      mWasBroken(false),
      mIsTwinkling(false),
      mIsBroken(false)
{
    mScaleSpring.reset(1.0f);

    mPotModel = createModel(1, 0, 0, true, 0, 0);
    mModel = mPotModel;
    mMaterialAnimator = new Animator(2, sEmptyString, 1);
    for (s32 i = 0; i < 2; i++) {
        mMaterialAnimator->loadResource(i, sMiniGameRSPotMaterialAnimNames[i], mProfile->mModelResources[0]);
    }
    mMaterialAnimator->createBuffers(-1, -1, NULL);
    AnimRequest request(0, 10, false);
    mMaterialAnimator->play(&request);
    AnimTrack* track = mMaterialAnimator->mTracks;
    if (track->mFrame != 0.0f) {
        track->mFrame = 0.0f;
        track->mIsFrameSet = true;
    }
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    updateModel();
    if (mMaterialAnimator != NULL) {
        mMaterialAnimator->update();
        mMaterialAnimator->apply(mPotModel, 0);
    }

    mHitDelegate = MiniGameRSPotDelegate(this, &MiniGameRSPot::onHit);
}
