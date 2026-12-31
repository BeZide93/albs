#pragma once

#include "Library/OffsetListConstruct.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class KclData;
class KclPolygonDelegate;
class KclPrism;
class KclResource;
class SphereSweepQuery;
class SweepQuery;
namespace sead { class BoundBox3f; }

// The triangles of a KCL file, for things that don't turn or grow.
// 0x4a4 bytes
class KclShape
{
public:
    SEAD_RTTI_BASE(KclShape);
    KclShape(); // 0043227C
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual void updateBounds(); // 004302B8 v10
    virtual bool checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query); // 0042E4CC v14
    virtual bool checkLine(sead::BoundBox3f* correction, SweepQuery* query); // 00431F44 v18
    void visitPolygonsAt(sead::Vector3f* position, s32 codeMask, KclPolygonDelegate* delegate); // 0042E990
    void visitPolygonsInBox(sead::Vector3f* min, sead::Vector3f* max, s32 codeMask, KclPolygonDelegate* delegate); // 0042EFB0
    void checkLineTriangle(KclShape* shape); // 0043033C
    void checkSphereTriangle(KclShape* shape); // 0068156C
    void checkSphereTriangleNoSides(KclShape* shape); // 00681D10
    void setResource(KclResource* resource); // 00431F28
    bool cachePolygons(SphereSweepQuery* queries, s32 queryNum); // 0042E7F4
    bool visitCachedPolygons(KclPolygonDelegate* delegate, s32 codeMask); // 0042E8C8
    void visitCell(s32 cells, s32 offset, KclPolygonDelegate* delegate); // 004317D4
    void visitCellPartly(s32 cells, s32 offset, KclPolygonDelegate* delegate, s32 minX, s32 minY, s32 minZ, s32 maxX, s32 maxY, s32 maxZ); // 0043081C
    f32 getSphereRadius(); // 005706B0

    sead::Vector3f mPosition; // 4
    sead::Vector3f mPrevPosition; // 10
    sead::Vector3f mLastPosition; // 1C
    u16 mAttribute; // 28
    u8 unk2A[0x2];
    s32 mFlags; // 2C
    bool mIsPlaced; // 30
    u8 unk31[0x3];
    sead::Vector3f mMin; // 34
    sead::Vector3f mMax; // 40
    s32 unk4C; // 4C
    s32 unk50; // 50
    u16 mType; // 54
    u8 unk56[0x2];
    KclResource* mResource; // 58
    KclData* mData; // 5C
    s32 unk60; // 60
    u16 mAttributeOverride; // 64
    u8 unk66[0x2];
    s32 mOwnerId; // 68
    u16 mUserIndex; // 6C
    u8 unk6E[0x2];
    KclPrism* mPrism; // 70
    u16* mPrismList; // 74
    sead::OffsetListHead mVisitedPrisms; // 78
    u16 mPolygonCache[512]; // 88
    u16* mPolygonCacheEnd; // 488
    u16* mPolygonCacheList; // 48C
    sead::Vector3f mSweepCenter; // 490
    f32 mSweepRadius; // 49C
    bool mHasSeveralSweeps; // 4A0
    u8 unk4A1[0x3];
};
