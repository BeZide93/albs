s32 ActorModel::isInFrustum(sead::Matrix34f* matrix, Frustum* frustum)
{
    s32 cullingIndex = mCullingIndex;
    if (cullingIndex < 0) return cullingIndex;
    sead::Vector3f center;
    nn::math::VEC3Transform(&center, matrix, &mBoundCenter);
    f32 scale = mScale.x;
    if (mScale.y < scale) {
        if (!(scale > mScale.z)) scale = mScale.z;
    } else {
        scale = mScale.y > mScale.z ? mScale.y : mScale.z;
    }
    f32 radius = mBoundRadius * scale;
    for (s32 i = 0; i < frustum->mPlaneNum; i++) {
        Plane& plane = frustum->mPlanes[i];
        if (radius < plane.mNormal.y * center.y + plane.mNormal.z * center.z + (plane.mDistance + plane.mNormal.x * center.x)) return 0;
    }
    return 1;
}
