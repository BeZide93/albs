s32 Actor::moveAndCollide2(sead::Vector3f* position, sead::Vector3f* offset, s32 codeMask, f32 radius)
{
    ContactQuery contactQuery;
    SphereSweepQuery query(&contactQuery);
    sead::Vector3f start = mPrevPosition;
    query.mCorrection = position;
    query.mContactDelegate = mContactDelegate;
    query.mEnd = &mPosition;
    query.mStart = &start;
    query.mRadius = radius;
    query.mOrigin = *offset;
    query.mCodeMask = codeMask;
    query.mOwnerId = mId;
    query.mRoom = mRoom;
    query.mHitAttr = mHitAttr;
    clearContacts();
    s32 isHit = sCollisionMgr->checkSphereInSteps(&query, mCollisionMask, 2.0f, 4.0f);

    if ((mContactOptions & 1) != 0 && (mTouchedCodes & 0x80) != 0) {
        if (mTouchesWater) {
            playWaterFall();
        } else if (mTouchesLava) {
            playLavaFall();
        }
        mContactOptions &= ~1;
    }
    if ((mContactOptions & 2) == 0) mEventPlayer.setMaterial((mContactOptions & 4) != 0 ? mWallMaterial : mGroundMaterial);
    if (mProfile && mProfile->mShapeTable.mGroundMaterialMode == 0) {
        ActorModel* model = mEventPlayer.mModel;
        if (model) {
            model->setGroundMaterial(mGroundMaterial);
            model->setGroundKind(mGroundKind);
        }
    }
    return isHit;
}
