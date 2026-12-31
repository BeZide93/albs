#pragma once

#include "Actor/Enemy/EnemyPeaceDelegate.hpp"
#include "Actor/Enemy/EnemyPeaceType.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyParam;
class EnemyPeaceBase;
struct S_0026C3A0;
struct S_C_006D75BC_8BC;
struct S_C_006D75BC_8F0;

// 0x4 bytes, as far as is known
struct S_C_006D75BC_8BC
{
    u8 unk0[0x4];
};

// 0x910 bytes, as far as is known
struct S_0026C3A0
{
    u8 unk0[0x8fc];
    u16 unk8FC; // 8FC
    u8 unk8FE[0x2];
    s32 unk900; // 900
    s32 unk904; // 904
    u8 unk908[0x4];
    u8 unk90C; // 90C
    u8 unk90D[0x3];
};

// 0x4 bytes, as far as is known
struct S_C_006D75BC_8F0
{
    u8 unk0[0x4];
};

// Walks in the four directions without turning: quickly sideways, slowly up and down. At walls and edges it goes back. States: 0 Move, 1 Reaction, 2 Die.
// 0x910 bytes
class EnemyPeaceBase : public EnemyPeaceType
{
public:
    enum State {
        cState_Move = 0,
        cState_Reaction = 1,
        cState_Die = 2,
    };

    EnemyPeaceBase(ActorParam* param); // 0026C850
    ~EnemyPeaceBase(); // 0026CE48
    virtual void calc(); // 0026C25C v1C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0026C0E0 v60
    void enterMove(); // 0026C088
    void executeMove(); // 0026C554
    void enterReaction(); // 0026C0DC
    void executeReaction(); // 0026C0A4
    void enterDie(); // 0026C080
    void executeDie(); // 0026C390
    bool onCollide(ContactInfo* contact); // 0026C3A0

    StateMachine<EnemyPeaceBase> mStateMachine; // 8BC
    EnemyPeaceDelegate mCollideDelegate; // 8E0
    Timer mTurnTimer; // 8F0
    u16 mTurnWaitTimer; // 8FC
    u8 unk8FE[0x2];
    s32 mTargetAngle; // 900
    s32 mMoveAngle; // 904
    f32 mSpeed; // 908
    bool mIsInView; // 90C
    u8 unk90D[0x3];
};

inline EnemyPeaceBase::~EnemyPeaceBase()
{

}

extern sead::SafeString sEnemyPeaceAnimNames[7];
extern EnemyParam sEnemyPeaceParam;
