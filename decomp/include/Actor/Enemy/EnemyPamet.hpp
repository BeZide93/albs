#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyPametDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class HitAttr;

// A Pamet (Terrorpin), a turtle: only when a hammer has turned it over, it can be hurt until it gets up again.
// 0x914 bytes
class EnemyPamet : public EnemyBase
{
public:
    enum State {
        cState_Walk = 0,
        cState_Lie = 1,
        cState_Struggle = 2,
        cState_PreReturn = 3,
        cState_Return = 4,
        cState_Reaction = 5,
        cState_Die = 6,
    };

    SEAD_RTTI_OVERRIDE(EnemyPamet, EnemyBase);
    EnemyPamet(ActorParam* param); // 0012C140
    ~EnemyPamet(); // 0012C670
    virtual void calc(); // 0012BB74 v1C
    virtual void onBound(); // 0012B87C v4C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0012B9E0 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0012B8FC v60
    void enterWalk(); // 004F94F8
    void executeWalk(); // 0012BEA4
    void enterLie(); // 0012B524
    void executeLie(); // 0012BC9C
    void exitLie(s32 next); // 0012B4E4
    void enterStruggle(); // 004FAFE8
    void executeStruggle(); // 0012B6D4
    void exitStruggle(s32 next); // 004FC174
    void enterPreReturn(); // 0012B86C
    void executePreReturn(); // 0012B71C
    void exitPreReturn(s32 next); // 0012B868
    void enterReturn(); // 0012B79C
    void executeReturn(); // 0012B444
    void exitReturn(s32 next); // 0012B77C
    void enterReaction(); // 0012B850
    void executeReaction(); // 0012B608
    void enterDie(); // 0012B51C
    void executeDie(); // 0012BC60
    bool onCollide(ContactInfo* contact); // 0012BDAC

    StateMachine<EnemyPamet> mStateMachine; // 8BC
    HitAttr* mLyingHitAttr; // 8E0
    EnemyPametDelegate mOwnCollisionDelegate; // 8E4
    s32 mTargetAngle; // 8F4
    sead::Vector3f* mTarget; // 8F8
    sead::Vector3f unk8FC; // 8FC
    s32 mWalkStep; // 908
    f32 mJumpHeight; // 90C
    bool mIsWallAhead; // 910
    u8 unk911[0x3];
};
