#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyDamage;
class HitAttr;
class HitInfo;

// With its third argument it is the kind that makes lightning.
// 0x914 bytes
class EnemyBuzzBlob : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Reaction = 2,
        cState_Wait = 3,
        cState_Walk = 4,
        cState_BiriBiri = 5,
        cState_Chase = 6,
        cState_Home = 7,
        cState_Die = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyBuzzBlob, EnemyBase);
    EnemyBuzzBlob(ActorParam* param); // 00205310
    ~EnemyBuzzBlob(); // 00205D08
    virtual void calc(); // 00204AC0 v1C
    virtual f32 getDamageRate(HitInfo* hit); // 00204464 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002048A0 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00204690 v60
    void enterHide(); // 00204160
    void executeHide(); // 00204F00
    void enterAppear(); // 002044FC
    void executeAppear(); // 00204018
    void exitAppear(s32 next); // 002044EC
    void enterReaction(); // 0020466C
    void executeReaction(); // 002043A0
    void exitReaction(s32 next); // 002045D8
    void enterWait(); // 00204210
    void executeWait(); // 00205038
    void enterWalk(); // 0020429C
    void executeWalk(); // 002050BC
    void enterBiriBiri(); // 00204614
    void executeBiriBiri(); // 002040CC
    void enterChase(); // 00204448
    void executeChase(); // 00203F34
    void enterHome(); // 00204190
    void executeHome(); // 00204F78
    void enterDie(); // 002040C4
    void executeDie(); // 00204EF0
    void moveToward(sead::Vector3f* target, s32 turnMax, f32 speed); // 002046C8

    f32 mSpeed; // 8BC
    f32 unk8C0; // 8C0
    f32 mHitColorRate; // 8C4
    bool mShowsHitColor; // 8C8
    u8 unk8C9[0x1];
    s16 mTurnDirection; // 8CA
    u16 mStep; // 8CC
    u8 unk8CE[0x2];
    HitAttr* mThunderHitAttr; // 8D0
    Timer mTimer; // 8D4
    Timer mTurnTimer; // 8E0
    s32 mTargetAngle; // 8EC
    StateMachine<EnemyBuzzBlob> mStateMachine; // 8F0
};
