void RenderCamera::updateMatrices()
{
    invertMatrix(&mInverseViewMatrix, &((s32)(mFlags & 1) != 0 ? &mDirectCamera : (sead::DirectCamera*)&mLookAtCamera)->mMatrix);
    mInverseProjectionMatrix.setInverse(((s32)(mFlags & 2) != 0 ? (sead::Projection*)&mDirectProjection : &mPerspectiveProjection)->getDeviceProjectionMatrix());
}
