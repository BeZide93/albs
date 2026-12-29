#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjLynelFireDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class GuardContact;
class HitInfo;
class ObjLynelFire;
struct S_001D3D68_2C;
struct S_001D3EA4_;
struct S_ObjLynelFire_454;
struct S_ObjLynelFire_460;
struct S_ObjLynelFire_460_0;
struct S_ObjLynelFire_46C;
struct S_ObjLynelFire_474;
struct S_ObjLynelFire_47C;

// 0x2c bytes, as far as is known
struct S_001D3EA4_
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    u8 unkC[0xc];
    s32 unk18; // 18
    u8 unk1C[0xc];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_ObjLynelFire_454
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_ObjLynelFire_460_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2 bytes, as far as is known
struct S_001D3D68_2C
{
    u8 unk0[0x1];
    s8 unk1; // 1
};

// 0x4 bytes, as far as is known
struct S_ObjLynelFire_47C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_ObjLynelFire_474
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjLynelFire_460
{
    S_ObjLynelFire_460_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjLynelFire_46C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x490 bytes
class ObjLynelFire : public Actor
{
public:
    enum State {
        cState_Move = 0,
    };

    SEAD_RTTI_OVERRIDE(ObjLynelFire, Actor);
    ObjLynelFire(ActorParam* param); // 001D42A8
    ~ObjLynelFire(); // 001D47B0
    virtual void calc(); // 001D3F5C v1C
    bool onMagicContact(ContactInfo* contact); // 001D3D68
    bool onHit(ContactInfo* contact); // 001D3DA0
    void enterMove(); // 001D3DBC
    bool onGuardContact(ContactInfo* contact); // 001D41C0
    void executeMove(); // 001D41D4
    static void create(sead::Vector3f* position, s32 angle, s32* ownerId, s32 pitch, s16 damage, s16 kind); // 001D3EA4

    HitInfo* mHitInfo; // 40C
    s32 unk410; // 410
    u8 unk414[0x4];
    ObjLynelFireDelegate mGuardDelegate; // 418
    ObjLynelFireDelegate mHitDelegate; // 428
    CollisionShape* mShape; // 438
    ObjLynelFireDelegate mMagicDelegate; // 43C
    Collider* mCollider; // 44C
    GuardContact* mGuardContact; // 450
    StateMachine<ObjLynelFire> mStateMachine; // 454
    f32 mSpeed; // 478
    Timer mLifeTimer; // 47C
    s32 mPitch; // 488
    u8 unk48C; // 48C
    bool mIsFromBoss; // 48D
    u8 unk48E[0x2];
};

extern s32 cActorId_ObjLynelFire;
