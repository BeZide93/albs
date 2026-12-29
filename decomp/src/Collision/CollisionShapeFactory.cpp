#include "Collision/CollisionShapeFactory.hpp"

#include "Collision/CollisionShape.hpp"
#include "Collision/CollisionShapeCapsule.hpp"
#include "Collision/CollisionShapeCylinder.hpp"
#include "Collision/CollisionShapeOrientedBox.hpp"
#include "Collision/CollisionShapePlane.hpp"
#include "Collision/CollisionShapePoint.hpp"
#include "Collision/CollisionShapeSphere.hpp"
#include "Collision/CollisionShapeType.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

CollisionShape* createCollisionShape(s32* kind)
{
    switch (*kind) {
    case cCollisionShapeType_Point: return new CollisionShapePoint();
    case cCollisionShapeType_Plane: return new CollisionShapePlane();
    case cCollisionShapeType_Sphere: return new CollisionShapeSphere();
    case cCollisionShapeType_Cylinder: return new CollisionShapeCylinder();
    case cCollisionShapeType_Box: return new CollisionShapeOrientedBox();
    case cCollisionShapeType_Capsule: return new CollisionShapeCapsule();
    default: return NULL;
    }
}
