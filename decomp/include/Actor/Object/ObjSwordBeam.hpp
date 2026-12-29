#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjSwordBeamDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ContactInfo;
class ObjSwordBeam;
struct S_001DA3E0;
struct S_001DA438;
struct S_001DA438_;
struct S_001DA438_18;
struct S_001DAEEC_34;

// 0x2d8 bytes, as far as is known
struct S_001DA3E0
{
    u8 unk0[0x2d7];
    u8 unk2D7; // 2D7
};

// 0x24 bytes, as far as is known
struct S_001DA438_
{
    u8 unk0[0x8];
    f32 unk8; // 8
    u8 unkC[0x14];
    u16 unk20; // 20
    u8 unk22[0x2];
};

// 0x1c bytes, as far as is known
struct S_001DA438
{
    u8 unk0[0x18];
    S_001DA438_18* unk18; // 18
};

// 0x4c bytes, as far as is known
struct S_001DA438_18
{
    u8 unk0[0x34];
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    f32 unk40; // 40
    f32 unk44; // 44
    f32 unk48; // 48
};

// 0x1c bytes, as far as is known
struct S_001DAEEC_34
{
    u8 unk0[0x1a];
    u16 unk1A; // 1A
};

// The beam a sword sends out at full health.
// 0x528 bytes
class ObjSwordBeam : public Actor
{
public:
    SEAD_RTTI_OVERRIDE(ObjSwordBeam, Actor);
    ObjSwordBeam(ActorParam* param); // 001DB26C
    ~ObjSwordBeam(); // 001DB4B8
    virtual void calc(); // 001DAC68 v1C
    virtual bool onWallContact(ContactInfo* contact, s32 a2, s32 a3); // 001DA438 v4C
    virtual f32* getMatrix(); // v50
    virtual sead::Vector3f* getScale(); // v54
    virtual bool onHit(ContactInfo* contact); // 001DAEEC v58
    void updateMatrix(); // 001DA26C
    void getTipPosition(sead::Vector3f* out, sead::Vector3f* position, bool isReversed); // 001DA348
    bool checkWall(bool isFirst); // 001DA898
    bool isInFront(sead::Vector3f* position); // 0052E058
    void becomeEnemyAttack(); // 001DA1F0
    bool onDisappear(); // 001DB220
    bool filterHit(ContactInfo* contact); // 001DA3E0

    Timer mTimer; // 40C
    sead::Vector3f mScale; // 418
    sead::Vector3f mCenter; // 424
    sead::Vector3f mTipPosition; // 430
    f32 mHeight; // 43C
    CollisionShape* mShape; // 440
    Collider mCollider; // 444
    sead::Matrix34f mMatrix; // 4A8
    ObjSwordBeamDelegate mColliderDelegate; // 4D8
    ObjSwordBeamDelegate mWallDelegate; // 4E8
    ObjSwordBeamDelegate mHitDelegate; // 4F8
    ObjSwordBeamDelegate mHitFilterDelegate; // 508
    u16 mLayerMask; // 518
    bool mHasHitWall; // 51A
    bool mHasVariation; // 51B
    sead::Vector3f mShotPosition; // 51C
};

extern s32 cActorId_ObjPotLight;
