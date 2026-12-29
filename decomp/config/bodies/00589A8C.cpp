bool CollisionBody::checkLine(sead::BoundBox3f* correction, SweepQuery* query)
{
    bool isHit = false;
    if (mKclShape) {
        sead::BoundBox3f bounds;
        bounds.mMin.x = 3.40282347e38f;
        bounds.mMin.y = 3.40282347e38f;
        bounds.mMin.z = 3.40282347e38f;
        bounds.mMax.x = -3.40282347e38f;
        bounds.mMax.y = -3.40282347e38f;
        bounds.mMax.z = -3.40282347e38f;
        bounds.merge(query->mStart);
        bounds.merge(query->mEnd);
        if (!query->mUsesCachedPolygons || mKclShape->mPolygonCache[0] != 0) {
            KclShape* shape = mKclShape;
            if (shape->mMin.x <= bounds.mMax.x && shape->mMax.x >= bounds.mMin.x && shape->mMin.y <= bounds.mMax.y && shape->mMax.y >= bounds.mMin.y &&
                shape->mMin.z <= bounds.mMax.z && shape->mMax.z >= bounds.mMin.z) {
                isHit = vcall<bool>(shape, 0x18, correction, query);
            }
        }
    }
    if (mShape && (query->mCodeMask & 1 << (mShape->mAttribute & 0x1F)) != 0) {
        bool isNear = true;
        // A shape without bounds has them the wrong way around.
        if (!(mShape->mMin.x > mShape->mMax.x) && !(mShape->mMin.y > mShape->mMax.y) && !(mShape->mMin.z > mShape->mMax.z)) {
            sead::Vector3f segment[2] = { *query->mStart, *query->mEnd };
            isNear = checkSegmentBoundBox(segment, (sead::BoundBox3f*)&mShape->mMin, NULL, NULL);
        }
        if (isNear) {
            CollisionLine line;
            line.mStart = *query->mStart;
            line.mEnd = *query->mEnd;
            ContactInfo contact;
            contact.mDepth = 0.0f;
            contact.mAttribute = 0x1F;
            contact.mOtherFlags = 0;
            contact.mOtherId = 0;
            contact.mOtherUserData = 0;
            contact.mQueryAttr = NULL;
            contact.mHasCorrection = false;
            if (checkLineShape(&line, mShape, correction || query->mContactDelegate ? &contact : NULL)) {
                isHit = true;
                contact.mOtherId = mOwnerId;
                contact.mAttribute = mShape->mAttribute;
                contact.mOtherFlags = mShape->mFlags;
                contact.mOtherUserData = mUserData;
                if (query->mContactDelegate && !query->mContactDelegate->invoke(&contact)) return false;
                if (correction) {
                    sead::Vector3f offset;
                    offset.setMul(contact.mNormal, contact.mDepth);
                    correction->merge(&offset);
                }
            }
        }
    }
    if (isHit && mTouchDelegate) mTouchDelegate->invoke(&query->mOwnerId, false);
    return isHit;
}
