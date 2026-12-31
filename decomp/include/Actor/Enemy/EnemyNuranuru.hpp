#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyNuranuruDelegate.hpp"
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
class EnemyNuranuru;
class EnemyParam;
struct S_0021D1A0;
struct S_0021D1A0_908;
struct S_C_006D3414_8BC;
struct S_C_006D3414_8FC;
struct S_C_006D3414_914;

// 0x4 bytes, as far as is known
struct S_C_006D3414_8BC
{
    u8 unk0[0x4];
};

// 0x914 bytes, as far as is known
struct S_0021D1A0
{
    u8 unk0[0x374];
    f32 unk374; // 374
    f32 unk378; // 378
    f32 unk37C; // 37C
    u8 unk380[0x540];
    u8 unk8C0; // 8C0
    u8 unk8C1[0x1f];
    u8 unk8E0; // 8E0
    u8 unk8E1[0x3];
    sead::Vector3f unk8E4; // 8E4
    u8 unk8F0[0x18];
    S_0021D1A0_908* unk908; // 908
    s32 unk90C; // 90C
    f32 unk910; // 910
};

// 0x4 bytes, as far as is known
struct S_C_006D3414_914
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0021D1A0_908
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D3414_8FC
{
    u8 unk0[0x4];
};

// Creeps about in the four directions, turns at walls, and now and then lays a growing bomb behind itself.
// 0x930 bytes
class EnemyNuranuru : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Walk = 1,
        cState_CreateBomb = 2,
        cState_Reaction = 3,
        cState_Die = 4,
    };

    SEAD_RTTI_OVERRIDE(EnemyNuranuru, EnemyBase);
    EnemyNuranuru(ActorParam* param); // 0021D408
    ~EnemyNuranuru(); // 0021D8D8
    virtual void calc(); // 0021D034 v1C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0021CFF4 v60
    void enterWait(); // 0021CC38
    void executeWait(); // 0021D2AC
    void enterWalk(); // 0021CCC8
    void executeWalk(); // 0021D2F8
    void enterCreateBomb(); // 0021CF44
    void executeCreateBomb(); // 0021CDBC
    void exitCreateBomb(s32 next); // 0021CF2C
    void enterReaction(); // 0021CF28
    void executeReaction(); // 0021CD84
    void enterDie(); // 0021CC30
    void executeDie(); // 0021D190
    bool onCollide(ContactInfo* contact); // 0021D1A0

    StateMachine<EnemyNuranuru> mStateMachine; // 8BC
    u8 mDirection; // 8E0
    u8 unk8E1[0x3];
    sead::Vector3f mDirectionVector; // 8E4
    sead::Vector3f mStepTarget; // 8F0
    Timer mTimer; // 8FC
    Timer mTurnWaitTimer; // 908
    Timer mStepTimer; // 914
    EnemyNuranuruDelegate mCollideDelegate; // 920
};

extern sead::SafeString sEnemyNuranuruAnimNames[8];
extern EnemyParam sEnemyNuranuruParam;
