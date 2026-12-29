bool checkCapsuleBox(CollisionShapeCapsule* capsule, CollisionShapeOrientedBox* box, ContactInfo* contact)
{
    sead::Vector3f halfSize;
    halfSize.setMul(box->mSize, 0.5f); // (nothing uses it)
    if (!checkBoxPoint(box, &capsule->mStart, contact, capsule->mRadius) || !checkBoxPoint(box, &capsule->mEnd, contact, capsule->mRadius)) {
        // At most one end is in the box: along the capsule from its start, then from its end.
        sead::Vector3f axis;
        axis.setSub(capsule->mEnd, capsule->mStart);
        f32 length = __builtin_sqrtf(axis.x * axis.x + axis.y * axis.y + axis.z * axis.z);
        axis.normalize();
        if (checkRayBox(box, &capsule->mStart, &axis, contact, length, capsule->mRadius)) {
            if (contact) {
                sead::Vector3f fromEnd;
                fromEnd.setSub(contact->mPosition, capsule->mEnd);
                contact->mDepth = fromEnd.x * contact->mNormal.x + fromEnd.y * contact->mNormal.y + fromEnd.z * contact->mNormal.z;
            }
            return true;
        }
        sead::Vector3f reverse;
        reverse.x = -axis.x;
        reverse.y = -axis.y;
        reverse.z = -axis.z;
        if (!checkRayBox(box, &capsule->mEnd, &reverse, contact, length, capsule->mRadius)) return false;
        if (contact) {
            sead::Vector3f fromStart;
            fromStart.setSub(contact->mPosition, capsule->mStart);
            contact->mDepth = fromStart.x * contact->mNormal.x + fromStart.y * contact->mNormal.y + fromStart.z * contact->mNormal.z;
        }
        return true;
    }

    // Both ends are in the box: the way that the capsule has come tells from which side.
    sead::Vector3f boxMove;
    boxMove.setSub(box->mPosition, box->mPrevPosition);
    sead::Vector3f prevPosition = capsule->mPrevPosition;
    prevPosition.setAdd(prevPosition, boxMove);
    sead::Vector3f path;
    path.setSub(capsule->mPosition, prevPosition);
    f32 pathLength = __builtin_sqrtf(path.x * path.x + path.y * path.y + path.z * path.z);
    if (pathLength >= 1.1920929e-7f) {
        sead::Vector3f direction;
        direction.x = path.x / pathLength;
        direction.y = path.y / pathLength;
        direction.z = path.z / pathLength;
        if (checkRayBox(box, &prevPosition, &direction, contact, pathLength, capsule->mRadius) && contact) {
            sead::Vector3f fromMiddle;
            fromMiddle.setSub(contact->mPosition, capsule->mPosition);
            contact->mDepth = fromMiddle.x * contact->mNormal.x + fromMiddle.y * contact->mNormal.y + fromMiddle.z * contact->mNormal.z;
        }
    } else if (checkBoxPoint(box, &capsule->mPosition, contact, 0.0f) && contact) {
        contact->flip();
        Plane surface;
        surface.mNormal = contact->mNormal;
        surface.mNormal.normalize();
        surface.mDistance = surface.mNormal.x * contact->mPosition.x + surface.mNormal.y * contact->mPosition.y + surface.mNormal.z * contact->mPosition.z;
        CollisionShapePlane plane(&surface);
        checkCapsulePlane(capsule, &plane, contact);
    }
    return true;
}
