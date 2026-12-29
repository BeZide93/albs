#include "Collision/ShapeMaterial.hpp"

#include "Collision/CollisionShape.hpp"
#include "Types.hpp"

s32 getShapeMaterial(CollisionShape* shape)
{
    if (shape) shape = (CollisionShape*)((u32)(shape->mAttribute & 0x7E0) >> 5);
    return (s32)shape;
}

f32 getGroundVelocityY()
{
    return -0.00001f;
}
