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
