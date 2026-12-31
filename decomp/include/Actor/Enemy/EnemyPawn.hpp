#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyPawnMode.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class EnemyParam;
class EnemyPawn;
class HitInfo;
class PlayerMgr;
struct S_004FDE70;
struct S_C_006EDCD0_8BC;

// 0x4 bytes, as far as is known
struct S_004FDE70
{
    PlayerMgr* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006EDCD0_8BC
{
    u8 unk0[0x4];
};

// Chases the player near the place where it was put, and strolls around there otherwise.
// 0x8f4 bytes
class EnemyPawn : public EnemyBase
{
public:
    enum State {
        cState_Walk = 0,
        cState_Reaction = 1,
        cState_Die = 2,
    };

    SEAD_RTTI_OVERRIDE(EnemyPawn, EnemyBase);
    EnemyPawn(ActorParam* param); // 004FE5CC
    ~EnemyPawn(); // 004FEBA4
    virtual void calc(); // 004FE010 v1C
    virtual f32 getAttackRate(bool isFirst); // 0058AF2C v50
    virtual f32 getDamageRate(HitInfo* hit); // 004FDE50 v54
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 004FDE70 v60
    void enterWalk(); // 004FDDEC
    void executeWalk(); // 004FE11C
    void enterReaction(); // 004FDE6C
    void executeReaction(); // 004FDDFC
    void enterDie(); // 004FDDE4
    void executeDie(); // 004FE10C

    StateMachine<EnemyPawn> mStateMachine; // 8BC
    sead::Vector3f mTargetPosition; // 8E0
    EnemyPawnMode mMode; // 8EC
    u8 mKind; // 8F0
    u8 unk8F1[0x3];
};

bool isInIceDungeon(); // 004F7640

extern sead::SafeString sEnemyPawnMaterialAnimNames[1];
extern sead::SafeString sEnemyPawnAnimNames[5];
extern EnemyParam sEnemyPawnParam;
