#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjRockState.hpp"
#include "Collision/Collider.hpp"
#include "Collision/ContactDelegate.hpp"
#include "Collision/FloorKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Actor;
class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class FallMotion;
class FloorKindContact;
class ObjRock;
struct S_003929C4_4;
struct S_00392ACC;
struct S_00392E48;
struct S_00393164;
struct S_004C32C0;
struct S_004C33C8;
struct S_ObjRock_588;
class Shadow;

// 0xc bytes, as far as is known
struct S_003929C4_4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// Lets an actor fall into a hole: it gets smaller, faster downward and slower sideways.
// 0x14 bytes, as far as is known
class FallMotion
{
public:
    void start(u8 frames); // 00392B7C
    bool update(f32 gravity, f32 maxSpeed); // 00392CE0
    void startWaterDrop(); // 00392ACC
    bool updateWaterDrop(); // 00392C20
    void startFall(); // 00393164
    bool updateFall(); // 003929C4
    void startSinkSand(); // 00392C04
    bool updateSinkSand(); // 00392DBC

    Actor* mActor; // 0
    sead::Vector3f* mScale; // 4
    sead::Vector3f* mVelocity; // 8
    u8 mFramesLeft; // C
    bool mHasSound; // D
    bool mHasFallSound; // E
    bool mIsLarge; // F
    bool mPlaysValley; // 10
    u8 unk11[0x3];
};

// Collects the floor that getFloorKind finds.
// 0x20 bytes, as far as is known
class FloorKindContact
{
public:
    bool onContact(ContactInfo* contact); // 00437988

    ContactDelegate mDelegate; // 0
    f32 mGroundY; // 10
    f32 mHighestY; // 14
    u16 mAttribute; // 18
    bool mIsValley; // 1A
    bool mTouchesValley; // 1B
    bool mIsValleyOnly; // 1C
    u8 unk1D[0x3];
};

// 0x2c bytes, as far as is known
struct S_004C32C0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x8 bytes, as far as is known
struct S_00392ACC
{
    u8 unk0[0x4];
    f32 unk4; // 4
};

// 0xc bytes, as far as is known
struct S_00393164
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_ObjRock_588
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00392E48
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_004C33C8
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
};

// A rock or a pot that was taken out of a MassRock or MassPot: carried, thrown, broken.
// 0x5d4 bytes
class ObjRock : public CarryObject
{
public:
    SEAD_RTTI_OVERRIDE(ObjRock, CarryObject);
    ObjRock(ActorParam* param); // 004C33C8
    ~ObjRock(); // 004C3698
    virtual void calc(); // 004C2EF4 v1C
    virtual bool onLift(s32 carrierId); // 004C33A0 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 004C3250 v5C
    virtual f32 getCarrySpeedRate(); // 00583E90 v60
    void setState(ObjRockState state); // 004C2328
    void updateModel(); // 004C2554
    void updateThrown(); // 004C2650
    bool onGroundContact(ContactInfo* info); // 004C2E98
    bool onThrownContact(ContactInfo* info); // 004C32C0

    ActorModel* mRockModel; // 4F4
    ObjRockState mState; // 4F8
    u8 unk4F9[0x3];
    CollisionShape* mShape; // 4FC
    Collider mCollider; // 500
    Shadow* mShadow; // 564
    bool mIsBroken; // 568
    bool mIsFloorChecked; // 569
    u8 mFloorBelow; // 56A
    bool mIsLarge; // 56B
    bool mIsOnSand; // 56C
    u8 unk56D[0x3];
    f32 mGroundY; // 570
    f32 mHeightScale; // 574
    f32 mShapeOffsetY; // 578
    f32 mGravity; // 57C
    f32 mThrowStartY; // 580
    f32 mFloorY; // 584
    Timer mTimer; // 588
    sead::Vector3f mScale; // 594
    FallMotion mFallMotion; // 5A0
    ContactDelegate mGroundDelegate; // 5B4
    ContactDelegate mThrownDelegate; // 5C4
};

FloorKind getFloorKind(sead::Vector3f* position, bool isNear, f32* floorY, bool isValleyOnly); // 00392E48

extern s32 cActorId_ObjRock;
extern s32 cActorId_ObjRockL;
extern s32 cActorId_ObjRockSDark;
extern s32 cActorId_ObjRockLDark;
