#pragma once

#include "Actor/Enemy/BlockedDirections.hpp"
#include "Actor/Enemy/EnemyGoozeType.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyGoozeBase;
class EnemyParam;
class RandomSelector;
struct S_002621FC;
struct S_0026220C;
struct S_00262238;
struct S_C_006D721C_8BC;
struct S_C_006D721C_8E4;

// 0x4 bytes, as far as is known
struct S_C_006D721C_8BC
{
    u8 unk0[0x4];
};

// 0x5a0 bytes, as far as is known
struct S_002621FC
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x8ec bytes, as far as is known
struct S_0026220C
{
    u8 unk0[0x8bc];
    StateMachine<EnemyGoozeBase> unk8BC; // 8BC
    u8 unk8E0[0x4];
    s32 unk8E4; // 8E4
    s32 unk8E8; // 8E8
};

// 0x40c bytes, as far as is known
struct S_00262238
{
    u8 unk0[0x3d0];
    S_003241A4_ unk3D0; // 3D0
    sead::Matrix34f unk3DC; // 3DC
};

// 0x4 bytes, as far as is known
struct S_C_006D721C_8E4
{
    u8 unk0[0x4];
};

// Walks in the four directions and waits in turn. States: 0 Walk, 1 Wait, 2 Reaction, 3 Die.
// 0xa0c bytes
class EnemyGoozeBase : public EnemyGoozeType
{
public:
    enum State {
        cState_Walk = 0,
        cState_Wait = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    EnemyGoozeBase(ActorParam* param); // 002625C4
    ~EnemyGoozeBase(); // 00262CA4
    virtual void calc(); // 00262004 v1C
    void enterWalk(); // 00261D50
    void executeWalk(); // 00262238
    void enterWait(); // 00261CD0
    void executeWait(); // 0026220C
    void enterReaction(); // 00261E84
    void executeReaction(); // 00261E28
    void enterDie(); // 00261C9C
    void executeDie(); // 002621FC

    StateMachine<EnemyGoozeBase> mStateMachine; // 8BC
    s8 mDirection; // 8E0
    u8 unk8E1[0x3];
    Timer mTimer; // 8E4
    BlockedDirections mBlockedDirections; // 8F0
    bool mHasHitActor; // A00
    u8 unkA01[0x3];
    RandomSelector* mDirectionSelector; // A04
    f32 mModelHeight; // A08
};

inline EnemyGoozeBase::~EnemyGoozeBase()
{

}

extern sead::SafeString sEnemyGoozeAnimNames[9];
extern EnemyParam sEnemyGoozeParam;
