#include "Collision/CollisionBody.hpp"

#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CheckShapes.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/KclShape.hpp"
#include "Collision/SphereSweepQuery.hpp"
#include "Collision/SweepQuery.hpp"
#include "Collision/TouchDelegateTypes.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Collision/WallTracerSteps.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Raw.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

extern f32 sBoxFaceSigns[6];
extern s32 sBoxFaceAxes[6];
extern s32 data_00709DB0;
extern sead::Vector3f sBoxFaceNormals[6];

// Points and cylinders are never hit by a line.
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

bool checkRayBox(CollisionShapeOrientedBox* box, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length, f32 margin)
{
    sead::Vector3f hitPoint;
    sead::Vector3f halfSize;
    sead::Vector3f localDirection;
    s32 reach[3];
    sead::Vector3f faceCenter;
    s32 localStart[4];
    s32 hit[5];
    sead::Vector3f offset;
    sead::Vector3f facePoint;
    sead::Vector3f way;
    sead::Vector3f scaledDirection;
    f32 x;
    s32 axis;
    sead::Vector3f* approach;
    f32* value;
    s32 reachOnAxis;
    sead::Vector3f* speed;
    f32 distance;
    f32 faceY;
    f32 faceZ;
    f32 speedOnAxis;
    sead::Vector3f* faceOnAxis;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    s32 result;
    field<s32>(localStart, 0xC) = (s32)&box->mPosition;
    halfSize.setMul(box->mSize, 0.5f);
    field<f32>(reach, 0x0) = halfSize.x + margin;
    field<f32>(reach, 0x4) = halfSize.y + margin;
    field<f32>(reach, 0x8) = halfSize.z + margin;
    if ((data_00709DB0 & 1) == 0 && __cxa_guard_acquire((s32*)&data_00709DB0) != 0) {
        *sBoxFaceNormals = *&sead::Vector3f::ex;
        f32 minusUnitXZ = -flt((s32)data_007A9238);
        f32 minusUnitXY = -flt((s32)data_007A9234);
        sBoxFaceNormals[1].x = -sead::Vector3f::ex.x;
        sBoxFaceNormals[1].y = minusUnitXY;
        sBoxFaceNormals[1].z = minusUnitXZ;
        sBoxFaceNormals[2] = *&sead::Vector3f::ez;
        f32 minusUnitZY = -sead::Vector3f::ez.y;
        f32 minusUnitZZ = -sead::Vector3f::ez.z;
        sBoxFaceNormals[3].x = -sead::Vector3f::ez.x;
        sBoxFaceNormals[3].y = minusUnitZY;
        sBoxFaceNormals[3].z = minusUnitZZ;
        sBoxFaceNormals[4] = *&sead::Vector3f::ey;
        f32 minusUnitYY = -flt((s32)data_007A9240);
        f32 minusUnitYZ = -flt((s32)data_007A9244);
        sBoxFaceNormals[5].x = -sead::Vector3f::ey.x;
        sBoxFaceNormals[5].y = minusUnitYY;
        sBoxFaceNormals[5].z = minusUnitYZ;
    }
    f32 directionX = direction->x;
    f32 directionY = direction->y;
    f32 directionZ = direction->z;
    localDirection.x = box->mRotation.m[0][0] * directionX + box->mRotation.m[1][0] * directionY + box->mRotation.m[2][0] * directionZ;
    localDirection.y = box->mRotation.m[0][1] * directionX + box->mRotation.m[1][1] * directionY + box->mRotation.m[2][1] * directionZ;
    localDirection.z = box->mRotation.m[0][2] * directionX + box->mRotation.m[1][2] * directionY + box->mRotation.m[2][2] * directionZ;
    offset = *start;
    offset.setSub(offset, box->mPosition);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    s32 isHit = 0;
    s32 face = isHit;
    field<f32>(localStart, 0x0) = box->mRotation.m[0][0] * offsetX + box->mRotation.m[1][0] * offsetY + box->mRotation.m[2][0] * offsetZ;
    field<f32>(localStart, 0x4) = box->mRotation.m[0][1] * offsetX + box->mRotation.m[1][1] * offsetY + box->mRotation.m[2][1] * offsetZ;
    field<f32>(localStart, 0x8) = box->mRotation.m[0][2] * offsetX + box->mRotation.m[1][2] * offsetY + box->mRotation.m[2][2] * offsetZ;
    for (;;) {
        axis = sBoxFaceAxes[face];
        approach = &localDirection;
        if (axis != 0) approach = axis != 1 ? (sead::Vector3f*)&approach->z : (sead::Vector3f*)&approach->y;
        value = &sBoxFaceSigns[face];
        if (!(approach->x * *value >= 0.0f)) {
            reachOnAxis = (s32)reach;
            if (axis != 0) reachOnAxis = axis != 1 ? reachOnAxis + 8 : reachOnAxis + 4;
            value = &sBoxFaceNormals[face].x;
            faceCenter.setMul(*(sead::Vector3f*)value, field<f32>(reachOnAxis, 0x0));
            distance = 0.0f;
            faceY = faceCenter.y;
            faceZ = faceCenter.z;
            facePoint.x = faceCenter.x;
            facePoint.y = faceY;
            speed = &localDirection;
            facePoint.z = faceZ;
            if (axis != 0) speed = axis != 1 ? (sead::Vector3f*)&speed->z : (sead::Vector3f*)&speed->y;
            speedOnAxis = speed->x;
            if (!(speedOnAxis > 0.0f)) speedOnAxis = -speedOnAxis;
            if (speedOnAxis > 1.1920929e-7f) {
                value = (f32*)localStart;
                if (axis == 0) {
                    faceOnAxis = &facePoint;
                } else {
                    value = axis != 1 ? &value[2] : &value[1];
                    faceOnAxis = axis != 1 ? (sead::Vector3f*)&facePoint.z : (sead::Vector3f*)&facePoint.y;
                }
                sead::Vector3f* divisor = &localDirection;
                if (axis != 0) divisor = axis != 1 ? (sead::Vector3f*)&divisor->z : (sead::Vector3f*)&divisor->y;
                distance = (faceOnAxis->x - *value) / divisor->x;
            }
            if (!(distance < 0.0f) && !(distance > length) && !(distance > 3.40282347e38f)) {
                scaledDirection.setMul(localDirection, distance);
                way = scaledDirection;
                value = (f32*)localStart;
                hitPoint.setAdd(*(sead::Vector3f*)value, way);
                hitX = hitPoint.x;
                hitY = hitPoint.y;
                hitZ = hitPoint.z;
                field<f32>(hit, 0x0) = hitX;
                field<f32>(hit, 0x4) = hitY;
                field<f32>(hit, 0x8) = hitZ;
                for (s32 i = 0; i < 3; i++) {
                    if (i != axis) {
                        s32 hitOnAxis = (s32)hit;
                        if (i != 0) hitOnAxis = i == 1 ? hitOnAxis + 4 : hitOnAxis + 8;
                        f32 distanceOnAxis = field<f32>(hitOnAxis, 0x0);
                        value = (f32*)reach;
                        if (!(distanceOnAxis > 0.0f)) distanceOnAxis = -distanceOnAxis;
                        if (i != 0) value = i != 1 ? &value[2] : &value[1];
                        if (*value < distanceOnAxis) goto L15C;
                    }
                }
                if (!contact) {
                LFB_1:;
                    isHit = 1;
                    goto L158;
                }
            LFD:;
                contact->mPosition.x = hitX;
                f32 localY = field<f32>(hit, 0x4);
                sead::Vector3f* normal = &sBoxFaceNormals[face];
                contact->mPosition.y = localY;
                f32 localZ = field<f32>(hit, 0x8);
                isHit = 1;
                contact->mPosition.z = localZ;
                contact->mNormal.x = normal->x;
                contact->mNormal.y = normal->y;
                contact->mNormal.z = normal->z;
                contact->mDepth = 0.0f;
                f32 reachX = field<f32>(reach, 0x0);
                f32 reachY = field<f32>(reach, 0x4);
                f32 reachZ = field<f32>(reach, 0x8);
                f32 boxY = localY * (!(reachY > 0.0f) ? 0.0f : halfSize.y / reachY);
                f32 boxZ = localZ * (!(reachZ > 0.0f) ? 0.0f : halfSize.z / reachZ);
                contact->mPosition.x = hitX * (!(reachX > 0.0f) ? 0.0f : halfSize.x / reachX);
                contact->mPosition.y = boxY;
                contact->mPosition.z = boxZ;
                if (margin > 0.0f) {
                    facePoint = localDirection;
                    facePoint.setMul(facePoint, length);
                    facePoint.setAdd(facePoint, *(sead::Vector3f*)localStart);
                    f32 distanceSq = calcSqDistanceToSegment(&contact->mPosition, (sead::Vector3f*)localStart, &facePoint, NULL, NULL);
                    if (margin * margin < distanceSq) {
                        result = 0;
                        return result;
                    }
                }
                transformVector(&contact->mPosition, &box->mRotation, &contact->mPosition);
                contact->mPosition.setAdd(contact->mPosition, *(sead::Vector3f*)field<s32>(localStart, 0xC));
                value = (f32*)&box->mRotation;
                transformVector(&contact->mNormal, (sead::Matrix33f*)value, &contact->mNormal);
                goto L158;
            }
        }
    L15C:;
        face++;
        if (face < 6) continue;
    L158:;
        result = isHit;
        return result;
    }
    if (!contact) goto LFB_1;
    goto LFD;
}

bool checkRayPlane(CollisionShapePlane* plane, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length)
{
    sead::Vector3f hitPoint;
    sead::Vector3f way;
    sead::Vector3f scaledDirection;
    f32 hitX;
    f32 hitZ;
    f32 hitY;
    f32 normalX = plane->mNormal.x;
    f32 normalY = plane->mNormal.y;
    f32 normalZ = plane->mNormal.z;
    f32 distance = plane->mDistance;
    f32 slope = direction->x * normalX + direction->y * normalY + direction->z * normalZ;
    f32 steepness = slope;
    if (!(slope > 0.0f)) steepness = -steepness;
    if (steepness >= 1.1920929e-7f) {
        f32 hitDistance = (distance - (start->x * normalX + start->y * normalY + start->z * normalZ)) / slope;
        if (hitDistance < 0.0f || hitDistance > length) return false;
        scaledDirection.setMul(*direction, hitDistance);
        way = scaledDirection;
        hitPoint.setAdd(*start, way);
        hitX = hitPoint.x;
        hitY = hitPoint.y;
        hitZ = hitPoint.z;
    } else {
        hitX = start->x;
        f32 startY = start->y;
        hitZ = start->z;
        f32 height = hitX * normalX + startY * normalY + hitZ * normalZ;
        if (!(height > 0.0f)) height = -height;
        if (height - distance >= 1.1920929e-7f) return false;
        hitY = startY;
    }
    if (contact) {
        contact->mDepth = 0.0f;
        contact->mNormal = plane->mNormal;
        contact->mPosition.x = hitX;
        contact->mPosition.y = hitY;
        contact->mPosition.z = hitZ;
    }
    return true;
}

bool checkCylinders(CollisionShapeCylinder* cylinder, CollisionShapeCylinder* other, ContactInfo* contact)
{
    sead::Vector3f scaledOffset;
    sead::Vector3f toSurface;
    sead::Vector3f offset;
    sead::Vector3f scaledNormal;
    f32 x;
    offset.setSub(cylinder->mPosition, other->mPosition);
    f32 offsetX = offset.x;
    f32 offsetZ = offset.z;
    f32 axisDistance = __builtin_sqrtf(offsetX * offsetX + offsetZ * offsetZ);
    f32 radiusSum = cylinder->mRadius + other->mRadius;
    if (!(axisDistance >= radiusSum)) {
        f32 heightDistance = offset.y;
        f32 halfHeight = cylinder->mHalfHeight;
        f32 otherHalfHeight = other->mHalfHeight;
        if (!(0.0f < heightDistance)) heightDistance = -heightDistance;
        if (!(heightDistance >= halfHeight + otherHalfHeight)) {
            if (contact) {
                contact->mDepth = radiusSum - axisDistance;
                if (!(axisDistance > 0.0f)) {
                    contact->mNormal.x = 0.0f;
                    contact->mNormal.y = 0.0f;
                    contact->mNormal.z = 1.0f;
                } else {
                    offset.y = 0.0f;
                    scaledOffset.setMul(offset, 1.0f / axisDistance);
                    contact->mNormal = scaledOffset;
                }
                f32 cylinderY = cylinder->mPosition.y;
                f32 cylinderHalfHeight = cylinder->mHalfHeight;
                f32 contactY = other->mPosition.y;
                f32 boundHalfHeight = other->mHalfHeight;
                f32 otherBottom = contactY - boundHalfHeight;
                f32 otherTop = contactY + boundHalfHeight;
                if (!(cylinderY - cylinderHalfHeight < otherBottom)) {
                    contactY = !(cylinderY + cylinderHalfHeight > otherTop) ? cylinderY : cylinderY - cylinderHalfHeight + (otherTop - (cylinderY - cylinderHalfHeight)) * 0.5f;
                } else if (cylinderY + cylinderHalfHeight < otherTop) {
                    contactY = otherBottom + (cylinderY + cylinderHalfHeight - otherBottom) * 0.5f;
                }
                contact->mPosition = other->mPosition;
                scaledNormal.setMul(contact->mNormal, other->mRadius);
                toSurface = scaledNormal;
                contact->mPosition.setAdd(contact->mPosition, toSurface);
                contact->mPosition.y = contactY;
            }
            return true;
        }
    }
    return false;
}

bool checkRaySphere(CollisionShapeSphere* sphere, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length)
{
    sead::Vector3f normal;
    sead::Vector3f toCenter;
    sead::Vector3f fromStart;
    sead::Vector3f fromEnd;
    sead::Vector3f wayToEnd;
    sead::Vector3f end;
    sead::Vector3f toSphere;
    sead::Vector3f contactPoint;
    sead::Vector3f nearest;
    sead::Vector3f offset;
    sead::Vector3f way;
    sead::Vector3f scaledDirection;
    f32 x;
    toSphere.setSub(sphere->mPosition, *start);
    f32 nearestDistance = direction->x * toSphere.x + direction->y * toSphere.y + direction->z * toSphere.z;
    scaledDirection.setMul(*direction, nearestDistance);
    nearest.setAdd(*start, scaledDirection);
    offset.setSub(sphere->mPosition, nearest);
    f32 offsetX = offset.x;
    f32 offsetY = offset.y;
    f32 offsetZ = offset.z;
    f32 radius = sphere->mRadius;
    f32 distanceSq = offsetX * offsetX + offsetY * offsetY + offsetZ * offsetZ;
    if (!(radius * radius < distanceSq)) {
        contactPoint = nearest;
        if (!(nearestDistance < 0.0f)) {
            if (nearestDistance > length) {
                way.setMul(*direction, length);
                wayToEnd = way;
                end.setAdd(*start, wayToEnd);
                contactPoint = end;
                fromEnd.setSub(sphere->mPosition, contactPoint);
                f32 fromEndX = fromEnd.x;
                f32 fromEndY = fromEnd.y;
                f32 fromEndZ = fromEnd.z;
                if (radius * radius < fromEndX * fromEndX + fromEndY * fromEndY + fromEndZ * fromEndZ) return false;
            }
        } else {
            contactPoint.x = start->x;
            contactPoint.y = start->y;
            contactPoint.z = start->z;
            fromStart.setSub(sphere->mPosition, contactPoint);
            f32 fromStartX = fromStart.x;
            f32 fromStartY = fromStart.y;
            f32 fromStartZ = fromStart.z;
            if (radius * radius < fromStartX * fromStartX + fromStartY * fromStartY + fromStartZ * fromStartZ) return false;
        }
        if (contact) {
            toCenter.setSub(sphere->mPosition, contactPoint);
            contact->mPosition = contactPoint;
            if (!(distanceSq > 0.0f)) {
                contact->mNormal.x = sead::Vector3f::ey.x;
                contact->mNormal.y = flt((s32)data_007A9240);
                contact->mNormal.z = flt((s32)data_007A9244);
                contact->mDepth = 0.0f;
            } else {
                normal.setMul(toCenter, 1.0f / __builtin_sqrtf(distanceSq));
                contact->mNormal = normal;
                contact->mDepth = sphere->mRadius - __builtin_sqrtf(distanceSq);
            }
        }
        return true;
    }
    return false;
}

bool checkRayCapsule(CollisionShapeCapsule* capsule, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length)
{
    sead::Vector3f toSurface;
    sead::Vector3f end;
    sead::Vector3f scaledNormal;
    sead::Vector3f way;
    sead::Vector3f rayStart;
    sead::Vector3f scaledDirection;
    f32 axisRate;
    f32 rayRate;
    sead::Vector3f rayEnd;
    sead::Vector3f axis;
    s32 isHit;
    f32 startX = start->x;
    f32 startY = start->y;
    rayStart.z = start->z;
    rayStart.x = startX;
    rayStart.y = startY;
    scaledDirection.setMul(*direction, length);
    way = scaledDirection;
    end.setAdd(rayStart, way);
    f32 endY = end.y;
    f32 endZ = end.z;
    rayEnd.x = end.x;
    rayEnd.y = endY;
    rayEnd.z = endZ;
    f32 distanceSq = calcSqDistanceOfSegments(&capsule->mStart, &capsule->mEnd, &rayStart, &rayEnd, &axisRate, &rayRate);
    f32 radius = capsule->mRadius;
    if (radius * radius <= distanceSq) {
        isHit = 0;
    } else {
        if (contact) {
            axis.setSub(capsule->mEnd, capsule->mStart);
            axis.setMul(axis, axisRate);
            way.setMul(way, rayRate);
            contact->mNormal.setSub(axis, way);
            contact->mNormal.normalize();
            f32 depth = radius - __builtin_sqrtf(distanceSq);
            contact->mDepth = depth;
            contact->mPosition = way;
            scaledNormal.setMul(contact->mNormal, depth);
            toSurface = scaledNormal;
            contact->mPosition.setAdd(contact->mPosition, toSurface);
        }
        isHit = 1;
    }
    return isHit;
}

bool checkSegmentBoundBox(sead::Vector3f* segment, sead::BoundBox3f* box, f32* outNear, f32* outFar)
{
    sead::Vector3f direction;
    direction.setSub(*(sead::Vector3f*)((u8*)segment + 0xC), *segment);
    return checkRayBoundBox(segment, &direction, &box->mMin, &box->mMax, 0.0f, 1.0f, outNear, outFar);
}

bool checkRayBoundBox(sead::Vector3f* start, sead::Vector3f* direction, sead::Vector3f* min, sead::Vector3f* max, f32 minRate, f32 maxRate, f32* outNear, f32* outFar)
{
    f32 directionX = direction->x;
    f32 startX = start->x;
    f32 minX = min->x;
    if (!(-1.1920929e-7f <= directionX) || !(directionX <= 1.1920929e-7f)) {
        f32 inverseX = 1.0f / directionX;
        f32 nearX = (minX - startX) * inverseX;
        f32 farX = (max->x - startX) * inverseX;
        if (nearX > farX) {
            f32 swapX = nearX;
            nearX = farX;
            farX = swapX;
        }
        f32 oldMaxX = maxRate;
        f32 newMaxX = farX;
        if (minRate < nearX) minRate = nearX;
        if (oldMaxX > newMaxX) maxRate = farX;
        if (minRate > maxRate) return false;
    } else if (minX > startX || max->x < startX) {
        return false;
    }
    f32 directionY = direction->y;
    if (!(-1.1920929e-7f <= directionY) || !(directionY <= 1.1920929e-7f)) {
        f32 inverseY = 1.0f / directionY;
        f32 startY = start->y;
        f32 nearY = (min->y - startY) * inverseY;
        f32 farY = (max->y - startY) * inverseY;
        if (nearY > farY) {
            f32 swapY = nearY;
            nearY = farY;
            farY = swapY;
        }
        f32 oldMaxY = maxRate;
        f32 newMaxY = farY;
        if (minRate < nearY) minRate = nearY;
        if (oldMaxY > newMaxY) maxRate = farY;
        if (minRate > maxRate) return false;
    } else {
        f32 stillStartY = start->y;
        if (min->y > stillStartY || max->y < stillStartY) return false;
    }
    f32 directionZ = direction->z;
    if (!(-1.1920929e-7f <= directionZ) || !(directionZ <= 1.1920929e-7f)) {
        f32 inverseZ = 1.0f / directionZ;
        f32 startZ = start->z;
        f32 nearZ = (min->z - startZ) * inverseZ;
        f32 farZ = (max->z - startZ) * inverseZ;
        if (nearZ > farZ) {
            f32 swapZ = nearZ;
            nearZ = farZ;
            farZ = swapZ;
        }
        f32 oldMaxZ = maxRate;
        f32 newMaxZ = farZ;
        if (minRate < nearZ) minRate = nearZ;
        if (oldMaxZ > newMaxZ) maxRate = farZ;
        if (minRate > maxRate) return false;
    } else {
        f32 stillStartZ = start->z;
        if (min->z > stillStartZ || max->z < stillStartZ) return false;
    }
    if (outNear) *outNear = minRate;
    if (outFar) *outFar = maxRate;
    return true;
}

CollisionBody::CollisionBody()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    mKclShape = NULL;
    mModel = NULL;
    mShape = NULL;
    mLayer = 1;
    mOwnerId = 0;
    mUserData = 0;
    mTouchDelegate = NULL;
    mRoom = 0xFF;
    mListNode.mNode.mPrev = NULL;
    mListNode.mNode.mNext = NULL;
    mListNode.mBody = this;
    mListNode.mList = NULL;
    unk40 = 0;
    mIsEnabled = true;
}

CollisionBody::~CollisionBody()
{
    sead::ListImpl* list = mListNode.mList;
    if (list) {
        mListNode.mList = NULL;
        mListNode.mNode.erase();
        list->mCount--;
    }
}

bool CollisionBody::checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query, CollisionShapeSphere* sphere)
{
    s32 normal2[11];
    s32 copiedQuery[15];
    sead::Vector3f center;
    sead::Vector3f scaledNormal;
    sead::Vector3f noOffset;
    CollisionShape* shape = mShape;
    s32 isHit = 0;
    s32 isShapeHit = 0;
    if (shape && (query->mCodeMask & lsl(1, shape->mAttribute & 0x1F)) != 0) {
        f32 reach = sphere->mRadius + query->mLength;
        f32 centerX = sphere->mPosition.x;
        if (shape->mMin.x <= centerX + reach) {
            f32 centerZ = sphere->mPosition.z;
            if (shape->mMin.z <= centerZ + reach && shape->mMax.x >= centerX - reach && shape->mMax.z >= centerZ - reach) {
                f32 centerY = sphere->mPosition.y;
                if (shape->mMin.y <= centerY + reach && centerY - reach <= shape->mMax.y) {
                    ContactInfo contact;
                    bool areShapesHit = checkShapes(sphere, mShape, correction || query->mContactDelegate ? &contact : NULL);
                    if (areShapesHit) {
                        s32 hasCorrection = correction ? 1 : 0;
                        isHit = 1;
                        isShapeHit = isHit;
                        contact.mOtherId = mOwnerId;
                        contact.mAttribute = mShape->mAttribute;
                        contact.mOtherFlags = mShape->mFlags;
                        contact.mOtherUserData = mUserData;
                        ContactDelegate* contactDelegate = query->mContactDelegate;
                        if (contactDelegate && !contactDelegate->invoke(&contact)) {
                            isHit = 0;
                        } else if (hasCorrection != 0) {
                            scaledNormal.setMul(contact.mNormal, contact.mDepth);
                            copy<3>(copiedQuery, &scaledNormal);
                            correction->merge((sead::Vector3f*)copiedQuery);
                        }
                    }
                }
            }
        }
    }
    KclShape* kclShape = mKclShape;
    if (kclShape && (!query->mUsesCachedPolygons || kclShape->mPolygonCache[0] != 0)) {
        f32 kclReach = sphere->mRadius + query->mLength;
        f32 kclCenterX = sphere->mPosition.x;
        if (kclShape->mMin.x <= kclCenterX + kclReach) {
            f32 kclCenterZ = sphere->mPosition.z;
            if (kclCenterZ + kclReach >= kclShape->mMin.z && kclShape->mMax.x >= kclCenterX - kclReach && kclCenterZ - kclReach <= kclShape->mMax.z) {
                f32 kclCenterY = sphere->mPosition.y;
                if (kclShape->mMin.y <= kclCenterY + kclReach && kclCenterY - kclReach <= kclShape->mMax.y) {
                    field<s16>(normal2, 0x10) = -1;
                    field<s32>(normal2, 0x0) = 0;
                    field<s32>(normal2, 0x4) = 0;
                    field<s32>(normal2, 0x8) = 0;
                    field<s32>(normal2, 0xC) = 0;
                    field<s32>(normal2, 0x14) = 0xFF;
                    field<s32>(normal2, 0x18) = 0;
                    field<s32>(normal2, 0x1C) = 0;
                    field<s32>(normal2, 0x20) = 0;
                    field<f32>(normal2, 0x24) = 0.0f;
                    field<u8>(normal2, 0x28) = 0;
                    field<u8>(normal2, 0x29) = 1;
                    memcpy(copiedQuery, normal2, 0x2A);
                    field<f32>(copiedQuery, 0x2C) = 0.0f;
                    noOffset = *&sead::Vector3f::zero;
                    memcpy(copiedQuery, query, 0x3C);
                    copy<3>(&center, &sphere->mPosition);
                    center.setSub(center, *(sead::Vector3f*)((s32)copiedQuery + 0x30));
                    field<s32>(copiedQuery, 0x1C) = (s32)&center;
                    KclShape* kclShape2 = mKclShape;
                    isHit = kclShape2->checkSphere(correction, (SphereSweepQuery*)copiedQuery);
                    if (isHit != 0) goto LDB;
                }
            }
        }
    }
    if (isShapeHit == 0) return isHit;
LDB:;
    TouchDelegate* touchDelegate = mTouchDelegate;
    if (touchDelegate) touchDelegate->invoke(&query->mOwnerId, true);
    return isHit;
}

sead::Vector3f* CollisionBody::getKclPosition()
{
    return &mKclShape->mPosition;
}

bool CollisionBody::hasModel()
{
    s32 kclShape = (s32)mKclShape;
    if (kclShape != 0) kclShape = 1;
    return kclShape;
}

// The room that the body takes up in the world.
sead::BoundBox3f* CollisionBody::getBounds()
{
    KclShape* kclShape = mKclShape;
    return !kclShape ? (sead::BoundBox3f*)&mShape->mMin : (sead::BoundBox3f*)&kclShape->mMin;
}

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
