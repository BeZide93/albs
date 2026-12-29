#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKeeseDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// A Keese or a Chasupa: rests on the ground until the player comes near (or a flag wakes it), then flies at the player.
// 0x92c bytes
class EnemyKeese : public EnemyBase
{
public:
    enum State {
        cState_Hovering = 0,
        cState_Wait = 1,
        cState_Attack = 2,
        cState_Reaction = 3,
        cState_Die = 4,
        cState_Descend = 5,
        cState_GoHome = 6,
        cState_AlwaysFly = 7,
        cState_Rest = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyKeese, EnemyBase);
    EnemyKeese(ActorParam* param); // 00128CEC
    ~EnemyKeese(); // 00129448
    virtual void calc(); // 00128788 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0012873C v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001286D8 v60
    virtual void onReactionEnd(EnemyReactionKind reaction, EnemyDamage* damage); // 00128674 v64
    void enterHovering(); // 00128530
    void executeHovering(); // 00127CB4
    void enterWait(); // 00127E58
    void executeWait(); // 00128BB4
    void enterAttack(); // 001280A0
    void executeAttack(); // 0012799C
    void enterReaction(); // 00128598
    void executeReaction(); // 00127EB8
    void enterDie(); // 00127CAC
    void executeDie(); // 001289D0
    void enterDescend(); // 001281C0
    void executeDescend(); // 00127C14
    void enterGoHome(); // 0012813C
    void executeGoHome(); // 00127B50
    void enterAlwaysFly(); // 00128640
    void executeAlwaysFly(); // 00127F48
    void enterRest(); // 00127DBC
    void executeRest(); // 00128A64
    void startFlight(sead::Vector3f* target); // 001282AC
    void updateFlight(); // 001283A8
    bool onGuardContact(ContactInfo* contact); // 001289E0

    StateMachine<EnemyKeese> mStateMachine; // 8BC
    Timer mTimer; // 8E0
    s32 mFlyStep; // 8EC
    f32 mFlySpeed; // 8F0
    s32 mFlyAngle; // 8F4
    sead::Vector3f mTargetPosition; // 8F8
    f32 mRestHeight; // 904
    s32 mTurnFrames; // 908
    u8 mBehavior; // 90C
    u8 unk90D[0x3];
    EnemyKeeseDelegate mGuardContactDelegate; // 910
    bool mIsDisturbed; // 920
    u8 unk921[0x3];
    s32 mNoReactionFrames; // 924
    bool mRestsAtHome; // 928
    u8 unk929[0x3];
};
