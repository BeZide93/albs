#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Boss/ObjMediumGanonMagicDarkDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShapeCylinder;
class ContactInfo;
class ObjMediumGanonMagicDark;
struct S_003ADE58;
struct S_003ADE58_434;
struct S_003AE090;
struct S_ObjMediumGanonMagicDark_40C;
struct S_ObjMediumGanonMagicDark_450;
struct S_ObjMediumGanonMagicDark_454;
struct S_ObjMediumGanonMagicDark_458;

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonMagicDark_40C
{
    u8 unk0[0x4];
};

// 0x438 bytes, as far as is known
struct S_003ADE58
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x58];
    S_003ADE58_434* unk434; // 434
};

// 0x30 bytes, as far as is known
struct S_003ADE58_434
{
    u8 unk0[0x24];
    sead::Vector3f unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonMagicDark_454
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonMagicDark_458
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMediumGanonMagicDark_450
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_003AE090
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
};

// The dark magic of Yuga Ganon. One actor, the manager, spawns seven others one after the other where the player is going to be; each grows into an attack.
// 0x45c bytes
class ObjMediumGanonMagicDark : public Actor
{
public:
    enum State {
        cState_Mgr = 0,
        cState_Attack = 1,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumGanonMagicDark, Actor);
    ObjMediumGanonMagicDark(ActorParam* param); // 003AE090
    ~ObjMediumGanonMagicDark(); // 003AE520
    virtual void calc(); // 003ADDE0 v1C
    void enterMgr(); // 003ADC98
    void executeMgr(); // 003ADEA4
    void enterAttack(); // 003ADCC8
    void executeAttack(); // 003ADB10
    bool onContact(ContactInfo* contact); // 003ADE58
    static void startAttack(); // 003ADA40
    static bool isFinished(); // 003ADD04

    StateMachine<ObjMediumGanonMagicDark> mStateMachine; // 40C
    CollisionShapeCylinder* mShape; // 430
    Collider* mCollider; // 434
    ObjMediumGanonMagicDarkDelegate mOwnContactDelegate; // 438
    f32 mMaxRadius; // 448
    s32 mIsAttacking; // 44C
    s32 mTimer; // 450
    s32 mSpawnedNum; // 454
    s32 mActiveNum; // 458
};

extern s32 cActorId_ObjMediumGanonMagicDark;
