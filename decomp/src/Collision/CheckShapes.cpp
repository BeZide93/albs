#include "Collision/CheckShapes.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CheckCylinderBox.hpp"
#include "Collision/CheckSphereBox.hpp"
#include "Collision/CheckSphereCylinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

f32 calcSqDistanceToLine(sead::Vector3f* point, sead::Vector3f* start, sead::Vector3f* direction, f32* outDistance)
{
    s32 work[9];
    f32 x;
    ((sead::Vector3f*)((s32)work + 0x18))->setSub(*point, *start);
    f32 offsetX = field<f32>(work, 0x18);
    f32 offsetY = field<f32>(work, 0x1C);
    f32 offsetZ = field<f32>(work, 0x20);
    field<f32>(work, 0x0) = offsetX;
    field<f32>(work, 0x4) = offsetY;
    field<f32>(work, 0x8) = offsetZ;
    f32 distance = direction->x * offsetX + direction->y * offsetY + direction->z * offsetZ;
    *outDistance = distance;
    ((sead::Vector3f*)((s32)work + 0x18))->setMul(*direction, distance);
    copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x18));
    ((sead::Vector3f*)((s32)work + 0x18))->setAdd(*start, *(sead::Vector3f*)((s32)work + 0xC));
    copy<3>(work, (void*)((s32)work + 0x18));
    ((sead::Vector3f*)((s32)work + 0x18))->setSub(*point, *(sead::Vector3f*)work);
    f32 fromLineX = field<f32>(work, 0x18);
    f32 fromLineY = field<f32>(work, 0x1C);
    f32 fromLineZ = field<f32>(work, 0x20);
    return fromLineX * fromLineX + fromLineY * fromLineY + fromLineZ * fromLineZ;
}

bool checkSpherePoint(CollisionShapeSphere* sphere, sead::Vector3f* point, ContactInfo* contact)
{
    s32 work[11];
    f32 x;
    s32 isHit;
    ((sead::Vector3f*)work)->setSub(sphere->mPosition, *point);
    f32 offsetX = field<f32>(work, 0x0);
    f32 offsetY = field<f32>(work, 0x4);
    f32 offsetZ = field<f32>(work, 0x8);
    field<f32>(work, 0x14) = offsetX;
    field<f32>(work, 0x18) = offsetY;
    field<f32>(work, 0x1C) = offsetZ;
    f32 radius = sphere->mRadius;
    f32 distanceSq = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    if (radius * radius <= distanceSq) {
        isHit = 0;
    } else {
        if (contact) {
            contact->mDepth = radius - __builtin_sqrtf(distanceSq);
            if (!(__builtin_sqrtf(distanceSq) > 0.0f)) {
                contact->mNormal.x = sead::Vector3f::ey.x;
                contact->mNormal.y = flt((s32)data_007A9240);
                contact->mNormal.z = flt((s32)data_007A9244);
            } else {
                ((sead::Vector3f*)((s32)work + 32))->setMul(*(sead::Vector3f*)((s32)work + 0x14), 1.0f / __builtin_sqrtf(distanceSq));
                copy<3>(&contact->mNormal, (void*)((s32)work + 32));
            }
            ((sead::Vector3f*)((s32)work + 32))->setMul(contact->mNormal, sphere->mRadius);
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 32));
            ((sead::Vector3f*)((s32)work + 32))->setSub(sphere->mPosition, *(sead::Vector3f*)((s32)work + 4));
            copy<3>(&contact->mPosition, (void*)((s32)work + 32));
        }
        isHit = 1;
    }
    return isHit;
}

bool checkCylinderPoint(CollisionShapeCylinder* cylinder, sead::Vector3f* point, ContactInfo* contact)
{
    sead::Vector3f surface;
    sead::Vector3f offset;
    f32 x;
    f32 capDepth;
    f32 contactZ;
    offset.setSub(*point, cylinder->mPosition);
    f32 offsetX = offset.x;
    f32 offsetZ = offset.z;
    f32 radius = cylinder->mRadius;
    f32 axisDistance = __builtin_sqrtf(offsetX * offsetX + offsetZ * offsetZ);
    if (!(radius < axisDistance)) {
        if (axisDistance <= 1.1920929e-7f) {
            surface.x = 0.0f;
        } else {
            f32 surfaceX = offsetX / axisDistance * radius;
            radius = offsetZ / axisDistance * radius;
            surface.x = surfaceX;
        }
        surface.z = radius;
        f32 offsetY = offset.y;
        f32 sideDepth = axisDistance - cylinder->mRadius;
        if (!(offsetY >= 0.0f)) {
            surface.y = -cylinder->mHalfHeight;
            capDepth = -offsetY - cylinder->mHalfHeight;
        } else {
            surface.y = cylinder->mHalfHeight;
            capDepth = offsetY - cylinder->mHalfHeight;
        }
        if (!(capDepth >= 0.0f)) {
            if (contact) {
                if (!(sideDepth <= capDepth)) {
                    surface.y = 0.0f;
                    contact->mDepth = -sideDepth;
                    contact->mPosition.x = surface.x;
                    contact->mPosition.y = offset.y;
                    contactZ = surface.z;
                } else {
                    surface.z = 0.0f;
                    surface.x = 0.0f;
                    contact->mDepth = -capDepth;
                    contact->mPosition.x = offsetX;
                    contact->mPosition.y = surface.y;
                    contactZ = offset.z;
                }
                contact->mPosition.z = contactZ;
                surface.normalize();
                f32 inwardY = -surface.y;
                f32 inwardZ = -surface.z;
                contact->mNormal.x = -surface.x;
                contact->mNormal.y = inwardY;
                contact->mNormal.z = inwardZ;
                contact->mPosition.setAdd(contact->mPosition, cylinder->mPosition);
            }
            return true;
        }
    }
    return false;
}

// outRate is how far along the segment the nearest point lies, from 0 to 1.
f32 calcSqDistanceToSegment(sead::Vector3f* point, sead::Vector3f* start, sead::Vector3f* end, f32* outRate, sead::Vector3f* outDirection)
{
    s32 work[13];
    f32 x;
    ((sead::Vector3f*)((s32)work + 0xC))->setSub(*end, *start);
    copy<3>(work, (void*)((s32)work + 0xC));
    f32 length = ((sead::Vector3f*)work)->normalize();
    ((sead::Vector3f*)((s32)work + 0x24))->setSub(*point, *start);
    f32 offsetX = field<f32>(work, 0x24);
    f32 offsetY = field<f32>(work, 0x28);
    f32 offsetZ = field<f32>(work, 0x2C);
    field<f32>(work, 0xC) = offsetX;
    field<f32>(work, 0x10) = offsetY;
    field<f32>(work, 0x14) = offsetZ;
    f32 distance = field<f32>(work, 0x0) * offsetX + field<f32>(work, 0x4) * offsetY + field<f32>(work, 0x8) * offsetZ;
    ((sead::Vector3f*)((s32)work + 0x24))->setMul(*(sead::Vector3f*)work, distance);
    copy<3>((void*)((s32)work + 0x18), (void*)((s32)work + 0x24));
    ((sead::Vector3f*)((s32)work + 0x24))->setAdd(*start, *(sead::Vector3f*)((s32)work + 0x18));
    copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x24));
    ((sead::Vector3f*)((s32)work + 0x24))->setSub(*point, *(sead::Vector3f*)((s32)work + 0xC));
    f32 fromLineX = field<f32>(work, 0x24);
    f32 fromLineY = field<f32>(work, 0x28);
    f32 fromLineZ = field<f32>(work, 0x2C);
    f32 distanceSq = fromLineX * fromLineX + fromLineY * fromLineY + fromLineZ * fromLineZ;
    if (!(distance < 0.0f)) {
        if (!(distance > length)) {
            if (outRate) *outRate = distance / length;
        } else {
            if (outRate) *outRate = 1.0f;
            ((sead::Vector3f*)((s32)work + 0xC))->setSub(*point, *end);
            f32 fromEndX = field<f32>(work, 0xC);
            f32 fromEndY = field<f32>(work, 0x10);
            f32 fromEndZ = field<f32>(work, 0x14);
            distanceSq = fromEndX * fromEndX + fromEndY * fromEndY + fromEndZ * fromEndZ;
        }
    } else {
        if (outRate) *outRate = 0.0f;
        ((sead::Vector3f*)((s32)work + 0xC))->setSub(*point, *start);
        f32 fromStartX = field<f32>(work, 0xC);
        f32 fromStartY = field<f32>(work, 0x10);
        f32 fromStartZ = field<f32>(work, 0x14);
        distanceSq = fromStartX * fromStartX + fromStartY * fromStartY + fromStartZ * fromStartZ;
    }
    if (outDirection) {
        outDirection->x = field<f32>(work, 0x0);
        outDirection->y = field<f32>(work, 0x4);
        outDirection->z = field<f32>(work, 0x8);
    }
    return distanceSq;
}

// The rates are how far along each segment its nearest point lies, from 0 to 1.
f32 calcSqDistanceOfSegments(sead::Vector3f* startA, sead::Vector3f* endA, sead::Vector3f* startB, sead::Vector3f* endB, f32* outRateA, f32* outRateB)
{
    s32 work[32];
    f32 rateA;
    f32 rateB;
    ((sead::Vector3f*)work)->setSub(*endA, *startA);
    copy<3>((void*)((s32)work + 0x70), work);
    ((sead::Vector3f*)work)->setSub(*endB, *startB);
    copy<3>((void*)((s32)work + 0x2C), work);
    ((sead::Vector3f*)work)->setSub(*startA, *startB);
    f32 offsetX = field<f32>(work, 0x0);
    f32 offsetY = field<f32>(work, 0x4);
    f32 offsetZ = field<f32>(work, 0x8);
    field<f32>(work, 0x38) = offsetX;
    field<f32>(work, 0x3C) = offsetY;
    field<f32>(work, 0x40) = offsetZ;
    f32 lineAX = field<f32>(work, 0x70);
    f32 lineBX = field<f32>(work, 0x2C);
    f32 lineAY = field<f32>(work, 0x74);
    f32 lineBY = field<f32>(work, 0x30);
    f32 lineBZ = field<f32>(work, 0x34);
    f32 lineAZ = field<f32>(work, 0x78);
    f32 lengthSqA = lineAX * lineAX + lineAY * lineAY + lineAZ * lineAZ;
    f32 lengthSqB = lineBX * lineBX + lineBY * lineBY + lineBZ * lineBZ;
    f32 lineDot = lineAX * lineBX + lineAY * lineBY + lineAZ * lineBZ;
    f32 offsetDotA = lineAX * offsetX + lineAY * offsetY + lineAZ * offsetZ;
    f32 offsetDotB = lineBX * offsetX + lineBY * offsetY + lineBZ * offsetZ;
    f32 divisorA = lengthSqA * lengthSqB - lineDot * lineDot;
    f32 divisorB = divisorA;
    if (divisorA >= 1.1920929e-7f) {
        rateA = lineDot * offsetDotB - lengthSqB * offsetDotA;
        rateB = lengthSqA * offsetDotB - lineDot * offsetDotA;
        if (!(rateA < 0.0f)) {
            if (rateA > divisorA) {
                rateB = offsetDotB + lineDot;
                rateA = divisorA;
                divisorB = lengthSqB;
            }
        } else {
            rateB = offsetDotB;
            divisorB = lengthSqB;
            rateA = 0.0f;
        }
    } else {
        rateB = offsetDotB;
        divisorB = lengthSqB;
        rateA = 0.0f;
        divisorA = 1.0f;
    }
    if (!(rateB < 0.0f)) {
        if (!(rateB > divisorB)) goto L6D;
        rateA = lineDot - offsetDotA;
        rateB = divisorB;
        if (!(rateA < 0.0f)) {
            if (!(rateA > lengthSqA)) goto L6C;
            goto L6A;
        }
    } else {
        rateA = -offsetDotA;
        rateB = 0.0f;
        if (!(rateA < rateB)) {
            if (rateA > lengthSqA) goto L6A;
            goto L6C;
        }
    }
    rateA = 0.0f;
    goto L6D;
L6A:;
    rateA = divisorA;
    goto L6D;
L6C:;
    divisorA = lengthSqA;
L6D:;
    f32 absRateA = rateA;
    if (!(rateA > 0.0f)) absRateA = -absRateA;
    f32 finalRateA = absRateA < 1.1920929e-7f ? 0.0f : rateA / divisorA;
    f32 absRateB = rateB;
    if (!(rateB > 0.0f)) absRateB = -absRateB;
    f32 finalRateB = absRateB < 1.1920929e-7f ? 0.0f : rateB / divisorB;
    if (outRateA) *outRateA = finalRateA;
    if (outRateB) *outRateB = finalRateB;
    ((sead::Vector3f*)((s32)work + 8))->setMul(*(sead::Vector3f*)((s32)work + 0x70), finalRateA);
    copy<3>((void*)((s32)work + 0x64), (void*)((s32)work + 8));
    ((sead::Vector3f*)((s32)work + 8))->setAdd(*(sead::Vector3f*)((s32)work + 0x38), *(sead::Vector3f*)((s32)work + 0x64));
    copy<3>((void*)((s32)work + 0x50), (void*)((s32)work + 8));
    ((sead::Vector3f*)work)->setMul(*(sead::Vector3f*)((s32)work + 0x2C), finalRateB);
    copy<3>((void*)((s32)work + 0x44), work);
    ((sead::Vector3f*)work)->setSub(*(sead::Vector3f*)((s32)work + 0x50), *(sead::Vector3f*)((s32)work + 0x44));
    f32 betweenX = field<f32>(work, 0x0);
    f32 betweenY = field<f32>(work, 0x4);
    f32 betweenZ = field<f32>(work, 0x8);
    return betweenX * betweenX + betweenY * betweenY + betweenZ * betweenZ;
}

// Dispatches on the kinds of the two shapes; the normal points from the second to the first one.
bool checkShapes(CollisionShape* shape, CollisionShape* other, ContactInfo* contact)
{
    bool isHit;
    bool isCapsuleBoxHit;
    s32 v24;
    bool isCylinderHit;
    s32 v22;
    bool areCapsulesHit;
    s32 v26;
    CollisionShapeType otherType;
    bool isCapsuleHit;
    s32 v8;
    bool isBoxHit;
    s32 v18;
    bool isPlaneHit;
    s32 v16;
    bool isPointHit;
    s32 v14;
    s64 q1;
    s64 q2;
    s64 q3;
    s64 q4;
    s64 q5;
    s64 q6;
    s64 q7;
    s64 q8;
    s64 q9;
    s64 q10;
    s64 q11;
    s64 q12;
    CollisionShape* type = (CollisionShape*)shape->mType;
    switch ((s32)type) {
    case 1:
        type = (CollisionShape*)other->mType;
        if ((u32)(s32)type == (u32)6) {
            isHit = checkSpherePoint((CollisionShapeSphere*)other, &shape->mPosition, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
        } else if ((u32)(s32)type == (u32)7) {
            isHit = checkCylinderPoint((CollisionShapeCylinder*)other, &shape->mPosition, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
        } else {
            if ((u32)(s32)type != (u32)8) goto LF1;
            q1 = ((s64 (*)(void*, s32, void*, f32))&checkBoxPoint)(other, (s32)&shape->mPosition, contact, 0.0f);
            isHit = (s32)q1;
            type = (CollisionShape*)(s32)(q1 >> 32);
            if (!isHit) return isHit;
            if (!contact) return true;
        }
        break;
    case 5:
        otherType = other->mType;
        type = shape;
        if (otherType == cCollisionShapeType_Sphere) {
            isHit = checkSpherePlane((CollisionShapeSphere*)other, (CollisionShapePlane*)type, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
        } else if (otherType == cCollisionShapeType_Cylinder) {
            isHit = checkCylinderPlane((CollisionShapeCylinder*)other, (CollisionShapePlane*)type, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
        } else if (otherType == cCollisionShapeType_Box) {
            q2 = ((s64 (*)(void*, void*, void*))&checkBoxPlane)(other, type, contact);
            isHit = (s32)q2;
            type = (CollisionShape*)(s32)(q2 >> 32);
            if (!isHit) return isHit;
            if (!contact) return true;
        } else {
            if (otherType != cCollisionShapeType_Capsule) goto LF1;
            isHit = checkCapsulePlane((CollisionShapeCapsule*)other, (CollisionShapePlane*)type, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
        }
        break;
    case 6:
        type = (CollisionShape*)other->mType;
        switch ((s32)type) {
        case 1:
            return checkSpherePoint((CollisionShapeSphere*)shape, &other->mPosition, contact);
        case 5:
            return checkSpherePlane((CollisionShapeSphere*)shape, (CollisionShapePlane*)other, contact);
        case 6:
            return checkSpheres((CollisionShapeSphere*)shape, (CollisionShapeSphere*)other, contact);
        case 7:
            return checkSphereCylinder((CollisionShapeSphere*)shape, (CollisionShapeCylinder*)other, contact);
        case 8:
            return checkSphereBox((CollisionShapeSphere*)shape, (CollisionShapeOrientedBox*)other, contact);
        case 9:
            q3 = ((s64 (*)(void*, void*, void*))&checkSphereCapsule)(shape, other, contact);
            isCapsuleHit = (s32)q3;
            v8 = (s32)(q3 >> 32);
            return isCapsuleHit;
        case 0: case 2: case 3: case 4: default:
            goto LF1;
        }
        break;
    case 7:
        type = (CollisionShape*)other->mType;
        switch ((s32)type) {
        case 1:
            return checkCylinderPoint((CollisionShapeCylinder*)shape, &other->mPosition, contact);
        case 5:
            return checkCylinderPlane((CollisionShapeCylinder*)shape, (CollisionShapePlane*)other, contact);
        case 6:
            isHit = checkSphereCylinder((CollisionShapeSphere*)other, (CollisionShapeCylinder*)shape, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
            break;
        case 7:
            return checkCylinders((CollisionShapeCylinder*)shape, (CollisionShapeCylinder*)other, contact);
        case 8:
            return checkCylinderBox((CollisionShapeCylinder*)shape, (CollisionShapeOrientedBox*)other, contact);
        case 9:
            q4 = ((s64 (*)(void*, void*, void*))&checkCapsuleCylinder)(other, shape, contact);
            isHit = (s32)q4;
            type = (CollisionShape*)(s32)(q4 >> 32);
            if (!isHit) return isHit;
            if (!contact) return true;
            break;
        case 0: case 2: case 3: case 4: default:
            goto LF1;
        }
        break;
    case 8:
        type = (CollisionShape*)other->mType;
        switch ((s32)type) {
        case 1:
            q5 = ((s64 (*)(void*, s32, void*, f32))&checkBoxPoint)(shape, (s32)&other->mPosition, contact, 0.0f);
            isPointHit = (s32)q5;
            v14 = (s32)(q5 >> 32);
            return isPointHit;
        case 5:
            q6 = ((s64 (*)(void*, void*, void*))&checkBoxPlane)(shape, other, contact);
            isPlaneHit = (s32)q6;
            v16 = (s32)(q6 >> 32);
            return isPlaneHit;
        case 6:
            isHit = checkSphereBox((CollisionShapeSphere*)other, (CollisionShapeOrientedBox*)shape, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
            break;
        case 7:
            isHit = checkCylinderBox((CollisionShapeCylinder*)other, (CollisionShapeOrientedBox*)shape, contact);
            if (!isHit) return isHit;
            if (!contact) return true;
            break;
        case 8:
            q7 = ((s64 (*)(void*, void*, void*))&checkBoxes)(shape, other, contact);
            isBoxHit = (s32)q7;
            v18 = (s32)(q7 >> 32);
            return isBoxHit;
        case 9:
            q8 = ((s64 (*)(void*, void*, void*))&checkCapsuleBox)(other, shape, contact);
            isHit = (s32)q8;
            type = (CollisionShape*)(s32)(q8 >> 32);
            if (!isHit) return isHit;
            if (!contact) return true;
            break;
        case 0: case 2: case 3: case 4: default:
            goto LF1;
        }
        break;
    case 9:
        type = (CollisionShape*)(other->mType - 5);
        switch ((s32)type) {
        case 0:
            return checkCapsulePlane((CollisionShapeCapsule*)shape, (CollisionShapePlane*)other, contact);
        case 1:
            q9 = ((s64 (*)(void*, void*, void*))&checkSphereCapsule)(other, shape, contact);
            isHit = (s32)q9;
            type = (CollisionShape*)(s32)(q9 >> 32);
            if (!isHit) return isHit;
            if (!contact) return true;
            break;
        case 2:
            q10 = ((s64 (*)(void*, void*, void*))&checkCapsuleCylinder)(shape, other, contact);
            isCylinderHit = (s32)q10;
            v22 = (s32)(q10 >> 32);
            return isCylinderHit;
        case 3:
            q11 = ((s64 (*)(void*, void*, void*))&checkCapsuleBox)(shape, other, contact);
            isCapsuleBoxHit = (s32)q11;
            v24 = (s32)(q11 >> 32);
            return isCapsuleBoxHit;
        case 4:
            q12 = ((s64 (*)(void*, void*, void*))&checkCapsules)(shape, other, contact);
            areCapsulesHit = (s32)q12;
            v26 = (s32)(q12 >> 32);
            return areCapsulesHit;
        default:
            goto LF1;
        }
        break;
    case 0: case 2: case 3: case 4: default:
        goto LF1;
    }
    contact->flip();
    return true;
LF1:;
    isHit = false;
    return isHit;
}

// The first box counts as the sphere around it, whose contact point must then lie in the box.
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

bool checkBoxPlane(CollisionShapeOrientedBox* box, CollisionShapePlane* plane, ContactInfo* contact)
{
    sead::Vector3f offset;
    sead::Vector3f halfSize;
    sead::Vector3f planePoint;
    sead::Vector3f corner;
    sead::Vector3f scaledNormal;
    f32 x;
    s32 isHit;
    halfSize.setMul(box->mSize, 0.5f);
    f32 normalX = plane->mNormal.x;
    f32 normalY = plane->mNormal.y;
    f32 normalZ = plane->mNormal.z;
    f32 localNormalX = box->mRotation.m[0][0] * normalX + box->mRotation.m[1][0] * normalY + box->mRotation.m[2][0] * normalZ;
    f32 localNormalY = box->mRotation.m[0][1] * normalX + box->mRotation.m[1][1] * normalY + box->mRotation.m[2][1] * normalZ;
    f32 localNormalZ = box->mRotation.m[0][2] * normalX + box->mRotation.m[1][2] * normalY + box->mRotation.m[2][2] * normalZ;
    f32 cornerX = localNormalX > 1.1920929e-7f ? -halfSize.x : (!(localNormalX < -1.1920929e-7f) ? 0.0f : halfSize.x);
    f32 cornerY = localNormalY > 1.1920929e-7f ? -halfSize.y : (!(localNormalY < -1.1920929e-7f) ? 0.0f : halfSize.y);
    f32 cornerZ = localNormalZ > 1.1920929e-7f ? -halfSize.z : (!(localNormalZ < -1.1920929e-7f) ? 0.0f : halfSize.z);
    corner.z = cornerZ;
    corner.x = cornerX;
    corner.y = cornerY;
    scaledNormal.setMul(plane->mNormal, plane->mDistance);
    planePoint = scaledNormal;
    sead::Vector3f* boxPosition = &box->mPosition;
    offset.setSub(*boxPosition, planePoint);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    f32 depth = -(localNormalX * cornerX + localNormalY * cornerY + localNormalZ * cornerZ) - (localNormalX * (box->mRotation.m[0][0] * offsetX + box->mRotation.m[1][0] * offsetY + box->mRotation.m[2][0] * offsetZ) + localNormalY * (box->mRotation.m[0][1] * offsetX + box->mRotation.m[1][1] * offsetY + box->mRotation.m[2][1] * offsetZ) + localNormalZ * (box->mRotation.m[0][2] * offsetX + box->mRotation.m[1][2] * offsetY + box->mRotation.m[2][2] * offsetZ));
    if (depth <= 0.0f) {
        isHit = 0;
    } else {
        if (contact) {
            contact->mDepth = depth;
            contact->mNormal = plane->mNormal;
            transformVector(&contact->mPosition, &box->mRotation, &corner);
            boxPosition = &contact->mPosition;
            contact->mPosition.setAdd(*boxPosition, box->mPosition);
        }
        isHit = 1;
    }
    return isHit;
}
