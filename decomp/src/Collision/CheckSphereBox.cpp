#include "Collision/CheckSphereBox.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CheckSphereCylinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Library/FallbackFont.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

bool checkSphereBox(CollisionShapeSphere* sphere, CollisionShapeOrientedBox* box, ContactInfo* contact)
{
    sead::Vector3f toStillHit;
    sead::Vector3f hitPoint;
    sead::Vector3f scaledAxis;
    sead::Vector3f axisX;
    sead::Vector3f axisZ2;
    sead::Vector3f axisZ;
    sead::Vector3f stillAxisY;
    sead::Vector3f path;
    sead::Vector3f stillAxisX;
    sead::Vector3f toContact;
    sead::Vector3f boxOffset;
    sead::Vector3f stillAxisZ2;
    sead::Vector3f axisY;
    sead::Vector3f surfacePoint;
    sead::Vector3f stillHitPoint;
    sead::Vector3f stillAxis;
    sead::Vector3f stillAxisZ;
    sead::Vector3f scaled;
    sead::Vector3f stillScaledAxis;
    sead::Vector3f direction;
    sead::Vector3f localAxis;
    sead::Vector3f toHit;
    sead::Vector3f offset;
    sead::Vector3f scaledNormal;
    sead::Vector3f localNormal;
    sead::Vector3f past;
    sead::Vector3f toSurface;
    sead::Vector3f halfSize;
    sead::Vector3f prevPosition;
    sead::Vector3f boxMove;
    sead::Vector3f rayStart;
    sead::Vector3f back;
    f32 x;
    f32 stillPushOut;
    f32 pushOut;
    f32 pastX;
    f32 pastY;
    f32 pastZ;
    offset.setSub(sphere->mPosition, box->mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    f32 radius = sphere->mRadius;
    halfSize.setMul(box->mSize, 0.5f);
    f32 halfX = halfSize.x;
    f32 localX = box->mRotation.m[0][0] * offsetX + box->mRotation.m[1][0] * offsetY + box->mRotation.m[2][0] * offsetZ;
    if (!(localX >= halfX + radius) && !(localX <= -(halfX + radius))) {
        f32 localY = box->mRotation.m[0][1] * offsetX + box->mRotation.m[1][1] * offsetY + box->mRotation.m[2][1] * offsetZ;
        f32 halfY = halfSize.y;
        if (!(localY >= halfY + radius) && !(localY <= -(halfY + radius))) {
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
                if (halfY < localY) {
                    pastY = localY - halfY;
                } else {
                    if (!(-halfY > localY)) {
                        past.y = 0.0f;
                        goto L59;
                    }
                    pastY = halfY + localY;
                }
                past.y = pastY;
            L59:;
                if (halfZ < localZ) {
                    pastZ = localZ - halfZ;
                } else {
                    if (!(-halfZ > localZ)) {
                        past.z = 0.0f;
                        goto L64;
                    }
                    pastZ = halfZ + localZ;
                }
                past.z = pastZ;
            L64:;
                f32 distanceX = past.x;
                f32 distanceY = past.y;
                f32 distanceZ = past.z;
                f32 distanceSq = distanceX * distanceX + distanceY * distanceY + distanceZ * distanceZ;
                if (!(radius * radius <= distanceSq)) {
                    if (contact) {
                        f32 sign = 1.0f;
                        if (!(distanceSq <= 0.0f)) {
                            contact->mDepth = radius - __builtin_sqrtf(distanceSq);
                            scaled.setMul(past, sign / __builtin_sqrtf(distanceSq));
                            f32 y4 = scaled.y;
                            f32 z4 = scaled.z;
                            localNormal.x = scaled.x;
                            localNormal.y = y4;
                            localNormal.z = z4;
                            transformVector(&contact->mNormal, &box->mRotation, &localNormal);
                            scaledNormal.setMul(contact->mNormal, sphere->mRadius);
                            toSurface = scaledNormal;
                            surfacePoint.setSub(sphere->mPosition, toSurface);
                            f32 x33 = surfacePoint.x;
                            f32 y5 = surfacePoint.y;
                            f32 z5 = surfacePoint.z;
                            localNormal.x = x33;
                            contact->mPosition.x = x33;
                            contact->mPosition.y = y5;
                            contact->mPosition.z = z5;
                        } else {
                            boxOffset.setSub(box->mPosition, box->mPrevPosition);
                            boxMove = boxOffset;
                            prevPosition = sphere->mPrevPosition;
                            prevPosition.setAdd(prevPosition, boxMove);
                            path.setSub(sphere->mPosition, prevPosition);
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
                                back.setMul(back, sphere->mRadius);
                                rayStart.setSub(rayStart, back);
                                f32 sphereRadius = sphere->mRadius;
                                bool isHit = checkRayBox(box, &rayStart, &direction, contact, sphereRadius + pathLength, sphereRadius);
                                if (!isHit) {
                                    f32 rateX = (!(localX > 0.0f) ? -localX : localX) / halfSize.x;
                                    f32 rateY = (!(localY > 0.0f) ? -localY : localY) / halfSize.y;
                                    f32 rateZ = (!(localZ > 0.0f) ? -localZ : localZ) / halfSize.z;
                                    if (!(rateX > rateY)) {
                                        if (rateY > rateZ) {
                                            if (!(localY >= 0.0f)) sign = -1.0f;
                                            axisY.setMul(sead::Vector3f::ey, sign);
                                            f32 y8 = axisY.y;
                                            f32 z8 = axisY.z;
                                            localAxis.x = axisY.x;
                                            localAxis.y = y8;
                                            localAxis.z = z8;
                                            if (!(localY > 0.0f)) localY = -localY;
                                            pushOut = halfSize.y - localY;
                                            goto L1A2;
                                        }
                                        if (!(localZ >= 0.0f)) sign = -1.0f;
                                        axisZ.setMul(sead::Vector3f::ez, sign);
                                        f32 y7 = axisZ.y;
                                        f32 z7 = axisZ.z;
                                        localAxis.x = axisZ.x;
                                        localAxis.y = y7;
                                        localAxis.z = z7;
                                        if (localZ > 0.0f) goto L1A0;
                                    } else {
                                        if (rateX > rateZ) {
                                            if (!(localX >= 0.0f)) sign = -1.0f;
                                            axisX.setMul(sead::Vector3f::ex, sign);
                                            f32 y10 = axisX.y;
                                            f32 z10 = axisX.z;
                                            localAxis.x = axisX.x;
                                            localAxis.y = y10;
                                            localAxis.z = z10;
                                            if (!(localX > 0.0f)) localX = -localX;
                                            pushOut = halfSize.x - localX;
                                            goto L1A2;
                                        }
                                        if (!(localZ >= 0.0f)) sign = -1.0f;
                                        axisZ2.setMul(sead::Vector3f::ez, sign);
                                        f32 y9 = axisZ2.y;
                                        f32 z9 = axisZ2.z;
                                        localAxis.x = axisZ2.x;
                                        localAxis.y = y9;
                                        localAxis.z = z9;
                                        if (localZ > 0.0f) goto L1A0;
                                    }
                                    localZ = -localZ;
                                L1A0:;
                                    pushOut = halfSize.z - localZ;
                                L1A2:;
                                    contact->mDepth = radius + pushOut;
                                    transformVector(&contact->mNormal, &box->mRotation, &localAxis);
                                    scaledAxis.setMul(contact->mNormal, sphere->mRadius);
                                    f32 y11 = scaledAxis.y;
                                    f32 z11 = scaledAxis.z;
                                    toHit.x = scaledAxis.x;
                                    toHit.y = y11;
                                    toHit.z = z11;
                                    hitPoint.setSub(sphere->mPosition, toHit);
                                    f32 y12 = hitPoint.y;
                                    f32 z12 = hitPoint.z;
                                    contact->mPosition.x = hitPoint.x;
                                    contact->mPosition.y = y12;
                                    contact->mPosition.z = z12;
                                } else {
                                    toContact.setSub(contact->mPosition, sphere->mPosition);
                                    contact->mDepth = sphere->mRadius + (toContact.x * contact->mNormal.x + toContact.y * contact->mNormal.y + toContact.z * contact->mNormal.z);
                                }
                            } else {
                                f32 stillRateX = (!(localX > 0.0f) ? -localX : localX) / halfSize.x;
                                f32 stillRateY = (!(localY > 0.0f) ? -localY : localY) / halfSize.y;
                                f32 stillRateZ = (!(localZ > 0.0f) ? -localZ : localZ) / halfSize.z;
                                if (!(stillRateX > stillRateY)) {
                                    if (stillRateY > stillRateZ) {
                                        if (!(localY >= 0.0f)) sign = -1.0f;
                                        stillAxisY.setMul(sead::Vector3f::ey, sign);
                                        f32 y13 = stillAxisY.y;
                                        f32 z13 = stillAxisY.z;
                                        stillAxis.x = stillAxisY.x;
                                        stillAxis.y = y13;
                                        stillAxis.z = z13;
                                        if (!(localY > 0.0f)) localY = -localY;
                                        stillPushOut = halfSize.y - localY;
                                        goto LFF;
                                    }
                                    if (!(localZ >= 0.0f)) sign = -1.0f;
                                    stillAxisZ.setMul(sead::Vector3f::ez, sign);
                                    stillAxis = stillAxisZ;
                                    if (localZ > 0.0f) goto LFD;
                                } else {
                                    if (stillRateX > stillRateZ) {
                                        if (!(localX >= 0.0f)) sign = -1.0f;
                                        stillAxisX.setMul(sead::Vector3f::ex, sign);
                                        stillAxis = stillAxisX;
                                        if (!(localX > 0.0f)) localX = -localX;
                                        stillPushOut = halfSize.x - localX;
                                        goto LFF;
                                    }
                                    if (!(localZ >= 0.0f)) sign = -1.0f;
                                    stillAxisZ2.setMul(sead::Vector3f::ez, sign);
                                    stillAxis = stillAxisZ2;
                                    if (localZ > 0.0f) goto LFD;
                                }
                                localZ = -localZ;
                            LFD:;
                                stillPushOut = halfSize.z - localZ;
                            LFF:;
                                contact->mDepth = radius + stillPushOut;
                                transformVector(&contact->mNormal, &box->mRotation, &stillAxis);
                                stillScaledAxis.setMul(contact->mNormal, sphere->mRadius);
                                f32 y14 = stillScaledAxis.y;
                                f32 z14 = stillScaledAxis.z;
                                toStillHit.x = stillScaledAxis.x;
                                toStillHit.y = y14;
                                toStillHit.z = z14;
                                stillHitPoint.setSub(sphere->mPosition, toStillHit);
                                f32 y15 = stillHitPoint.y;
                                f32 z15 = stillHitPoint.z;
                                contact->mPosition.x = stillHitPoint.x;
                                contact->mPosition.y = y15;
                                contact->mPosition.z = z15;
                            }
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}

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

bool checkSpherePlane(CollisionShapeSphere* sphere, CollisionShapePlane* plane, ContactInfo* contact)
{
    sead::Vector3f surfacePoint;
    sead::Vector3f toSurface;
    sead::Vector3f scaledNormal;
    s32 isHit;
    f32 radius = sphere->mRadius;
    f32 depth = radius - (plane->mNormal.x * sphere->mPosition.x + plane->mNormal.y * sphere->mPosition.y + plane->mNormal.z * sphere->mPosition.z - plane->mDistance);
    if (radius <= depth) {
        isHit = 0;
    } else {
        if (contact) {
            contact->mDepth = depth;
            contact->mNormal = plane->mNormal;
            scaledNormal.setMul(contact->mNormal, sphere->mRadius - depth);
            toSurface = scaledNormal;
            surfacePoint.setAdd(sphere->mPosition, toSurface);
            contact->mPosition = surfacePoint;
        }
        isHit = 1;
    }
    return isHit;
}

bool checkCapsulePlane(CollisionShapeCapsule* capsule, CollisionShapePlane* plane, ContactInfo* contact)
{
    s32 work[21];
    f32 x;
    s32 isHit;
    ((sead::Vector3f*)work)->setSub(capsule->mEnd, capsule->mStart);
    copy<3>((void*)((s32)work + 0x2C), work);
    f32 length = calcNormalized((sead::Vector3f*)((s32)work + 16), (sead::Vector3f*)((s32)work + 0x2C));
    f32 normalY = plane->mNormal.y;
    f32 axisY = field<f32>(work, 0x14);
    f32 productX = field<f32>(work, 0x10) * plane->mNormal.x;
    f32 normalZ = plane->mNormal.z;
    f32 axisZ = field<f32>(work, 0x18);
    s32 startX = bits(capsule->mStart.x);
    s32 startY = bits(capsule->mStart.y);
    field<s32>(work, 0x24) = bits(capsule->mStart.z);
    field<s32>(work, 0x1C) = startX;
    field<s32>(work, 0x20) = startY;
    f32 slope = productX + axisY * normalY + axisZ * normalZ;
    if (!(slope > 0.0f)) {
        if (slope < 0.0f) {
            ((sead::Vector3f*)((s32)work + 0x44))->setMul(*(sead::Vector3f*)((s32)work + 16), length);
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x44));
            ((sead::Vector3f*)((s32)work + 0x1C))->setAdd(*(sead::Vector3f*)((s32)work + 0x1C), *(sead::Vector3f*)((s32)work + 4));
        }
    } else {
        ((sead::Vector3f*)((s32)work + 0x44))->setMul(*(sead::Vector3f*)((s32)work + 16), length);
        copy<3>(work, (void*)((s32)work + 0x44));
        ((sead::Vector3f*)((s32)work + 0x1C))->setSub(*(sead::Vector3f*)((s32)work + 0x1C), *(sead::Vector3f*)work);
    }
    ((sead::Vector3f*)work)->setMul(plane->mNormal, plane->mDistance);
    copy<3>((void*)((s32)work + 0x38), work);
    ((sead::Vector3f*)work)->setSub(*(sead::Vector3f*)((s32)work + 0x1C), *(sead::Vector3f*)((s32)work + 0x38));
    f32 offsetX = field<f32>(work, 0x0);
    f32 offsetY = field<f32>(work, 0x4);
    f32 offsetZ = field<f32>(work, 0x8);
    field<f32>(work, 0x2C) = offsetX;
    field<f32>(work, 0x30) = offsetY;
    field<f32>(work, 0x34) = offsetZ;
    field<f32>(work, 0x38) = offsetX;
    field<f32>(work, 0x3C) = offsetY;
    field<f32>(work, 0x40) = offsetZ;
    f32 depth = capsule->mRadius - (plane->mNormal.x * offsetX + plane->mNormal.y * offsetY + plane->mNormal.z * offsetZ);
    if (depth <= 0.0f) {
        isHit = 0;
    } else {
        if (contact) {
            contact->mDepth = depth;
            contact->mNormal = plane->mNormal;
            ((sead::Vector3f*)((s32)work + 0x44))->setMul(contact->mNormal, capsule->mRadius);
            copy<3>((void*)((s32)work + 4), (void*)((s32)work + 0x44));
            ((sead::Vector3f*)((s32)work + 0x44))->setSub(*(sead::Vector3f*)((s32)work + 0x1C), *(sead::Vector3f*)((s32)work + 4));
            copy<3>(&contact->mPosition, (void*)((s32)work + 0x44));
        }
        isHit = 1;
    }
    return isHit;
}
