#pragma once

#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class CollisionBody;
class CollisionLine;
class CollisionModel;
class CollisionShape;
class CollisionShapeCapsule;
class CollisionShapeCylinder;
class CollisionShapeOrientedBox;
class CollisionShapePlane;
class CollisionShapeSphere;
class ContactInfo;
class KclShape;
struct S_00589A58_10;
class SphereSweepQuery;
class SweepQuery;
class TouchDelegate;
namespace sead { class BoundBox3f; }

// 0x4 bytes, as far as is known
struct S_00589A58_10
{
    u8 unk0[0x4];
};

// Something solid: ground and walls from a file (mKclShape) or a simple shape (mShape).
// 0x48 bytes
class CollisionBody : public sead::IDisposer
{
public:
    CollisionBody(); // 004EDC9C
    ~CollisionBody(); // 004EDD04
    virtual bool checkSphere(sead::BoundBox3f* correction, SphereSweepQuery* query, CollisionShapeSphere* sphere); // 005896AC v08
    virtual bool checkLine(sead::BoundBox3f* correction, SweepQuery* query); // 00589A8C v0C
    void update(); // 004ED9C8
    void setOwner(s32* actorId); // 004EDAD0
    bool hasModel(); // 00589A64
    void loadModel(const sead::SafeString& path); // 004EDB28
    void checkKclSweep(SweepQuery* queries, s32 queryNum, CollisionShape* range, s32 a4); // 004ED9F4
    void setKclPosition(sead::Vector3f* position); // 004EDAB0
    void setKclUserIndex(u16 index); // 004EDB1C
    void loadKcl(const sead::SafeString& path); // 004EDC5C
    sead::BoundBox3f* getBounds(); // 00589A74
    sead::Vector3f* getKclPosition(); // 00589A58

    KclShape* mKclShape; // 10
    CollisionModel* mModel; // 14
    CollisionShape* mShape; // 18
    s32 mLayer; // 1C
    s32 mOwnerId; // 20
    u16 mUserData; // 24
    u8 unk26[0x2];
    TouchDelegate* mTouchDelegate; // 28
    s16 mRoom; // 2C
    u8 unk2E[0x2];
    CollisionBodyListNode mListNode; // 30
    s32 unk40; // 40
    bool mIsEnabled; // 44
    u8 unk45[0x3];
};

// 0x1c bytes, as far as is known
class CollisionLine
{
public:
    virtual void vf00();
    sead::Vector3f mStart; // 4
    sead::Vector3f mEnd; // 10
};

bool checkLineShape(CollisionLine* line, CollisionShape* shape, ContactInfo* contact); // 0042AFC4
bool checkRayBox(CollisionShapeOrientedBox* box, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length, f32 margin); // 0042BD5C
bool checkRayPlane(CollisionShapePlane* plane, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length); // 0042CF00
bool checkCylinders(CollisionShapeCylinder* cylinder, CollisionShapeCylinder* other, ContactInfo* contact); // 0042D064
bool checkRaySphere(CollisionShapeSphere* sphere, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length); // 0042D218
bool checkRayCapsule(CollisionShapeCapsule* capsule, sead::Vector3f* start, sead::Vector3f* direction, ContactInfo* contact, f32 length); // 0042D464
bool checkSegmentBoundBox(sead::Vector3f* segment, sead::BoundBox3f* box, f32* outNear, f32* outFar); // 0049EE84
bool checkRayBoundBox(sead::Vector3f* start, sead::Vector3f* direction, sead::Vector3f* min, sead::Vector3f* max, f32 minRate, f32 maxRate, f32* outNear, f32* outFar); // 0049F090
