ActorModel::ActorModel()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      unk18(this),
      unk1C(NULL),
      mMaterialStates(NULL),
      mSkeletonState(NULL),
      mNodeVisibility(NULL),
      mIsVisible(true),
      unk44(this),
      unk48(NULL),
      mVisibleModel(NULL),
      mModelData(NULL),
      unk58(NULL),
      mTiltBackRate(0.0f),
      mTiltFrontRate(0.5f),
      mCullingIndex(-1),
      mBoundCenter(sead::Vector3f::zero),
      mBoundRadius(0.0f)
{
    (s32&)unk2C = 0;
    mBlendWeights.mWeights = NULL;
    mBlendWeights.mValueNum = 0;
    mDrawables.mPtrNum = 0;
    mDrawables.mPtrNumMax = 0;
    mDrawables.mPtrs = NULL;
    mExtraDrawables.mPtrNum = 0;
    mExtraDrawables.mPtrNumMax = 0;
    mExtraDrawables.mPtrs = NULL;
    mScale = sead::Vector3f::ones;
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix);
    nn::math::MTX34Copy((sead::Matrix34f*)unkB0, &sIdentityMatrix);
    (sead::Matrix33f&)unkB0[0x30] = sIdentityMatrix33;
    nn::math::MTX34Copy(&mViewMatrix, &sIdentityMatrix);

    mGroundColors = new ModelGroundColors();
    mDrawAlpha = 1.0f;
    mAlpha = 1.0f;
    mLightSetIndex = -1;
    unk160 = 0;
    mFlags = 0x4000003F;
    mVisibleFlags = 0xFF;
    mLastVisibleFlags = 0xFF;
    mPriority = 0xC4;
    mUsesBoneMatrix = false;
    mJointCallback = NULL;
    unk170 = 0;
    unk174 = 0;
}
