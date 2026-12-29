#pragma once

#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CollisionShape;
class CollisionShapeCylinder;
class CollisionShapeOrientedBox;
class CollisionShapePlane;
class CollisionShapeSphere;
class ContactInfo;
struct S_0042D8F4;
struct S_0042DA98;

// 0x4 bytes, as far as is known
struct S_0042DA98
{
    f32 unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0042D8F4
{
    sead::SafeString* unk0; // 0
    s32* unk4; // 4
    s32 unk8; // 8
};

f32 calcSqDistanceToLine(sead::Vector3f* point, sead::Vector3f* start, sead::Vector3f* direction, f32* outDistance); // 0042D5B0
bool checkSpherePoint(CollisionShapeSphere* sphere, sead::Vector3f* point, ContactInfo* contact); // 0042D668
bool checkCylinderPoint(CollisionShapeCylinder* cylinder, sead::Vector3f* point, ContactInfo* contact); // 0042D784
f32 calcSqDistanceToSegment(sead::Vector3f* point, sead::Vector3f* start, sead::Vector3f* end, f32* outRate, sead::Vector3f* outDirection); // 0042D8F4
f32 calcSqDistanceOfSegments(sead::Vector3f* startA, sead::Vector3f* endA, sead::Vector3f* startB, sead::Vector3f* endB, f32* outRateA, f32* outRateB); // 0042DA98
bool checkShapes(CollisionShape* shape, CollisionShape* other, ContactInfo* contact); // 0042DD38
bool checkBoxes(CollisionShapeOrientedBox* box, CollisionShapeOrientedBox* other, ContactInfo* contact); // 0042E170
bool checkBoxPlane(CollisionShapeOrientedBox* box, CollisionShapePlane* plane, ContactInfo* contact); // 0042E2E8
