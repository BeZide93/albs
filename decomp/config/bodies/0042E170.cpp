// The first box counts as the sphere around it, whose contact point must then lie in the box.
bool checkBoxes(CollisionShapeOrientedBox* box, CollisionShapeOrientedBox* other, ContactInfo* contact)
{
    CollisionShapeSphere sphere;
    sphere.mPosition = box->mPosition;
    f32 sizeX = box->mSize.x;
    f32 sizeY = box->mSize.y;
    f32 sizeZ = box->mSize.z;
    sphere.mRadius = __builtin_sqrtf(sizeX * sizeX + sizeY * sizeY + sizeZ * sizeZ) * 0.5f;

    ContactInfo sphereContact;
    if (!checkSphereBox(&sphere, other, &sphereContact)) return false;

    sead::Vector3f normal = sphereContact.mNormal;
    sead::Vector3f toSurface;
    toSurface.setMul(sphereContact.mNormal, sphere.mRadius - sphereContact.mDepth);
    sead::Vector3f surfacePoint;
    surfacePoint.setSub(sphere.mPosition, toSurface);
    if (!checkBoxPoint(box, &surfacePoint, contact, 0.0f)) return false;
    if (contact) contact->mNormal = normal;
    return true;
}
