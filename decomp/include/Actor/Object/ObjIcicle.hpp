#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MassHammerStop.hpp"
#include "Actor/Object/ObjIcicleDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjIcicle;
struct S_001920E4;
struct S_00511EC0;
struct S_00512030;
struct S_005120FC;
struct S_005127AC;
struct S_ObjIcicle_4A4;
class Shadow;
class SphereSweepQuery;
namespace sead { class Heap; }

// 0xc bytes, as far as is known
struct S_001920E4
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_00512030
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x3c bytes, as far as is known
struct S_00511EC0
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    sead::Vector3f* unk1C; // 1C
    sead::Vector3f* unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    f32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
    s32 unk38; // 38
};

// 0x2c bytes, as far as is known
struct S_005120FC
{
    u8 unk0[0x10];
    sead::SafeString* unk10; // 10
    f32 unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x6];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_ObjIcicle_4A4
{
    u8 unk0[0x4];
};

// 0x48 bytes, as far as is known
struct S_005127AC
{
    u8 unk0[0x10];
    sead::SafeString* unk10; // 10
    sead::Heap* unk14; // 14
    s32 unk18; // 18
    u8 unk1C[0x28];
    f32 unk44; // 44
};

// The block of ice that the ice rod drops; it breaks on the ground and leaves a floor of ice on lava and water.
// 0x550 bytes
class ObjIcicle : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjIcicle, Actor);
    ObjIcicle(ActorParam* param); // 005127AC
    ~ObjIcicle(); // 00512B50
    virtual void calc(); // 005122E8 v1C
    void updateCollision(); // 00511A40
    void updatePosition(); // 00511CC0
    void checkCorners(SphereSweepQuery* query, sead::Vector3f* start, sead::Vector3f* end); // 00511EC0
    bool onMoveContact(ContactInfo* contact); // 005120FC
    bool onAttackContact(ContactInfo* contact); // 005126B0
    bool onHit(ContactInfo* contact); // 005126B8
    static s32 create(s32 ownerId, sead::Vector3f* position, s32 isLv2, f32 scaleX, f32 scaleZ, f32 scaleY); // 00512030
    void shatter(bool hasEffect); // 0051228C
    void drop(s32 delay); // 005126F8
    void setShadowLinkAttack(); // 00511A18

    ActorModel* mModel; // 40C
    CollisionShape* mShape; // 410
    Collider mCollider; // 414
    bool mIsLv2; // 478
    bool mIsFalling; // 479
    bool mHasHit; // 47A
    bool mHitsWater; // 47B
    bool mHitsLava; // 47C
    u8 unk47D[0x3];
    sead::Vector3f mHitPosition; // 480
    FallMotion mFallMotion; // 48C
    f32 mDropStartY; // 4A0
    s32 mFrames; // 4A4
    s32 mDropDelay; // 4A8
    f32 mFloorSize; // 4AC
    bool mLeavesFloatingIce; // 4B0
    u8 unk4B1[0x7];
    Shadow* mShadow; // 4B8
    u8 mLayer; // 4BC
    bool mIsDropping; // 4BD
    bool mIsWaitingToDrop; // 4BE
    u8 unk4BF[0x1];
    sead::Vector3f mSize; // 4C0
    sead::Vector3f mScale; // 4CC
    ObjIcicleDelegate mHitDelegate; // 4D8
    ObjIcicleDelegate mAttackDelegate; // 4E8
    ObjIcicleDelegate mMoveDelegate; // 4F8
    HitInfo mHitInfo; // 508
};
