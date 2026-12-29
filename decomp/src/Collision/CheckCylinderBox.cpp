#include "Collision/CheckCylinderBox.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

// The box is taken as upright.
bool checkCylinderBox(CollisionShapeCylinder* cylinder, CollisionShapeOrientedBox* box, ContactInfo* contact)
{
    sead::Vector3f surfacePoint;
    sead::Vector3f scaledNormal;
    sead::Vector3f toSurface;
    sead::Vector3f axisX;
    sead::Vector3f toContact;
    sead::Vector3f localAxis;
    sead::Vector3f rayStart;
    sead::Vector3f axisZ;
    sead::Vector3f offset;
    sead::Vector3f past;
    sead::Vector3f direction;
    sead::Vector3f halfSize;
    sead::Vector3f path;
    sead::Vector3f prevPosition;
    sead::Vector3f back;
    f32 x;
    f32 pushOut;
    f32 pastX;
    f32 pastZ;
    offset.setSub(cylinder->mPosition, box->mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    f32 halfHeight = cylinder->mHalfHeight;
    f32 radius = cylinder->mRadius;
    halfSize.setMul(box->mSize, 0.5f);
    f32 localX = box->mRotation.m[0][0] * offsetX + box->mRotation.m[1][0] * offsetY + box->mRotation.m[2][0] * offsetZ;
    f32 halfX = halfSize.x;
    if (!(localX >= halfX + radius) && !(localX <= -(halfX + radius))) {
        f32 localY = box->mRotation.m[0][1] * offsetX + box->mRotation.m[1][1] * offsetY + box->mRotation.m[2][1] * offsetZ;
        f32 reachY = halfSize.y + halfHeight;
        if (!(localY >= reachY) && !(localY <= -reachY)) {
            f32 localZ = box->mRotation.m[0][2] * offsetX + box->mRotation.m[1][2] * offsetY + box->mRotation.m[2][2] * offsetZ;
            f32 halfZ = halfSize.z;
            if (!(localZ >= halfZ + radius) && !(localZ <= -(halfZ + radius))) {
                if (localX > halfX) {
                    pastX = localX - halfX;
                } else {
                    if (!(localX < -halfX)) {
                        past.x = 0.0f;
                        goto L4E;
                    }
                    pastX = halfX + localX;
                }
                past.x = pastX;
            L4E:;
                if (halfZ < localZ) {
                    pastZ = localZ - halfZ;
                } else {
                    if (!(-halfZ > localZ)) {
                        past.z = 0.0f;
                        goto L59;
                    }
                    pastZ = halfZ + localZ;
                }
                past.z = pastZ;
            L59:;
                past.y = 0.0f;
                f32 distanceX = past.x;
                f32 distanceZ = past.z;
                f32 distanceSq = distanceX * distanceX + 0.0f * 0.0f + distanceZ * distanceZ;
                if (!(radius * radius <= distanceSq)) {
                    if (contact) {
                        if (!(distanceSq > 0.0f)) {
                            prevPosition = cylinder->mPrevPosition;
                            prevPosition.y = cylinder->mPosition.y;
                            path.setSub(cylinder->mPrevPosition, prevPosition);
                            f32 pathX = path.x;
                            f32 pathY = path.y;
                            f32 pathZ = path.z;
                            f32 pathLength = __builtin_sqrtf(pathX * pathX + pathY * pathY + pathZ * pathZ);
                            if (!(pathLength <= 0.0f)) {
                                f32 directionX = pathX / pathLength;
                                direction.x = directionX;
                                f32 directionY = pathY / pathLength;
                                direction.y = directionY;
                                f32 directionZ = pathZ / pathLength;
                                direction.z = directionZ;
                                rayStart = prevPosition;
                                back.x = directionX;
                                back.y = directionY;
                                back.z = directionZ;
                                back.setMul(back, cylinder->mRadius);
                                rayStart.setSub(rayStart, back);
                                f32 sweepRadius = cylinder->mRadius;
                                bool isHit = checkRayBox(box, &rayStart, &direction, contact, sweepRadius + pathLength, sweepRadius);
                                if (isHit) {
                                    toContact.setSub(contact->mPosition, cylinder->mPosition);
                                    contact->mDepth = toContact.x * contact->mNormal.x + toContact.y * contact->mNormal.y + toContact.z * contact->mNormal.z;
                                    return true;
                                }
                            }
                            f32 absX = localX;
                            f32 halfWidth = halfSize.x;
                            f32 depthZ = localZ;
                            if (!(localX > 0.0f)) absX = -absX;
                            f32 rateX = absX / halfWidth;
                            f32 halfDepth = halfSize.z;
                            f32 absZ = !(depthZ > 0.0f) ? -localZ : localZ;
                            f32 sign = 1.0f;
                            if (!(rateX > absZ / halfDepth)) {
                                if (!(localZ >= 0.0f)) sign = -1.0f;
                                axisZ.setMul(sead::Vector3f::ez, sign);
                                localAxis = axisZ;
                                if (!(localZ > 0.0f)) localZ = -localZ;
                                pushOut = halfSize.z - localZ;
                            } else {
                                if (!(localX >= 0.0f)) sign = -1.0f;
                                axisX.setMul(sead::Vector3f::ex, sign);
                                localAxis = axisX;
                                if (!(localX > 0.0f)) localX = -localX;
                                pushOut = halfSize.x - localX;
                            }
                            contact->mDepth = cylinder->mRadius + pushOut;
                            transformVector(&contact->mNormal, &box->mRotation, &localAxis);
                            scaledNormal.setMul(contact->mNormal, cylinder->mRadius);
                            toSurface = scaledNormal;
                            surfacePoint.setSub(cylinder->mPosition, toSurface);
                            contact->mPosition = surfacePoint;
                        } else {
                            contact->mDepth = cylinder->mRadius - __builtin_sqrtf(distanceSq);
                            past.normalize();
                            contact->mNormal = past;
                            f32 contactY = cylinder->mPosition.y;
                            f32 boxY = box->mPosition.y;
                            f32 offsetHeight = contactY - boxY;
                            f32 heightDistance = !(offsetHeight > 0.0f) ? -offsetHeight : offsetHeight;
                            f32 halfBoxHeight = halfSize.y;
                            if (!(heightDistance <= halfBoxHeight)) {
                                f32 halfCylinderHeight = cylinder->mHalfHeight;
                                contactY = !(offsetHeight > 0.0f) ? boxY - halfBoxHeight + (contactY + halfCylinderHeight - (boxY - halfBoxHeight)) * 0.5f : boxY + halfBoxHeight - (boxY + halfBoxHeight - (contactY - halfCylinderHeight)) * 0.5f;
                            }
                            contact->mPosition = cylinder->mPosition;
                            contact->mPosition.y = contactY;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

bool checkSpheres(CollisionShapeSphere* sphere, CollisionShapeSphere* other, ContactInfo* contact)
{
    s32 work[23];
    f32 x;
    ((sead::Vector3f*)((s32)work + 0xC))->setSub(sphere->mPosition, other->mPosition);
    f32 offsetX = field<f32>(work, 0xC);
    f32 offsetY = field<f32>(work, 0x10);
    f32 offsetZ = field<f32>(work, 0x14);
    field<f32>(work, 0x0) = offsetX;
    field<f32>(work, 0x4) = offsetY;
    field<f32>(work, 0x8) = offsetZ;
    f32 radiusSum = sphere->mRadius + other->mRadius;
    f32 distanceSq = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    if (radiusSum * radiusSum <= distanceSq || distanceSq <= 1.1920929e-7f) return false;
    if (contact) {
        copy<3>((void*)((s32)work + 0x34), &sphere->mPrevPosition);
        ((sead::Vector3f*)((s32)work + 64))->setSub(other->mPosition, other->mPrevPosition);
        ((sead::Vector3f*)((s32)work + 0x34))->setAdd(*(sead::Vector3f*)((s32)work + 0x34), *(sead::Vector3f*)((s32)work + 64));
        ((sead::Vector3f*)((s32)work + 0xC))->setSub(*(sead::Vector3f*)((s32)work + 0x34), other->mPosition);
        if (!(field<f32>(work, 0x0) * field<f32>(work, 0xC) + field<f32>(work, 0x4) * field<f32>(work, 0x10) + field<f32>(work, 0x8) * field<f32>(work, 0x14) < 0.0f) && !(distanceSq <= 0.0f)) {
            ((sead::Vector3f*)((s32)work + 0x4C))->setMul(*(sead::Vector3f*)work, 1.0f / __builtin_sqrtf(distanceSq));
            f32 normalY = field<f32>(work, 0x50);
            f32 normalZ = field<f32>(work, 0x54);
            contact->mNormal.x = field<f32>(work, 0x4C);
            contact->mNormal.y = normalY;
            contact->mNormal.z = normalZ;
            contact->mDepth = radiusSum - __builtin_sqrtf(distanceSq);
            ((sead::Vector3f*)((s32)work + 0x4C))->setMul(contact->mNormal, sphere->mRadius);
            copy<3>((void*)((s32)work + 32), (void*)((s32)work + 0x4C));
            ((sead::Vector3f*)((s32)work + 0x4C))->setSub(sphere->mPosition, *(sead::Vector3f*)((s32)work + 32));
            copy<3>(&contact->mPosition, (void*)((s32)work + 0x4C));
        } else {
            ((sead::Vector3f*)((s32)work + 0xC))->normalize();
            ((sead::Vector3f*)((s32)work + 0x4C))->setMul(*(sead::Vector3f*)((s32)work + 0xC), other->mRadius);
            copy<3>((void*)((s32)work + 0x18), (void*)((s32)work + 0x4C));
            ((sead::Vector3f*)((s32)work + 0x4C))->setAdd(other->mPosition, *(sead::Vector3f*)((s32)work + 0x18));
            copy<3>(&contact->mPosition, (void*)((s32)work + 0x4C));
            ((sead::Vector3f*)((s32)work + 0x24))->setSub(contact->mPosition, sphere->mPosition);
            f32 toContactX = field<f32>(work, 0x24);
            f32 toContactY = field<f32>(work, 0x28);
            f32 toContactZ = field<f32>(work, 0x2C);
            f32 contactDistance = __builtin_sqrtf(toContactX * toContactX + toContactY * toContactY + toContactZ * toContactZ);
            if (contactDistance != 0.0f) {
                field<f32>(work, 0x2C) = toContactZ / contactDistance;
                field<f32>(work, 0x24) = toContactX / contactDistance;
                field<f32>(work, 0x28) = toContactY / contactDistance;
            } else {
                ((sead::Vector3f*)((s32)work + 0x24))->normalize();
            }
            contact->mNormal.x = field<f32>(work, 0x24);
            contact->mNormal.y = field<f32>(work, 0x28);
            contact->mNormal.z = field<f32>(work, 0x2C);
            contact->mDepth = sphere->mRadius + contactDistance;
        }
    }
    return true;
}

bool checkCylinderPlane(CollisionShapeCylinder* cylinder, CollisionShapePlane* plane, ContactInfo* contact)
{
    s32 work[12];
    f32 x18;
    f32 x;
    f32 edgeX;
    f32 edgeZ;
    s32 isHit;
    ((sead::Vector3f*)((s32)work + 0x24))->setMul(cylinder->mSize, 0.5f);
    f32 normalZ = plane->mNormal.z;
    f32 normalX = plane->mNormal.x;
    f32 normalY = plane->mNormal.y;
    if (__builtin_sqrtf(normalX * normalX + normalZ * normalZ) == 0.0f) {
        edgeX = 0.0f;
        edgeZ = cylinder->mRadius;
    } else {
        f32 cylinderRadius = cylinder->mRadius;
        edgeX = normalX * cylinderRadius;
        edgeZ = normalZ * cylinderRadius;
    }
    f32 lowestY = !(normalY < 0.0f) ? -cylinder->mHalfHeight : cylinder->mHalfHeight;
    if (!(normalX <= 1.1920929e-7f)) x18 = -edgeX;
    if (normalX <= 1.1920929e-7f) x18 = 0.0f;
    if (normalY <= 1.1920929e-7f) lowestY = 0.0f;
    f32 lowestZ = normalZ <= 1.1920929e-7f ? 0.0f : -edgeZ;
    ((sead::Vector3f*)((s32)work + 0x18))->setMul(plane->mNormal, plane->mDistance);
    copy<3>((void*)((s32)work + 0xC), (void*)((s32)work + 0x18));
    ((sead::Vector3f*)work)->setSub(cylinder->mPosition, *(sead::Vector3f*)((s32)work + 0xC));
    f32 depth = -(normalX * x18 + normalY * lowestY + normalZ * lowestZ) - (normalX * field<f32>(work, 0x0) + normalY * field<f32>(work, 0x4) + normalZ * field<f32>(work, 0x8));
    if (depth <= 0.0f) {
        isHit = 0;
    } else {
        if (contact) {
            contact->mDepth = depth;
            contact->mNormal = plane->mNormal;
            contact->mPosition.x = x18;
            contact->mPosition.y = lowestY;
            contact->mPosition.z = lowestZ;
            contact->mPosition.setAdd(contact->mPosition, cylinder->mPosition);
        }
        isHit = 1;
    }
    return isHit;
}

bool checkSphereCapsule(CollisionShapeSphere* sphere, CollisionShapeCapsule* capsule, ContactInfo* contact)
{
    sead::Vector3f surfacePoint;
    sead::Vector3f scaledNormal;
    sead::Vector3f offset;
    sead::Vector3f toSurface;
    sead::Vector3f nearest;
    sead::Vector3f nearestPoint;
    sead::Vector3f toNearest;
    sead::Vector3f axis;
    f32 rate;
    sead::Vector3f scaledAxis;
    s32 isHit;
    f32 distanceSq = calcSqDistanceToSegment(&sphere->mPosition, &capsule->mStart, &capsule->mEnd, &rate, &axis);
    f32 radiusSum = capsule->mRadius + sphere->mRadius;
    if (radiusSum * radiusSum <= distanceSq) {
        isHit = 0;
    } else {
        if (contact) {
            contact->mDepth = radiusSum - __builtin_sqrtf(distanceSq);
            scaledAxis.setMul(axis, rate);
            toNearest = scaledAxis;
            nearest.setAdd(capsule->mStart, toNearest);
            nearestPoint = nearest;
            offset.setSub(sphere->mPosition, nearestPoint);
            contact->mNormal = offset;
            if (contact->mNormal.normalize() <= 0.0f) {
                contact->mNormal.x = sead::Vector3f::ey.x;
                contact->mNormal.y = flt((s32)data_007A9240);
                contact->mNormal.z = flt((s32)data_007A9244);
            }
            scaledNormal.setMul(contact->mNormal, sphere->mRadius);
            toSurface = scaledNormal;
            surfacePoint.setSub(sphere->mPosition, toSurface);
            s32 surfaceY = bits(surfacePoint.y);
            f32 surfaceZ = surfacePoint.z;
            contact->mPosition.x = surfacePoint.x;
            contact->mPosition.y = flt(surfaceY);
            contact->mPosition.z = surfaceZ;
        }
        isHit = 1;
    }
    return isHit;
}

bool checkCapsules(CollisionShapeCapsule* capsule, CollisionShapeCapsule* other, ContactInfo* contact)
{
    sead::Vector3f surfacePoint;
    sead::Vector3f scaledNormal;
    sead::Vector3f offset;
    sead::Vector3f otherNearest;
    sead::Vector3f otherScaledDirection;
    sead::Vector3f nearest;
    sead::Vector3f otherNearestPoint;
    sead::Vector3f scaledDirection;
    sead::Vector3f toSurface;
    sead::Vector3f otherAxis;
    sead::Vector3f otherLine;
    sead::Vector3f toNearest;
    sead::Vector3f toOtherNearest;
    sead::Vector3f axis;
    f32 otherRate;
    s32 rate[2];
    sead::Vector3f nearestPoint;
    sead::Vector3f direction;
    sead::Vector3f otherDirection;
    sead::Vector3f line;
    f32 x;
    s32 isHit;
    f32 distanceSq = calcSqDistanceOfSegments(&capsule->mStart, &capsule->mEnd, &other->mStart, &other->mEnd, (f32*)rate, &otherRate);
    f32 radiusSum = capsule->mRadius + other->mRadius;
    if (radiusSum * radiusSum <= distanceSq) {
        isHit = 0;
    } else {
        if (contact) {
            line.setSub(capsule->mEnd, capsule->mStart);
            axis = line;
            calcNormalized(&direction, &axis);
            otherLine.setSub(other->mEnd, other->mStart);
            otherAxis = otherLine;
            calcNormalized(&otherDirection, &otherAxis);
            contact->mDepth = radiusSum - __builtin_sqrtf(distanceSq);
            scaledDirection.setMul(direction, field<f32>(rate, 0x0));
            f32 scaledY = scaledDirection.y;
            f32 scaledZ = scaledDirection.z;
            toNearest.x = scaledDirection.x;
            toNearest.y = scaledY;
            toNearest.z = scaledZ;
            nearest.setAdd(capsule->mStart, toNearest);
            f32 nearestX = nearest.x;
            f32 nearestY = nearest.y;
            f32 nearestZ = nearest.z;
            otherAxis.x = nearestX;
            otherAxis.y = nearestY;
            otherAxis.z = nearestZ;
            nearestPoint.x = nearestX;
            nearestPoint.y = nearestY;
            nearestPoint.z = nearestZ;
            otherScaledDirection.setMul(otherDirection, otherRate);
            f32 otherScaledY = otherScaledDirection.y;
            f32 otherScaledZ = otherScaledDirection.z;
            toOtherNearest.x = otherScaledDirection.x;
            toOtherNearest.y = otherScaledY;
            toOtherNearest.z = otherScaledZ;
            otherNearest.setAdd(other->mEnd, toOtherNearest);
            f32 otherNearestY = otherNearest.y;
            f32 otherNearestZ = otherNearest.z;
            otherNearestPoint.x = otherNearest.x;
            otherNearestPoint.y = otherNearestY;
            otherNearestPoint.z = otherNearestZ;
            offset.setSub(nearestPoint, otherNearestPoint);
            f32 offsetX = offset.x;
            f32 offsetY = offset.y;
            f32 offsetZ = offset.z;
            toNearest.x = offsetX;
            contact->mNormal.x = offsetX;
            contact->mNormal.y = offsetY;
            contact->mNormal.z = offsetZ;
            if (contact->mNormal.normalize() <= 0.0f) {
                contact->mNormal.x = sead::Vector3f::ey.x;
                contact->mNormal.y = flt((s32)data_007A9240);
                contact->mNormal.z = flt((s32)data_007A9244);
            }
            scaledNormal.setMul(contact->mNormal, capsule->mRadius);
            f32 scaledNormalY = scaledNormal.y;
            f32 scaledNormalZ = scaledNormal.z;
            toSurface.x = scaledNormal.x;
            toSurface.y = scaledNormalY;
            toSurface.z = scaledNormalZ;
            surfacePoint.setAdd(nearestPoint, toSurface);
            s32 surfaceY = bits(surfacePoint.y);
            f32 surfaceZ = surfacePoint.z;
            contact->mPosition.x = surfacePoint.x;
            contact->mPosition.y = flt(surfaceY);
            contact->mPosition.z = surfaceZ;
        }
        isHit = 1;
    }
    return isHit;
}
