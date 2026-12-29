#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBombZakoDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// Drops a bomb where it is hit; the ones that come back appear again at their place after 330 frames.
// 0x928 bytes
class EnemyBombZako : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_SearchMove = 2,
        cState_Reaction = 3,
        cState_Die = 4,
    };

    SEAD_RTTI_OVERRIDE(EnemyBombZako, EnemyBase);
    EnemyBombZako(ActorParam* param); // 00203918
    ~EnemyBombZako(); // 00203F1C
    virtual void calc(); // 00203138 v1C
    virtual void postCalc(s32 result); // 00202C20 v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002030EC v5C
    void enterWait(); // 00202E78
    void executeWait(); // 00203888
    void enterMove(); // 00202DF8
    void executeMove(); // 0020372C
    void enterSearchMove(); // 0020308C
    void executeSearchMove(); // 00202F1C
    void enterReaction(); // 00203030
    void executeReaction(); // 00202EE0
    void enterDie(); // 00202D70
    void executeDie(); // 00203274
    bool onCollide(ContactInfo* contact); // 002035C8

    StateMachine<EnemyBombZako> mStateMachine; // 8BC
    EnemyBombZakoDelegate mOwnCollisionDelegate; // 8E0
    f32 mSpeed; // 8F0
    f32 mFloatHeight; // 8F4
    f32 mFloatSpeed; // 8F8
    u16 mRespawns; // 8FC
    u16 mChasesPlayer; // 8FE
    s32 mTargetAngle; // 900
    s32 mFloatPhase; // 904
    s32 mMoveAngle; // 908
    Timer mTimer; // 90C
    Timer mRespawnTimer; // 918
    bool mIsTurning; // 924
    bool mIsRespawning; // 925
    u8 unk926[0x2];
};
