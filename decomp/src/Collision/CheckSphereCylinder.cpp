#include "Collision/CheckSphereCylinder.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool checkSphereCylinder(CollisionShapeSphere* sphere, CollisionShapeCylinder* cylinder, ContactInfo* contact)
{
    s32 work[24];
    f32 x;
    f32 contactY;
    ((sead::Vector3f*)((s32)work + 0xC))->setSub(sphere->mPosition, cylinder->mPosition);
    f32 offsetX = field<f32>(work, 0xC);
    f32 offsetY = field<f32>(work, 0x10);
    f32 offsetZ = field<f32>(work, 0x14);
    field<f32>(work, 0x0) = offsetX;
    field<f32>(work, 0x4) = offsetY;
    field<f32>(work, 0x8) = offsetZ;
    f32 radius = sphere->mRadius;
    f32 cylinderRadius = cylinder->mRadius;
    f32 axisDistanceSq = offsetX * offsetX + offsetZ * offsetZ;
    if (!((radius + cylinderRadius) * (radius + cylinderRadius) <= axisDistanceSq)) {
        f32 halfHeight = cylinder->mHalfHeight;
        if (!(offsetY >= radius + halfHeight) && !(offsetY <= -(radius + halfHeight))) {
            if (!(offsetY > 0.0f)) offsetY = -offsetY;
            f32 heightAbove = offsetY - halfHeight;
            if (!(heightAbove > 0.0f) || !(radius * radius <= axisDistanceSq - cylinderRadius * cylinderRadius + heightAbove * heightAbove)) {
                if (contact) {
                    if (!(cylinderRadius <= __builtin_sqrtf(axisDistanceSq))) {
                        if (heightAbove > 0.0f) {
                            contact->mDepth = sphere->mRadius - heightAbove;
                            if (!(field<f32>(work, 0x4) >= 0.0f)) {
                                if (!(sphere->mPosition.y < sphere->mPrevPosition.y)) goto LC3;
                                contact->mNormal.x = 0.0f;
                                contact->mNormal.y = -1.0f;
                                contact->mNormal.z = 0.0f;
                                contact->mPosition = sphere->mPosition;
                                contactY = contact->mPosition.y + heightAbove;
                            } else {
                                contact->mNormal.x = 0.0f;
                                contact->mNormal.y = 1.0f;
                                contact->mNormal.z = 0.0f;
                                contact->mPosition = sphere->mPosition;
                                contactY = contact->mPosition.y - heightAbove;
                            }
                            contact->mPosition.y = contactY;
                            return true;
                        }
                    LC3:;
                        copy<3>((void*)((s32)work + 0x38), &sphere->mPrevPosition);
                        ((sead::Vector3f*)((s32)work + 0x44))->setSub(cylinder->mPosition, cylinder->mPrevPosition);
                        ((sead::Vector3f*)((s32)work + 0x38))->setAdd(*(sead::Vector3f*)((s32)work + 0x38), *(sead::Vector3f*)((s32)work + 0x44));
                        ((sead::Vector3f*)((s32)work + 0x2C))->setSub(*(sead::Vector3f*)((s32)work + 0x38), cylinder->mPosition);
                        field<f32>(work, 0x4) = 0.0f;
                        field<f32>(work, 0x30) = 0.0f;
                        f32 flatX = field<f32>(work, 0x0);
                        f32 flatZ = field<f32>(work, 0x8);
                        if (!(flatX * field<f32>(work, 0x2C) + 0.0f * 0.0f + flatZ * field<f32>(work, 0x34) < 0.0f) && !(__builtin_sqrtf(axisDistanceSq) <= 0.0f)) {
                            f32 flatNormalX = flatX / __builtin_sqrtf(axisDistanceSq);
                            field<f32>(work, 0x0) = flatNormalX;
                            field<f32>(work, 0x8) = flatZ / __builtin_sqrtf(axisDistanceSq);
                            contact->mDepth = sphere->mRadius - (__builtin_sqrtf(axisDistanceSq) - cylinder->mRadius);
                            contact->mNormal.x = flatNormalX;
                            contact->mNormal.y = field<f32>(work, 0x4);
                            contact->mNormal.z = field<f32>(work, 0x8);
                            ((sead::Vector3f*)((s32)work + 0x50))->setMul(*(sead::Vector3f*)work, __builtin_sqrtf(axisDistanceSq) - cylinder->mRadius);
                            copy<3>((void*)((s32)work + 0x18), (void*)((s32)work + 0x50));
                            ((sead::Vector3f*)((s32)work + 0x50))->setSub(sphere->mPosition, *(sead::Vector3f*)((s32)work + 0x18));
                            copy<3>(&contact->mPosition, (void*)((s32)work + 0x50));
                        } else {
                            ((sead::Vector3f*)((s32)work + 0x2C))->normalize();
                            ((sead::Vector3f*)((s32)work + 0x50))->setMul(*(sead::Vector3f*)((s32)work + 0x2C), cylinder->mRadius);
                            copy<3>((void*)((s32)work + 16), (void*)((s32)work + 0x50));
                            ((sead::Vector3f*)((s32)work + 0x50))->setAdd(cylinder->mPosition, *(sead::Vector3f*)((s32)work + 16));
                            copy<3>(&contact->mPosition, (void*)((s32)work + 0x50));
                            ((sead::Vector3f*)((s32)work + 0x1C))->setSub(contact->mPosition, sphere->mPosition);
                            f32 toContactX = field<f32>(work, 0x1C);
                            f32 toContactY = field<f32>(work, 0x20);
                            f32 toContactZ = field<f32>(work, 0x24);
                            f32 contactDistance = __builtin_sqrtf(toContactX * toContactX + toContactY * toContactY + toContactZ * toContactZ);
                            if (!(contactDistance > 0.0f)) {
                                ((sead::Vector3f*)((s32)work + 0x1C))->normalize();
                            } else {
                                field<f32>(work, 0x24) = toContactZ / contactDistance;
                                field<f32>(work, 0x1C) = toContactX / contactDistance;
                                field<f32>(work, 0x20) = toContactY / contactDistance;
                            }
                            contact->mNormal.x = field<f32>(work, 0x1C);
                            contact->mNormal.y = field<f32>(work, 0x20);
                            contact->mNormal.z = field<f32>(work, 0x24);
                            contact->mDepth = sphere->mRadius + contactDistance;
                        }
                    } else if (!(heightAbove > 0.0f)) {
                        f32 sideNormalX = offsetX / __builtin_sqrtf(axisDistanceSq);
                        field<f32>(work, 0x0) = sideNormalX;
                        field<f32>(work, 0x8) = offsetZ / __builtin_sqrtf(axisDistanceSq);
                        field<f32>(work, 0x4) = 0.0f;
                        contact->mDepth = sphere->mRadius - (__builtin_sqrtf(axisDistanceSq) - cylinder->mRadius);
                        contact->mNormal.x = sideNormalX;
                        contact->mNormal.y = field<f32>(work, 0x4);
                        contact->mNormal.z = field<f32>(work, 0x8);
                        ((sead::Vector3f*)((s32)work + 0x2C))->setMul(*(sead::Vector3f*)work, __builtin_sqrtf(axisDistanceSq) - cylinder->mRadius);
                        copy<3>((void*)((s32)work + 32), (void*)((s32)work + 0x2C));
                        ((sead::Vector3f*)((s32)work + 0x2C))->setSub(sphere->mPosition, *(sead::Vector3f*)((s32)work + 32));
                        copy<3>(&contact->mPosition, (void*)((s32)work + 0x2C));
                    } else {
                        s32 topHeight = bits(cylinder->mHalfHeight);
                        field<f32>(work, 0x3C) = offsetX / __builtin_sqrtf(axisDistanceSq) * cylinderRadius;
                        field<s32>(work, 0x40) = topHeight;
                        field<f32>(work, 0x44) = offsetZ / __builtin_sqrtf(axisDistanceSq) * cylinderRadius;
                        ((sead::Vector3f*)((s32)work + 0x3C))->setAdd(*(sead::Vector3f*)((s32)work + 0x3C), cylinder->mPosition);
                        ((sead::Vector3f*)((s32)work + 0x30))->setSub(sphere->mPosition, *(sead::Vector3f*)((s32)work + 0x3C));
                        f32 fromEdgeX = field<f32>(work, 0x30);
                        f32 fromEdgeY = field<f32>(work, 0x34);
                        f32 fromEdgeZ = field<f32>(work, 0x38);
                        f32 edgeDistance = __builtin_sqrtf(fromEdgeX * fromEdgeX + fromEdgeY * fromEdgeY + fromEdgeZ * fromEdgeZ);
                        ((sead::Vector3f*)((s32)work + 0x30))->setMul(*(sead::Vector3f*)((s32)work + 0x30), 1.0f / edgeDistance);
                        contact->mDepth = sphere->mRadius - edgeDistance;
                        contact->mNormal.x = field<f32>(work, 0x30);
                        contact->mNormal.y = field<f32>(work, 0x34);
                        contact->mNormal.z = field<f32>(work, 0x38);
                        ((sead::Vector3f*)((s32)work + 0x48))->setMul(*(sead::Vector3f*)((s32)work + 0x30), contact->mDepth);
                        copy<3>((void*)((s32)work + 0x14), (void*)((s32)work + 0x48));
                        ((sead::Vector3f*)((s32)work + 0x48))->setAdd(*(sead::Vector3f*)((s32)work + 0x14), sphere->mPosition);
                        copy<3>(&contact->mPosition, (void*)((s32)work + 0x48));
                    }
                }
                return true;
            }
        }
    }
    return false;
}

bool checkCapsuleCylinder(CollisionShapeCapsule* capsule, CollisionShapeCylinder* cylinder, ContactInfo* contact)
{
    sead::Vector3f surfacePoint;
    sead::Vector3f scaledNormal;
    sead::Vector3f offset;
    sead::Vector3f cylinderNearest;
    sead::Vector3f toSurface;
    sead::Vector3f scratch;
    sead::Vector3f capsulePoint;
    sead::Vector3f scaledCylinderLine;
    sead::Vector3f scratch2;
    sead::Vector3f backEdgePoint;
    sead::Vector3f capsuleNearest;
    sead::Vector3f axis;
    sead::Vector3f edgePoint;
    sead::Vector3f bottom;
    sead::Vector3f top;
    s32 cylinderRate[2];
    sead::Vector3f cylinderPoint;
    f32 capsuleRate;
    f32 b64;
    f32 b60;
    sead::Vector3f capsuleLine;
    sead::Vector3f cylinderLine;
    sead::Vector3f scaledCapsuleLine;
    sead::Vector3f* value;
    f32 x;
    f32 innerDistanceSq;
    f32 bottomY = cylinder->mPosition.y;
    f32 bottomZ = cylinder->mPosition.z;
    bottom.x = cylinder->mPosition.x;
    bottom.y = bottomY;
    bottom.z = bottomZ;
    bottom.y = bottomY - cylinder->mHalfHeight;
    f32 topY = cylinder->mPosition.y;
    f32 topZ = cylinder->mPosition.z;
    top.x = cylinder->mPosition.x;
    top.y = topY;
    top.z = topZ;
    top.y = topY + cylinder->mHalfHeight;
    f32 distanceSq = calcSqDistanceOfSegments(&capsule->mStart, &capsule->mEnd, &bottom, &top, &capsuleRate, (f32*)cylinderRate);
    f32 radius = cylinder->mRadius;
    f32 radiusSum = capsule->mRadius + radius;
    if (!(distanceSq >= radiusSum * radiusSum)) {
        f32 innerBottomY = bottom.y + radius;
        bottom.y = innerBottomY;
        f32 innerTopY = top.y - cylinder->mRadius;
        top.y = innerTopY;
        if (innerBottomY != innerTopY) {
            innerDistanceSq = calcSqDistanceOfSegments(&capsule->mStart, &capsule->mEnd, &bottom, &top, &b64, &b60);
        } else {
            innerDistanceSq = calcSqDistanceToSegment(&bottom, &capsule->mStart, &capsule->mEnd, NULL, NULL);
        }
        if (innerDistanceSq >= radiusSum * radiusSum) {
            f32 cylinderY = cylinder->mPosition.y;
            f32 halfHeight = cylinder->mHalfHeight;
            f32 cylinderX = cylinder->mPosition.x;
            f32 capY = field<s32>(cylinderRate, 0x0) >= 0x3F000000 ? cylinderY + halfHeight : cylinderY - halfHeight;
            f32 cylinderZ = cylinder->mPosition.z;
            value = &capsule->mStart;
            axis.setSub(*value, capsule->mEnd);
            f32 axisX = axis.x;
            f32 axisZ = axis.z;
            f32 axisLength = __builtin_sqrtf(axisX * axisX + axisZ * axisZ);
            if (axisLength == 0.0f) {
                if (!(capsule->mStart.y > capY) && !(capsule->mEnd.y > capY)) return false;
            } else {
                f32 inverseLength = 1.0f / axisLength;
                f32 directionZ = axisZ * inverseLength;
                edgePoint.x = cylinderX;
                edgePoint.y = capY;
                edgePoint.z = cylinderZ;
                f32 edgeRadius = cylinder->mRadius;
                edgePoint.x = cylinderX + axisX * inverseLength * edgeRadius;
                edgePoint.z = cylinderZ + axisZ * inverseLength * edgeRadius;
                f32 capsuleRadius = capsule->mRadius;
                f32 edgeDistanceSq = calcSqDistanceToSegment(&edgePoint, &capsule->mStart, &capsule->mEnd, NULL, NULL);
                if (edgeDistanceSq >= capsuleRadius * capsuleRadius) return false;
                f32 backX = -(axisX * inverseLength);
                axis.x = backX;
                axis.y = -axis.y;
                f32 backZ = -directionZ;
                directionZ = backZ;
                backEdgePoint.x = cylinderX;
                backEdgePoint.y = capY;
                backEdgePoint.z = cylinderZ;
                f32 backEdgeRadius = cylinder->mRadius;
                backEdgePoint.x = cylinderX + backX * backEdgeRadius;
                backEdgePoint.z = cylinderZ + backZ * backEdgeRadius;
                f32 backEdgeDistanceSq = calcSqDistanceToSegment(&backEdgePoint, &capsule->mStart, &capsule->mEnd, NULL, NULL);
                if (backEdgeDistanceSq >= capsuleRadius * capsuleRadius) return false;
            }
        }
        if (contact) {
            bottom.y -= cylinder->mRadius;
            top.y += cylinder->mRadius;
            capsuleLine.setSub(capsule->mEnd, capsule->mStart);
            cylinderLine.setSub(top, bottom);
            contact->mDepth = radiusSum - __builtin_sqrtf(distanceSq);
            scaledCapsuleLine.setMul(capsuleLine, capsuleRate);
            f32 scaledCapsuleY = scaledCapsuleLine.y;
            f32 scaledCapsuleZ = scaledCapsuleLine.z;
            scratch.x = scaledCapsuleLine.x;
            scratch.y = scaledCapsuleY;
            scratch.z = scaledCapsuleZ;
            capsuleNearest.setAdd(capsule->mStart, scratch);
            f32 capsuleNearestX = capsuleNearest.x;
            f32 capsuleNearestY = capsuleNearest.y;
            f32 capsuleNearestZ = capsuleNearest.z;
            scratch2.x = capsuleNearestX;
            scratch2.y = capsuleNearestY;
            scratch2.z = capsuleNearestZ;
            capsulePoint.x = capsuleNearestX;
            capsulePoint.y = capsuleNearestY;
            capsulePoint.z = capsuleNearestZ;
            scaledCylinderLine.setMul(cylinderLine, field<f32>(cylinderRate, 0x0));
            f32 scaledCylinderY = scaledCylinderLine.y;
            f32 scaledCylinderZ = scaledCylinderLine.z;
            scratch2.x = scaledCylinderLine.x;
            scratch2.y = scaledCylinderY;
            scratch2.z = scaledCylinderZ;
            cylinderNearest.setAdd(bottom, scratch2);
            f32 cylinderNearestX = cylinderNearest.x;
            f32 cylinderNearestY = cylinderNearest.y;
            f32 cylinderNearestZ = cylinderNearest.z;
            scratch.x = cylinderNearestX;
            f32 normalY = cylinderNearestY;
            f32 normalZ = cylinderNearestZ;
            cylinderPoint.x = cylinderNearestX;
            cylinderPoint.y = cylinderNearestY;
            cylinderPoint.z = cylinderNearestZ;
            offset.setSub(capsulePoint, cylinderPoint);
            f32 offsetX = offset.x;
            f32 offsetY = offset.y;
            f32 offsetZ = offset.z;
            scratch.x = offsetX;
            normalY = offsetY;
            normalZ = offsetZ;
            contact->mNormal.x = offsetX;
            contact->mNormal.y = normalY;
            contact->mNormal.z = normalZ;
            f32 length = contact->mNormal.normalize();
            if (length <= 0.0f) {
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
            surfacePoint.setSub(capsulePoint, toSurface);
            value = (sead::Vector3f*)bits(surfacePoint.y);
            f32 surfaceZ = surfacePoint.z;
            contact->mPosition.x = surfacePoint.x;
            contact->mPosition.y = flt((s32)value);
            contact->mPosition.z = surfaceZ;
        }
        return true;
    }
    return false;
}

bool checkBoxPoint(CollisionShapeOrientedBox* box, sead::Vector3f* point, ContactInfo* contact, f32 margin)
{
    sead::Vector3f inward;
    sead::Vector3f offset;
    sead::Vector3f face;
    sead::Vector3f halfSize;
    f32 x;
    sead::Vector3f* contactPosition;
    f32 faceZ;
    f32 depthX;
    f32 depthY;
    f32 depthZ;
    halfSize.setMul(box->mSize, 0.5f);
    sead::Vector3f* position = point;
    f32 reachX = halfSize.x + margin;
    f32 reachY = halfSize.y + margin;
    f32 reachZ = halfSize.z + margin;
    offset.setSub(*position, box->mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    f32 localX = box->mRotation.m[0][0] * offsetX + box->mRotation.m[1][0] * offsetY + box->mRotation.m[2][0] * offsetZ;
    f32 localY = box->mRotation.m[0][1] * offsetX + box->mRotation.m[1][1] * offsetY + box->mRotation.m[2][1] * offsetZ;
    f32 localZ = box->mRotation.m[0][2] * offsetX + box->mRotation.m[1][2] * offsetY + box->mRotation.m[2][2] * offsetZ;
    if (localX >= 0.0f) {
        face.x = reachX;
        depthX = reachX - localX;
    } else {
        depthX = reachX + localX;
        face.x = -reachX;
    }
    if (!(depthX < 0.0f)) {
        if (localY >= 0.0f) {
            face.y = reachY;
            depthY = reachY - localY;
        } else {
            depthY = reachY + localY;
            face.y = -reachY;
        }
        if (!(depthY < 0.0f)) {
            if (localZ >= 0.0f) {
                face.z = reachZ;
                depthZ = reachZ - localZ;
            } else {
                depthZ = reachZ + localZ;
                face.z = -reachZ;
            }
            if (!(0.0f > depthZ)) {
                if (contact) {
                    if (depthX != depthY) {
                        if (depthX != depthZ) {
                            if (depthY != depthZ) {
                                if (depthX > depthY) {
                                    if (depthY > depthZ) goto L9D;
                                    goto L91;
                                }
                                if (depthX > depthZ) goto L9D;
                            } else if (!(depthY > depthX)) {
                                face.x = 0.0f;
                                contact->mDepth = 0.0f;
                                f32 edgeY = face.y;
                                f32 edgeZ = face.z;
                                contact->mPosition.x = localX;
                                contact->mPosition.y = edgeY;
                                contact->mPosition.z = edgeZ;
                                goto LAC;
                            }
                            face.z = 0.0f;
                            face.y = 0.0f;
                            contact->mDepth = depthX;
                            contact->mPosition.x = face.x;
                            contact->mPosition.y = localY;
                            contact->mPosition.z = localZ;
                            goto LAC;
                        }
                        if (!(depthZ > depthY)) {
                            face.y = 0.0f;
                            contact->mDepth = __builtin_sqrtf(depthX * depthX + depthZ * depthZ);
                            f32 edgeZ2 = face.z;
                            contact->mPosition.x = face.x;
                            contact->mPosition.y = localY;
                            contact->mPosition.z = edgeZ2;
                            goto LAC;
                        }
                    L91:;
                        face.z = 0.0f;
                        face.x = 0.0f;
                        contact->mDepth = depthY;
                        f32 faceY = face.y;
                        contact->mPosition.x = localX;
                        contactPosition = &contact->mPosition;
                        contact->mPosition.y = faceY;
                        goto L98;
                    }
                    if (depthX == depthZ) {
                        contact->mDepth = __builtin_sqrtf(depthX * depthX + depthY * depthY + depthZ * depthZ);
                        f32 cornerY = face.y;
                        f32 cornerZ = face.z;
                        contact->mPosition.x = face.x;
                        contact->mPosition.y = cornerY;
                        contact->mPosition.z = cornerZ;
                        goto LAC;
                    }
                    if (!(depthX > depthZ)) {
                        face.z = 0.0f;
                        contactPosition = &contact->mPosition;
                        contact->mDepth = __builtin_sqrtf(depthX * depthX + depthY * depthY);
                        copy<2>(contactPosition, &face);
                        goto L98;
                    }
                L9D:;
                    face.x = 0.0f;
                    face.y = 0.0f;
                    contact->mDepth = depthZ;
                    faceZ = face.z;
                    contact->mPosition.x = localX;
                    contact->mPosition.y = localY;
                    contact->mPosition.z = faceZ;
                    goto LAC;
                L98:;
                    contactPosition->z = localZ;
                LAC:;
                    face.normalize();
                    f32 inwardZ = -face.z;
                    f32 inwardY = -face.y;
                    inward.x = -face.x;
                    inward.y = inwardY;
                    inward.z = inwardZ;
                    transformVector(&contact->mNormal, &box->mRotation, &inward);
                    transformVector(&contact->mPosition, &box->mRotation, &contact->mPosition);
                    position = &contact->mPosition;
                    contact->mPosition.setAdd(*position, box->mPosition);
                }
                return true;
            }
        }
    }
    return false;
}
