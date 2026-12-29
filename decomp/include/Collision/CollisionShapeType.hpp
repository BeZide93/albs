#pragma once

#include "Types.hpp"

enum CollisionShapeType : u16
{
    cCollisionShapeType_Point = 1,
    cCollisionShapeType_Plane = 5,
    cCollisionShapeType_Sphere = 6,
    cCollisionShapeType_Cylinder = 7,
    cCollisionShapeType_Box = 8,
    cCollisionShapeType_Capsule = 9,
};
