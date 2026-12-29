#pragma once

#include "Collision/CollisionCell.hpp"
#include "Collision/CollisionMgrCheckLists.hpp"
#include "Math/Vector.hpp"
#include "Resource/KclResourceFactory.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class Collider;
class CollisionBody;
class CollisionMgr;
class CollisionShape;
class CollisionShapeDelegate;
class CollisionTriangle;
class HitQuery;
class KclPolygonDelegate;
class MapRooms;
class SphereSweepQuery;
class SweepQuery;
namespace sead { class BoundBox3f; }
namespace sead { class Heap; }

// All colliders, by room and layer, and the checks against them.
// 0xbfa8 bytes, as far as is known
class CollisionMgr
{
public:
    CollisionMgr(); // 004AB348
    bool checkHitInRoom(HitQuery* query, s32 layerMask); // 004A8F40
    bool checkHit(HitQuery* query, s32 layerMask); // 004A9640
    void addCollider(Collider* collider, u8 layer); // 004A8BFC
    void removeCollider(Collider* collider); // 004A9120
    void addStaticBody(CollisionBody* body, s32 layer); // 004A879C
    void addBody(CollisionBody* body, s32 layer); // 004A7F00
    void removeBody(CollisionBody* body); // 004A8304
    bool checkLine(SweepQuery* query, s32 layerMask); // 004A8030
    bool checkSphereInSteps(SphereSweepQuery* query, s32 layerMask, f32 minRate, f32 maxRate); // 004A9F98
    void cachePolygonsNear(SphereSweepQuery* query, s32 layerMask, s32 a3); // 004AACA0
    void cachePolygons(SweepQuery* queries, s32 queryNum, void* sphere, s32 layerMask, s32 a5); // 004AA9FC
    void addBodyFirst(CollisionBody* body, s32 layer); // 004A9510
    bool checkSphere(SphereSweepQuery* query, s32 layerMask, f32 minRate, f32 maxRate); // 004A7620
    void collectCells(sead::Vector3f* position, sead::PtrArrayImpl* out, s32 layer); // 004A8930
    void cachePolygons(SweepQuery* query, s32 a2, CollisionShape* shape, s32 layerMask, s32 a5); // 004A8334
    void cachePolygonsForSweep(SphereSweepQuery* query, s32 layerMask, s32 a3); // 004A8564
    static void createInstance(sead::Heap* heap); // 004A90B8
    void addGlobalCollider(Collider* collider, u8 layer); // 004A9948
    bool checkHitInRoomInSteps(HitQuery* query, s32 layerMask); // 004A9BDC
    bool getCheckedTriangle(CollisionTriangle* out, s32 a2, s32 a3); // 004A9B88
    void addRoom(MapRooms* rooms); // 004A8610
    void enterStage(MapRooms* rooms); // 004A872C
    void visitBodyPolygons(CollisionBody* body, sead::Vector3f* center, KclPolygonDelegate* delegate, f32 radius, f32 reach, s32 attributeMask, bool isCacheUsed); // 004A9178
    void collectCells(sead::Vector3f* start, sead::Vector3f* end, sead::PtrArrayImpl* out, s32 layer); // 004A97F8
    bool checkLists(CollisionLists* lists, sead::BoundBox3f* correction, s32 layer, HitQuery* query); // 004A99FC
    bool checkGlobalList(sead::BoundBox3f* correction, s32 layer, HitQuery* query); // 004A9ADC
    void visitPolygons(sead::Vector3f* center, KclPolygonDelegate* delegate, s32 attributeMask, f32 radius, f32 reach, s32 layerMask, bool isCacheUsed); // 004AAD4C
    s32 getCellIndex(sead::Vector3f* position, s32 room); // 00581A18
    void visitShapes(sead::Vector3f* center, CollisionShapeDelegate* delegate, s32 attributeMask, f32 radius, f32 a5, s32 layerMask); // 004AAF44

    u8 unk0[0x10];
    CollisionLists mGlobalLists; // 10
    CollisionCell mCells[676]; // 11C
    sead::ListImpl mActiveLists; // BF3C
    s32 mActiveListsOffset; // BF48
    bool mIsCheckStopped; // BF4C
    u8 unkBF4D[0x3];
    KclResourceFactory mKclResourceFactory; // BF50
    u8 unkBF9C[0xc];
};

// Is called with each shape that CollisionMgr::visitShapes finds.
// 0xc bytes, as far as is known
class CollisionShapeDelegate
{
public:
    s32* unk0; // 0
    void* mOwner; // 4
    u8 unk8[0x4];
};
