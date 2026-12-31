CameraMgr::CameraMgr()
    : mSceneParam(NULL),
      mCamera(new MainCamera(this)),
      mTrailId(0),
      mAddDistance(0.0f),
      mLastAddDistance(0.0f),
      mIsAddDistanceChanged(false),
      mAddAngleX(0),
      mLastAddAngleX(0),
      mIsAddAngleXChanged(false),
      mIgnoresFixedHeight(false),
      mLastIgnoresFixedHeight(false),
      mIsFixedHeightChanged(false),
      mIsZoomResetRequested(false),
      mHasResumeAngleY(false),
      mResumeAngleY(0),
      mIsNextFocusWaiting(false)
{
    unkE2[0] = 0;
    nn::math::MTX34Copy(&mInverseView, &sIdentityMatrix);
    nn::math::MTX34Copy((sead::Matrix34f*)unk4C, &sIdentityMatrix);
    for (s32 i = 0; i < 8; ++i) {
        mFissureIds[i] = 0;
        mOffsetAreaIds[i] = 0;
    }
}
