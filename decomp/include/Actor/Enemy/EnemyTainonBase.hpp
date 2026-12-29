#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyTainonDelegate.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class HitInfo;

// Stands still until Link is close in front of it at the same height, then follows Link along the two axes; it cannot be harmed before that.
// 0x914 bytes
class EnemyTainonBase : public EnemyBase
{
public:
    enum State {
        cState_Stop = 0,
        cState_Awake = 1,
        cState_Move = 2,
        cState_Reaction = 3,
        cState_Die = 4,
    };

    SEAD_RTTI_OVERRIDE(EnemyTainonBase, EnemyBase);
    EnemyTainonBase(ActorParam* param); // 002BC00C
    ~EnemyTainonBase(); // 002BC568
    virtual void calc(); // 002BBC1C v1C
    virtual f32 getDamageRate(HitInfo* hit); // 002BB8F4 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002BB954 v5C
    void enterStop(); // 002BB7A0
    void executeStop(); // 002BBF1C
    void enterAwake(); // 002BB87C
    void executeAwake(); // 002BB4F4
    void enterMove(); // 002BBA98
    void executeMove(); // 002BBE94
    void enterReaction(); // 002BB928
    void executeReaction(); // 002BB7B0
    void enterDie(); // 002BB598
    void executeDie(); // 002BBD74
    void updateMove(); // 002BB5A0
    void updateTargetAngle(); // 002BBAD4
    void onCollide(ContactInfo* contact); // 002BBD84

    StateMachine<EnemyTainonBase> mStateMachine; // 8BC
    EnemyTainonDelegate mOwnContactDelegate; // 8E0
    f32 mSpeed; // 8F0
    f32 mReactionScale; // 8F4
    s32 mTargetAngle; // 8F8
    s32 mMoveAngle; // 8FC
    Timer mTimer; // 900
    u8 mMoveDirection; // 90C
    bool mWaitsForFlag; // 90D
    s16 mFirstAxis; // 90E
    u16 mTurnDelay; // 910
    u8 unk912[0x2];
};

inline EnemyTainonBase::~EnemyTainonBase()
{

}
