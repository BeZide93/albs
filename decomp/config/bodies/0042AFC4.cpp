bool checkLineShape(CollisionLine* line, CollisionShape* shape, ContactInfo* contact)
{
    sead::Vector3f direction;
    switch (shape->mType) {
    case cCollisionShapeType_Capsule: {
        sead::Vector3f path;
        path.setSub(line->mEnd, line->mStart);
        sead::Vector3f vector = path;
        f32 length = calcNormalized(&direction, &vector);
        return checkRayCapsule((CollisionShapeCapsule*)shape, &line->mStart, &direction, contact, length);
    }
    case cCollisionShapeType_Box: {
        sead::Vector3f path;
        path.setSub(line->mEnd, line->mStart);
        sead::Vector3f vector = path;
        f32 length = calcNormalized(&direction, &vector);
        return checkRayBox((CollisionShapeOrientedBox*)shape, &line->mStart, &direction, contact, length, 0.0f);
    }
    case cCollisionShapeType_Plane: {
        sead::Vector3f path;
        path.setSub(line->mEnd, line->mStart);
        sead::Vector3f vector = path;
        f32 length = calcNormalized(&direction, &vector);
        return checkRayPlane((CollisionShapePlane*)shape, &line->mStart, &direction, contact, length);
    }
    case cCollisionShapeType_Sphere: {
        sead::Vector3f path;
        path.setSub(line->mEnd, line->mStart);
        sead::Vector3f vector = path;
        f32 length = calcNormalized(&direction, &vector);
        if (!checkRaySphere((CollisionShapeSphere*)shape, &line->mStart, &direction, contact, length)) return false;
        if (contact) contact->flip();
        return true;
    }
    }
    return false;
}
