#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyEyegoreDelegate.hpp"
#include "Actor/Enemy/EnemyEyegoreJointCallback.hpp"
#include "Actor/Enemy/EnemyEyegoreTouchDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/DampedSwing.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class HitAttr;
class HitInfo;

// An Eyegore: a statue that opens its eye and walks up to the player who comes near; it can only be hurt while the eye is open. Actor 524 is the blue one, 525 the red one. States: 0 Wait, 1 EyeOpen, 2 Walk, 3 Turn, 4 EyeClose, 5 Reaction, 6 Die.
// 0x9cc bytes
class EnemyEyegore : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_EyeOpen = 1,
        cState_Walk = 2,
        cState_Turn = 3,
        cState_EyeClose = 4,
        cState_Reaction = 5,
        cState_Die = 6,
    };

    SEAD_RTTI_OVERRIDE(EnemyEyegore, EnemyBase);
    EnemyEyegore(ActorParam* param); // 001A37A0
    ~EnemyEyegore(); // 001A41E4
    virtual void calc(); // 001A3458 v1C
    virtual void postCalc(s32 result); // 001A2B84 v20
    virtual f32 getDamageRate(HitInfo* hit); // 001A3260 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001A3374 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001A3344 v60
    void updateSquash(); // 001A31A8
    void enterWait(); // 001A2EC4
    void executeWait(); // 001A367C
    void enterEyeOpen(); // 001A32C0
    void executeEyeOpen(); // 001A2C84
    void enterWalk(); // 001A302C
    void executeWalk(); // 001A36F0
    void enterTurn(); // 001A2E2C
    void executeTurn(); // 001A3640
    void enterEyeClose(); // 001A3314
    void executeEyeClose(); // 001A2E04
    void enterReaction(); // 001A3340
    void executeReaction(); // 001A30E8
    void enterDie(); // 001A2D54
    void executeDie(); // 001A362C
    void onTouch(s32* actorId, bool isTouching); // 001A2B80
    bool onCollide(ContactInfo* contact); // 001A363C
    bool onGuardContact(ContactInfo* contact); // 001A2D5C

    StateMachine<EnemyEyegore> mStateMachine; // 8BC
    HitAttr* mGuardHitAttr; // 8E0
    EnemyEyegoreJointCallback mJointCallback; // 8E4
    DampedSwings mSwings; // 8F8
    CollisionShape* mGuardShape; // 964
    CollisionBody* mGuardBody; // 968
    Timer mWalkTimer; // 96C
    Timer mWaitTimer; // 978
    Timer mHitCounter; // 984
    Animator* mEyeMaskAnimator; // 990
    EnemyEyegoreDelegate mCollideDelegate; // 994
    EnemyEyegoreDelegate mOwnGuardDelegate; // 9A4
    EnemyEyegoreTouchDelegate mTouchDelegate; // 9B4
    s32 mSquashTimer; // 9C4
    s16 mGuardCooldown; // 9C8
    bool mHasWalked; // 9CA
    u8 unk9CB[0x1];
};
