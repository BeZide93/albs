namespace {

void copyCamera(sead::LookAtCamera* to, sead::LookAtCamera* from)
{
    copyMatrix(&to->mMatrix, &from->mMatrix);
    to->mPosition = from->mPosition;
    to->mAt = from->mAt;
    to->mUp = from->mUp;
}

void copyProjection(sead::PerspectiveProjection* to, sead::PerspectiveProjection* from)
{
    to->mIsDirty = from->mIsDirty;
    to->mIsDeviceDirty = from->mIsDeviceDirty;
    copyMatrix(&to->mMatrix, &from->mMatrix);
    copyMatrix(&to->mDeviceMatrix, &from->mDeviceMatrix);
    to->mDevicePosture = from->mDevicePosture;
    to->mDeviceZScale = from->mDeviceZScale;
    to->mDeviceZOffset = from->mDeviceZOffset;
    to->mNear = from->mNear;
    to->mFar = from->mFar;
    to->mAngle = from->mAngle;
    to->mFovySin = from->mFovySin;
    to->mFovyCos = from->mFovyCos;
    to->mFovyTan = from->mFovyTan;
    to->mAspect = from->mAspect;
    to->mOffset = from->mOffset;
}

} // namespace

void SRCSettingBottom::setUpCamera()
{
    RenderCamera* camera = sWorldRenderer->mBottomCameras[2];

    sead::LookAtCamera view(&sSRCSettingBCameraPosition, &sSRCSettingBCameraAt, &sSRCSettingBCameraUp);
    view.doUpdateMatrix(&view.mMatrix);
    copyCamera(&camera->mLookAtCamera, &view);
    camera->mFlags &= ~1;

    if ((sSRCSettingBCameraFovyGuard & 1) == 0 && __cxa_guard_acquire(&sSRCSettingBCameraFovyGuard) != 0) {
        sSRCSettingBCameraFovy = 0.7853982f; // 45 degrees
    }
    sead::PerspectiveProjection projection(1.0f, 1000.0f, sSRCSettingBCameraFovy, 1.3333334f);
    copyProjection(&camera->mPerspectiveProjection, &projection);
    camera->mFlags &= ~2;
}
