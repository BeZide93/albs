#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CollisionShapeCapsule;
class CollisionShapeCylinder;
class CollisionShapeOrientedBox;
class CollisionShapeSphere;
class ContactInfo;

bool checkSphereCylinder(CollisionShapeSphere* sphere, CollisionShapeCylinder* cylinder, ContactInfo* contact); // 0042C2DC
bool checkCapsuleCylinder(CollisionShapeCapsule* capsule, CollisionShapeCylinder* cylinder, ContactInfo* contact); // 0042C7B8
bool checkBoxPoint(CollisionShapeOrientedBox* box, sead::Vector3f* point, ContactInfo* contact, f32 margin); // 0042CBE4
