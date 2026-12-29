#pragma once

#include "Collision/CollisionModelTransform.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class ClipPlane;
class ClipTriangle;
class DynamicMesh;
class DynamicMeshTexCoords;
class DynamicMeshTriangle;
struct S_00100118;
struct S_00570D00__0;
struct S_00570D00__18;
struct S_00570D00__C;

// A triangle with its corners, for cutting off what lies outside of a few planes.
// 0x148 bytes, as far as is known
class ClipTriangle
{
public:
    s32 clip(DynamicMesh* outMesh, ClipPlane* planes, s32 planeNum, f32 minEdgeLengthSq, bool hasTexCoords); // 00570D00

    CollisionTriangle mTriangle; // 0
    sead::Vector3f mCorners[3]; // 68
    sead::Vector2f mCornerPoints[3]; // 8C
    s32 unkA4; // A4
    s32 unkA8; // A8
    S_00100118* unkAC; // AC
    S_00436438 unkB0[2]; // B0
};

// 0x24 bytes, as far as is known
class DynamicMesh
{
public:
    void set(DynamicMeshTriangle* triangles, DynamicMeshTriangle* normals, DynamicMeshTexCoords* texCoords, s32 numMax, s32 num); // 00432EC0
    void keepFacing(sead::Vector3f* direction, s32 first, f32 tolerance); // 004324A4
    void smoothNormals(f32 maxDistanceSq); // 0043285C
    void translate(sead::Vector3f* offset); // 00432DF0

    s32 mTriangleNum; // 0
    s32 mTriangleNumMax; // 4
    DynamicMeshTriangle* mTriangles; // 8
    s32 mNormalNum; // C
    s32 mNormalNumMax; // 10
    DynamicMeshTriangle* mNormals; // 14
    s32 mTexCoordNum; // 18
    s32 mTexCoordNumMax; // 1C
    DynamicMeshTexCoords* mTexCoords; // 20
};

// 0x4 bytes, as far as is known
struct S_00570D00__C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00570D00__0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00570D00__18
{
    u8 unk0[0x4];
};
