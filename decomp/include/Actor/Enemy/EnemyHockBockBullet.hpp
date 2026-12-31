#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyHockBockBulletDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyHockBock;
class EnemyHockBockBullet;
class EnemyParam;
struct S_00370E98;
struct S_C_006E4F5C_88C;
struct S_C_006E4F5C_8BC;
struct S_C_006E4F5C_904;
struct S_C_006E4F5C_910;
struct S_C_006E4F5C_91C;

// 0x4 bytes, as far as is known
struct S_C_006E4F5C_88C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006E4F5C_8BC
{
    u8 unk0[0x4];
};

// 0x168 bytes, as far as is known
struct S_C_006E4F5C_91C
{
    u8 unk0[0x74];
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    u8 unk80[0xe4];
    s32 unk164; // 164
};

// 0x4 bytes, as far as is known
struct S_C_006E4F5C_904
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006E4F5C_910
{
    u8 unk0[0x4];
};

// 0x50 bytes, as far as is known
struct S_00370E98
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x28];
    s32 unk4C; // 4C
};

// A body knocked out of an EnemyHockBock; it flies off and bounces off walls. With mArgs[1] set it is gone after four seconds.
// 0x92c bytes
class EnemyHockBockBullet : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
        cState_Reaction = 1,
        cState_Die = 2,
    };

    SEAD_RTTI_OVERRIDE(EnemyHockBockBullet, EnemyBase);
    EnemyHockBockBullet(ActorParam* param); // 00370E98
    ~EnemyHockBockBullet(); // 0037149C
    virtual void calc(); // 00370B9C v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00370B64 v5C
    void enterMove(); // 00370B24
    void executeMove(); // 00370DEC
    void enterReaction(); // 00370B60
    void executeReaction(); // 00370B28
    void enterDie(); // 00370B00
    void executeDie(); // 00370CA8
    bool onCollide(ContactInfo* contact); // 00370CB8
    bool filterPush(ContactInfo* contact); // 00370DD4

    StateMachine<EnemyHockBockBullet> mStateMachine; // 8BC
    EnemyHockBock* mParent; // 8E0
    EnemyHockBockBulletDelegate mCollideDelegate; // 8E4
    EnemyHockBockBulletDelegate mOwnPushFilter; // 8F4
    Timer mBounceTimer; // 904
    Timer mLifeTimer; // 910
    sead::Vector3f mMoveDirection; // 91C
    bool mHasBounced; // 928
    u8 unk929[0x3];
};

extern s32 cActorId_EnemyHockBock;
extern sead::SafeString sEnemyHockBockBodyAnimNames[7];
extern EnemyParam sEnemyHockBockBulletParam;
