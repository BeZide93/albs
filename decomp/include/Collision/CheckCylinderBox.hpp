#pragma once


class CollisionShapeCapsule;
class CollisionShapeCylinder;
class CollisionShapeOrientedBox;
class CollisionShapePlane;
class CollisionShapeSphere;
class ContactInfo;

bool checkCylinderBox(CollisionShapeCylinder* cylinder, CollisionShapeOrientedBox* box, ContactInfo* contact); // 0042B128
bool checkSpheres(CollisionShapeSphere* sphere, CollisionShapeSphere* other, ContactInfo* contact); // 0042B5DC
bool checkCylinderPlane(CollisionShapeCylinder* cylinder, CollisionShapePlane* plane, ContactInfo* contact); // 0042B834
bool checkSphereCapsule(CollisionShapeSphere* sphere, CollisionShapeCapsule* capsule, ContactInfo* contact); // 0042B9C8
bool checkCapsules(CollisionShapeCapsule* capsule, CollisionShapeCapsule* other, ContactInfo* contact); // 0042BB2C
