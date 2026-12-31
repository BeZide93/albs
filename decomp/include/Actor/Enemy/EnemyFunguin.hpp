#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyFunguinDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// A Funguin: slides over the ground on its belly and bounces off the walls. States: Hide, Switch, Wait, Walk, Run, SlipSt, SlipMd, SlipEd, Reaction, Die.
// 0x900 bytes
class EnemyFunguin : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Switch = 1,
        cState_Wait = 2,
        cState_Walk = 3,
        cState_Run = 4,
        cState_SlipSt = 5,
        cState_SlipMd = 6,
        cState_SlipEd = 7,
        cState_Reaction = 8,
        cState_Die = 9,
    };

    SEAD_RTTI_OVERRIDE(EnemyFunguin, EnemyBase);
    EnemyFunguin(ActorParam* param); // 001A4BF0
    ~EnemyFunguin(); // 001A5440
    virtual void calc(); // 001A46FC v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001A45D4 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001A4590 v60
    void enterHide(); // 001A441C
    void executeHide(); // 001A4A88
    void exitHide(s32 next); // 004FCDB0
    void enterSwitch(); // 001A4544
    void executeSwitch(); // 001A43D8
    void exitSwitch(s32 next); // 001A44D0
    void enterWait(); // 001A4460
    void executeWait(); // 001A4AE4
    void enterWalk(); // 001A4488
    void executeWalk(); // 001A4B68
    void enterRun(); // 001A440C
    void executeRun(); // 001A486C
    void enterSlipSt(); // 001A4504
    void executeSlipSt(); // 001A4354
    void enterSlipMd(); // 001A44F4
    void executeSlipMd(); // 001A424C
    void enterSlipEd(); // 001A44E4
    void executeSlipEd(); // 001A41FC
    void enterReaction(); // 001A458C
    void executeReaction(); // 001A4498
    void enterDie(); // 001A4404
    void executeDie(); // 001A485C
    bool onCollide(ContactInfo* contact); // 001A48F4

    StateMachine<EnemyFunguin> mStateMachine; // 8BC
    EnemyFunguinDelegate mCollideDelegate; // 8E0
    f32 mSpeed; // 8F0
    s32 mReflectedAngle; // 8F4
    s32 mSlideAngle; // 8F8
    bool mIsReflected; // 8FC
    bool mIsBig; // 8FD
    bool mHidesOnOtherLevel; // 8FE
    bool mIsVariationSet; // 8FF
};
