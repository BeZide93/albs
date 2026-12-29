// What the engine's own constructor without arguments makes: a camera on the z axis that looks at the origin.
static sead::LookAtCamera makeDefaultCamera()
{
    sead::LookAtCamera camera;
    nn::math::MTX34Copy(&camera.mMatrix, &sIdentityMatrix);
    camera.mPosition.x = 0.0f;
    camera.mPosition.y = 0.0f;
    camera.mPosition.z = 10.0f;
    camera.mAt.x = 0.0f;
    camera.mAt.y = 0.0f;
    camera.mAt.z = 0.0f;
    camera.mUp.x = 0.0f;
    camera.mUp.y = 1.0f;
    camera.mUp.z = 0.0f;
    return camera;
}

static void setWhite(sead::Color4f* color)
{
    color->r = 1.0f;
    color->g = 1.0f;
    color->b = 1.0f;
    color->a = 1.0f;
}

MapSlits::MapSlits()
    : mSlitNum(0),
      mFreeSlits((MapSlit*)mSlitBuffer),
      mSlitBufferStart((MapSlit*)mSlitBuffer),
      mSlitMax(116),
      mWorldMatrixSymbol(NULL),
      mCamera(makeDefaultCamera()),
      mPhase(0.0f),
      mSmallAlpha(1.0f),
      mBufferIndex(0)
{
    mSlits.mPrev = &mSlits;
    mSlits.mNext = &mSlits;
    for (s32 i = 0; i < 115; i++) *(MapSlit**)&mSlitBufferStart[i] = &mSlitBufferStart[i + 1];
    *(MapSlit**)&mSlitBufferStart[115] = NULL;

    mColorSymbol.mSymbolType = cSymbolType_Input;
    mCombiner.mUnits[0].setModulate();
    mRenderState.mIsBlendEnabled = true;
    mRenderState.mCullingTest.mIsEnabled = false;
    mRenderState.mAlphaTest.mIsEnabled = false;
    mRenderState.mDepthTest.mIsEnabled = false;
    mRenderState.mDepthTest.mIsWriting = false;
    mRenderState.mWBuffer.mIsPolygonOffsetEnabled = false;
    mRenderState.mWBuffer.mScale = 0.0f;
    setWhite(&mColors[0]);
    setWhite(&mColors[1]);
    mPriority = 25;
    initialize();
}
