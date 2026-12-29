#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

class CollisionShapeCapsule;
class CollisionShapeOrientedBox;
class CollisionShapePlane;
class CollisionShapeSphere;
class ContactInfo;
struct S_0042A260;

// 0x88 bytes, as far as is known
struct S_0042A260
{
    s32 unk0; // 0
    sead::Vector3f unk4; // 4
    sead::Vector3f unk10; // 10
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    u16 unk28; // 28
    u8 unk2A[0x2];
    s32 unk2C; // 2C
    u8 unk30; // 30
    u8 unk31[0x3];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
    s32 unk4C; // 4C
    s32 unk50; // 50
    u16 unk54; // 54
    u8 unk56[0x2];
    sead::Matrix34f unk58; // 58
};

bool checkSphereBox(CollisionShapeSphere* sphere, CollisionShapeOrientedBox* box, ContactInfo* contact); // 0042A260
bool checkCapsuleBox(CollisionShapeCapsule* capsule, CollisionShapeOrientedBox* box, ContactInfo* contact); // 0042A9F0
bool checkSpherePlane(CollisionShapeSphere* sphere, CollisionShapePlane* plane, ContactInfo* contact); // 0042AD18
bool checkCapsulePlane(CollisionShapeCapsule* capsule, CollisionShapePlane* plane, ContactInfo* contact); // 0042ADDC
