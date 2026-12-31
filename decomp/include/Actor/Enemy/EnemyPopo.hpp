#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyPopoDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// A Popo or a red Popo: it creeps toward the player and rests now and then.
// 0x914 bytes
class EnemyPopo : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Ready = 1,
        cState_Appear = 2,
        cState_Wait = 3,
        cState_Walk = 4,
        cState_Reaction = 5,
        cState_Die = 6,
    };

    SEAD_RTTI_OVERRIDE(EnemyPopo, EnemyBase);
    EnemyPopo(ActorParam* param); // 004FF57C
    ~EnemyPopo(); // 004FFC08
    virtual void calc(); // 004FF198 v1C
    virtual void postCalc(s32 result); // 004FEC4C v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 004FF180 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 004FF120 v60
    void enterHide(); // 004FED78
    void executeHide(); // 004FF430
    void enterReady(); // 004FF008
    void executeReady(); // 004FEBBC
    void enterAppear(); // 004FF09C
    void executeAppear(); // 004FEBF0
    void exitAppear(s32 next); // 004FF078
    void enterWait(); // 004FEDAC
    void executeWait(); // 004FF4A8
    void enterWalk(); // 004FEE78
    void executeWalk(); // 004FF4DC
    void enterReaction(); // 004FF11C
    void executeReaction(); // 004FEFD0
    void enterDie(); // 004FECF8
    void executeDie(); // 004FF2B4
    bool onCollide(ContactInfo* contact); // 004FF2D0

    StateMachine<EnemyPopo> mStateMachine; // 8BC
    s32 mMoveAngle; // 8E0
    s32 mWallAngle; // 8E4
    Timer mWalkTimer; // 8E8
    Timer mWaitTimer; // 8F4
    EnemyPopoDelegate mCollideDelegate; // 900
    bool mHitsWall; // 910
    u8 unk911[0x3];
};
