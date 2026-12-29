#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyIceBubbleDelegate.hpp"
#include "Actor/Enemy/EnemyIceBubbleModelDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyIceBubble;
class HitAttr;
class HitInfo;
struct S_00265B48;
struct S_00265B48_430;
struct S_00265E94;
struct S_00265E94_;
struct S_00265F74;
struct S_00266208;
struct S_C_006D73EC_918;

// 0x914 bytes, as far as is known
struct S_00265B48
{
    u8 unk0[0x3a0];
    s32 unk3A0; // 3A0
    u8 unk3A4[0x8c];
    S_00265B48_430* unk430; // 430
    u8 unk434[0x4dc];
    s32 unk910; // 910
};

// 0x4 bytes, as far as is known
struct S_C_006D73EC_918
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_00265E94_
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x940 bytes, as far as is known
struct S_00265E94
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x51c];
    s32 unk908; // 908
    u8 unk90C[0x30];
    u8 unk93C; // 93C
    u8 unk93D[0x3];
};

// 0x940 bytes, as far as is known
struct S_00265F74
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x51c];
    s32 unk908; // 908
    u8 unk90C[0x10];
    s8 unk91C; // 91C
    u8 unk91D[0x1f];
    u8 unk93C; // 93C
    u8 unk93D[0x3];
};

// 0x2a bytes, as far as is known
struct S_00265B48_430
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x2c bytes, as far as is known
struct S_00266208
{
    u8 unk0[0x2a];
    s16 unk2A; // 2A
};

// A skull in icy flames that bounces off the walls. Without its flames it can be hurt. States: 0 Move, 1 Tornado, 2 Fall, 3 Escape, 4 Revival, 5 Reaction, 6 Die.
// 0x940 bytes
class EnemyIceBubble : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
        cState_Tornado = 1,
        cState_Fall = 2,
        cState_Escape = 3,
        cState_Revival = 4,
        cState_Reaction = 5,
        cState_Die = 6,
    };

    SEAD_RTTI_OVERRIDE(EnemyIceBubble, EnemyBase);
    EnemyIceBubble(ActorParam* param); // 00266208
    ~EnemyIceBubble(); // 00266840
    virtual void calc(); // 00265C38 v1C
    virtual f32 getDamageRate(HitInfo* hit); // 00265978 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00265B9C v5C
    void enterMove(); // 0026562C
    void executeMove(); // 00266110
    void enterTornado(); // 00265A68
    void executeTornado(); // 00265308
    void enterFall(); // 00265608
    void executeFall(); // 00265454
    void enterEscape(); // 002659D8
    void executeEscape(); // 00264FB8
    void enterRevival(); // 00265A58
    void executeRevival(); // 00265214
    void enterReaction(); // 00265B00
    void executeReaction(); // 0026567C
    void enterDie(); // 0026520C
    void executeDie(); // 00265E84
    bool onCollide(ContactInfo* contact); // 00265F74
    void updateOwnModel(); // 00265B38
    bool filterOwnHit(ContactInfo* contact); // 00265B48
    bool onActorHit(ContactInfo* contact); // 00265E94
    void updateFallBounce(); // 002654A4
    bool updateEscapeBounce(); // 00265800

    EnemyIceBubbleDelegate mCollideDelegate; // 8BC
    EnemyIceBubbleModelDelegate mModelDelegate; // 8CC
    EnemyIceBubbleDelegate mOwnHitFilter; // 8DC
    EnemyIceBubbleDelegate mActorHitDelegate; // 8EC
    f32 mBounceFrame; // 8FC
    f32 mBounceSpeed; // 900
    s32 mModelAngle; // 904
    s32 mReflectAngle; // 908
    u8 mCounter; // 90C
    u8 mWaitTimer; // 90D
    u8 mFireTimer; // 90E
    u8 unk90F[0x1];
    HitAttr* mBurningHitAttr; // 910
    HitAttr* mBareHitAttr; // 914
    StateMachine<EnemyIceBubble> mStateMachine; // 918
    bool mIsReflected; // 93C
    u8 unk93D[0x3];
};
