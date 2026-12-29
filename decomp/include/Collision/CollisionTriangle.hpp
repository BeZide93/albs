#pragma once

#include "Collision/KclTriangle.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CollisionModel;
class CollisionShape;
class CollisionTriangle;
class KclData;
class KclPrism;
struct S_00434F68_0;
namespace sead { class BoundBox3f; }

// 0x10 bytes, as far as is known
struct S_00434F68_0
{
    u8 unk0[0x4];
    sead::Vector3f unk4; // 4
};

// A triangle in the shape of the game's collision files: one corner, the normal, and the normals of the three edges.
// 0x68 bytes, as far as is known
class CollisionTriangle
{
public:
    CollisionTriangle(); // 004355D4
    void set(sead::Vector3f* corners, sead::Vector3f* normal); // 00434E18
    void set(KclData* data, KclPrism* prism, CollisionModel* model, sead::Vector3f* position); // 00434F68
    void setTransformed(CollisionTriangle* triangle, CollisionModel* model, sead::Vector3f* position); // 004352FC

    KclTriangle mKclTriangle; // 0
    sead::Vector3f mPosition; // 1C
    sead::Vector3f mNormal; // 28
    sead::Vector3f mEdgeNormalA; // 34
    sead::Vector3f mEdgeNormalB; // 40
    sead::Vector3f mEdgeNormalC; // 4C
    f32 mThickness; // 58
    f32 mThicknessSq; // 5C
    f32 mHeight; // 60
    u16 mAttribute; // 64
    u8 unk66[0x2];
};

// How a shape made of triangles is scaled and turned.
// 0xac bytes, as far as is known
class CollisionModel
{
public:
    void setPosition(sead::Vector3f* position); // 0043625C
    void setRotation(sead::Matrix33f* rotation); // 00435ED0
    void setScale(sead::Vector3f* scale); // 0043610C
    void transformBox(sead::BoundBox3f* box); // 00435C2C
    void updateMatrices(); // 0043627C

    CollisionShape* mShape; // 0
    sead::Vector3f mScale; // 4
    f32 mInverseMinScale; // 10
    f32 mMinScale; // 14
    sead::Matrix33f mRotation; // 18
    sead::Matrix33f mMatrix; // 3C
    sead::Matrix33f mInverseMatrix; // 60
    sead::Matrix33f mNormalMatrix; // 84
    u8 mFlags; // A8
    u8 unkA9[0x3];
};
