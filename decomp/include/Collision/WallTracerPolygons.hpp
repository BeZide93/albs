#pragma once

#include "Collision/CollisionTriangle.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Collision/WallStepState.hpp"
#include "Collision/WallTracerCompare.hpp"
#include "Library/OffsetListConstruct.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class ActorProfile;
class CollisionShape;
class DynamicMeshModel;
class KclShape;
struct S_001E98DC_0;
struct S_001E98DC_0_0;
struct S_001E98DC_0_8;
struct S_001E98DC_3BB0;
struct S_001E98DC_3BB0_8;
struct S_001E98DC_4;
struct S_001E98DC_4_0;
struct S_001E98DC_4_8;
struct S_001E9E40_3BB0;
struct S_001E9E40_3BB0_8;
struct S_001E9E40__;
struct S_001FE834_0;
struct S_001FE928_C;
struct S_001FE928_C_14;
struct S_001FE944_0;
struct S_001FE944_10;
struct S_001FE944_10_14;
struct S_001FE944_14;
struct S_001FE944_14_14;
class WallPolygon;
class WallStep;
class WallStepResult;
class WallTraceArg;
class WallTracer;
class WallTracerWork;
class WallTurn;
class WallTurnArray;
namespace sead { class Ray3f; }

// 0xc bytes, as far as is known
class WallTurnArray
{
public:
    s32 mNum; // 0
    s32 mMax; // 4
    WallTurn* mTurns; // 8
};

// 0x4 bytes, as far as is known
struct S_001E98DC_3BB0_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E98DC_4_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E98DC_4_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E98DC_0_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E98DC_0_0
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001E9E40_3BB0_8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_001E9E40__
{
    ActorProfile* unk0; // 0
};

// 0x18 bytes, as far as is known
class sead::Ray3f
{
public:
    sead::Vector3f mPos; // 0
    sead::Vector3f mDir; // C
};

// A triangle near the wall that a WallTracer walks along; the search takes it out of the lists once it has been there.
// 0x80 bytes, as far as is known
class WallPolygon
{
public:
    s32 mOwnerId; // 0
    s32 mLayer; // 4
    CollisionTriangle mTriangle; // 8
    sead::ListNode mSideNode; // 70
    sead::ListNode mUpNode; // 78
};

// 0x10 bytes, as far as is known
struct S_001FE834_0
{
    u8 unk0[0xc];
    s32 unkC; // C
};

// 0x14 bytes, as far as is known
struct S_001FE928_C_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_001FE944_14
{
    u8 unk0[0x14];
    S_001FE944_14_14* unk14; // 14
};

// 0x18 bytes, as far as is known
struct S_001FE944_10
{
    u8 unk0[0x14];
    S_001FE944_10_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_001FE944_10_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x8 bytes, as far as is known
struct S_001FE944_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// A part of a step on one polygon: how far it went and the normal there.
// 0x10 bytes, as far as is known
class WallTurn
{
public:
    f32 mLength; // 0
    sead::Vector3f mNormal; // 4
};

// 0xc bytes, as far as is known
struct S_001E98DC_3BB0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_001E98DC_3BB0_8* unk8; // 8
};

// 0x10 bytes, as far as is known
struct S_001E98DC_4
{
    S_001E98DC_4_0* unk0; // 0
    s32 unk4; // 4
    S_001E98DC_4_8* unk8; // 8
    ActorProfile* unkC; // C
};

// 0x10 bytes, as far as is known
struct S_001E98DC_0
{
    S_001E98DC_0_0* unk0; // 0
    s32 unk4; // 4
    S_001E98DC_0_8* unk8; // 8
    ActorProfile* unkC; // C
};

// 0xc bytes, as far as is known
struct S_001E9E40_3BB0
{
    s32 unk0; // 0
    u8 unk4[0x4];
    S_001E9E40_3BB0_8* unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_001FE928_C
{
    u8 unk0[0x14];
    S_001FE928_C_14* unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_001FE944_14_14
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x4];
    f32 unk10; // 10
    u8 unk14[0x12];
    u8 unk26; // 26
    u8 unk27[0x1];
};

// The third row of mAxes is the normal of the wall; mResult is 0 when there is no wall.
// 0x3dc8 bytes, as far as is known
class WallTracer
{
public:
    WallTracer(); // 001FE6C8
    void turnModelOver(DynamicMeshModel* model); // 001E97D8
    bool getSideNormal(sead::Vector3f* outNormal, bool isKnown, f32 distance); // 001E9098
    void clearActor(); // 001FE4C0
    void trace(WallTraceArg* arg); // 001EA96C
    void addShapePolygons(CollisionShape* shape, s32* ownerId); // 001E9E40
    WallPolygon* findHitPolygon(f32* outDistance, sead::OffsetListHead* polygons, sead::Ray3f* ray, f32 length); // 001EA738
    void addKclPolygon(KclShape* shape, s32 a2, s32 a3); // 001E98DC
    void startStepLeft(WallStepResult* result, WallStep* step); // 0063ADF4
    WallStepState stepLeftAnyHeight(WallStepResult* result, WallStep* step); // 0064B4A0
    WallStepState stepRightAnyHeight(WallStepResult* result, WallStep* step); // 00649E18
    WallStepState stepRight(WallStepResult* result, WallStep* step); // 0064CB28
    WallStepState stepLeft(WallStepResult* result, WallStep* step); // 0064E9F4
    WallStepState stepUp(WallStepResult* result, WallStep* step); // 00650A24
    f32 traceLeftFirst(bool isRetry, bool hasModel, f32 leftWidth, f32 rightWidth); // 0063AEA8
    f32 traceRightFirst(bool isRetry, bool hasModel, f32 rightWidth, f32 leftWidth); // 0064268C

    WallTracerWork* mWork; // 0
    sead::PtrArray<WallPolygon>* mOtherPolygons; // 4
    sead::OffsetListHead mSidePolygons; // 8
    sead::OffsetListHead mUpPolygons; // 18
    WallPolygon* mPolygon; // 28
    WallPolygon* mTopPolygon; // 2C
    sead::Vector3f mTracePosition; // 30
    sead::Vector3f mTopPosition; // 3C
    sead::Matrix33f mTraceAxes; // 48
    f32 mWidth; // 6C
    f32 mHeight; // 70
    f32 mRestTolerance; // 74
    f32 mMovedLength; // 78
    sead::BoundBox3f mRange; // 7C
    sead::Vector3f mRangeCenter; // 94
    f32 mRangeRadius; // A0
    s32 mSegmentNum; // A4
    s32 mSegmentMax; // A8
    FrescoSegment* mSegments; // AC
    FrescoSegment mSegmentBuffer[48]; // B0
    s32 mTopSegmentNum; // 1DF0
    s32 mTopSegmentMax; // 1DF4
    FrescoSegment* mTopSegments; // 1DF8
    FrescoSegment mTopSegmentBuffer[48]; // 1DFC
    s32 mTraceActorId; // 3B3C
    sead::Vector3f mPosition; // 3B40
    sead::Matrix33f mAxes; // 3B4C
    sead::Vector3f mSideEnds[2]; // 3B70
    sead::Vector3f mSideNormals[2]; // 3B88
    u8 unk3BA0[0x4];
    s32 mActorId; // 3BA4
    s32 mPolygonIndex; // 3BA8
    u16 mAttribute; // 3BAC
    u8 mResult; // 3BAE
    u8 unk3BAF[0x1];
    sead::PtrArrayImpl* mIgnoredActors; // 3BB0
    sead::PtrArrayImpl mUnusedPolygons; // 3BB4
    void* mUnusedPolygonBuffer[128]; // 3BC0
    bool mIsMovingRight; // 3DC0
    u8 unk3DC1[0x1];
    bool mHasHeightOffset; // 3DC2
    bool mIgnoresObstacles; // 3DC3
    bool mIsWallUnknown; // 3DC4
    u8 unk3DC5[0x3];
};
