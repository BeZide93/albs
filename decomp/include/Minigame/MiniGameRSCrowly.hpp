#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class EnemyParam;
class MiniGameRSCrowly;
struct S_C_006DEDB0_8BC;
struct S_C_006DEDB0_8E0;

// 0x4 bytes, as far as is known
struct S_C_006DEDB0_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DEDB0_8E0
{
    u8 unk0[0x4];
};

// The crow of the rupee rush: flies past, and leaves rupees and points when the player hits it.
// 0x8f8 bytes
class MiniGameRSCrowly : public EnemyBase
{
public:
    enum State {
        cState_Attack = 0,
        cState_Reaction = 1,
        cState_Die = 2,
    };

    SEAD_RTTI_OVERRIDE(MiniGameRSCrowly, EnemyBase);
    MiniGameRSCrowly(ActorParam* param); // 003027B4
    ~MiniGameRSCrowly(); // 00302CA4
    virtual void calc(); // 003025A0 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 003024EC v5C
    void executeAttack(); // 00302194
    void enterAttack(); // 00302348
    void enterReaction(); // 00302458
    void executeReaction(); // 00302310
    void enterDie(); // 00302200
    void executeDie(); // 0030268C

    StateMachine<MiniGameRSCrowly> mStateMachine; // 8BC
    Timer mLifeTimer; // 8E0
    u8 unk8EC[0x4];
    xlink::HandleELink mPointsEffect; // 8F0
};

extern sead::SafeString sMiniGameRSCrowlyAnimNames[6];
extern EnemyParam sMiniGameRSCrowlyParam;
