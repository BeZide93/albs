#pragma once

#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MassBaseTypes.hpp"
#include "Actor/Object/MassFireContactDelegate.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/Container.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class HitInfo;
class MassFire;
class MassFireUnit;
struct S_002C424C;
struct S_002C424C_0;
struct S_004D3D14_480;
struct S_004D3D14_480_0;
struct S_004D3D14_624_10;
struct S_004D3D14_624_8;
struct S_004D3D14_624_C;
struct S_MassFire_624_10;
struct S_MassFire_624_4;
struct S_MassFire_624_8;

// 0x48 bytes, as far as is known
struct S_002C424C
{
    S_002C424C_0* unk0; // 0
    EventPlayer unk4; // 4
    s32 unk44; // 44
};

// 0x44 bytes, as far as is known
struct S_002C424C_0
{
    u8 unk0[0x40];
    s32 unk40; // 40
};

// 0x62 bytes, as far as is known
struct S_MassFire_624_4
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x45 bytes, as far as is known
struct S_MassFire_624_10
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// 0x30 bytes, as far as is known
struct S_004D3D14_624_10
{
    u8 unk0[0x18];
    S_004D3D14_624_8* unk18; // 18
    u8 unk1C[0x10];
    u16 unk2C; // 2C
    u8 unk2E[0x2];
};

// 0x2a bytes, as far as is known
struct S_004D3D14_624_8
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x2a bytes, as far as is known
struct S_MassFire_624_8
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x20 bytes, as far as is known
class MassFireUnit
{
public:
    MassFireUnit(); // 004D3F2C

    bool mIsOut; // 0
    u8 unk1[0x3];
    Collider* mCollider; // 4
    CollisionShape* mBodyShape; // 8
    CollisionShape* mHitShape; // C
    CollisionBody* mCollisionBody; // 10
    s16 mOutTimer; // 14
    bool mIsInView; // 16
    u8 unk17[0x1];
    xlink::HandleELink mEffect; // 18
};

// 0x4 bytes, as far as is known
struct S_004D3D14_480
{
    S_004D3D14_480_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_004D3D14_480_0
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
};

// 0x30 bytes, as far as is known
struct S_004D3D14_624_C
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// Fires that hurt the player; tornadoes and ice put them out for a while.
// 0x64c bytes
class MassFire : public MassBase
{
public:
    MassFire();
    SEAD_RTTI_OVERRIDE(MassFire, MassBase);
    ~MassFire(); // 004D44CC
    virtual void calc(); // 004D3F58 v1C
    virtual void createEventPlayer(); // 004D3AF4 v3C
    bool isPlayerContact(ContactInfo* contact); // 004D3AA0
    bool onHit(ContactInfo* contact); // 004D3AD8
    void createUnits(); // 004D3D14

    f32 mShapeOffsetY; // 61C
    sead::Buffer<MassFireUnit> mUnits; // 620
    HitInfo* mHit; // 628
    MassFireContactDelegate mPlayerDelegate; // 62C
    MassFireContactDelegate mHitDelegate; // 63C
};
