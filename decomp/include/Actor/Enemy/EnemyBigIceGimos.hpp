#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBigIceGimosDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionBody;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class HitAttr;
class HitInfo;

// A big Gimos of ice that jumps at the player and melts in fire. States: 0 Wait, 1 StartUp, 2 Jump, 3 Fall, 4 Store, 5 Fixed, 6 Melt, 7 Reaction, 8 Die.
// 0x948 bytes, as far as is known
class EnemyBigIceGimos : public EnemyBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyBigIceGimos, EnemyBase);
    EnemyBigIceGimos(ActorParam* param); // 002E5460
    ~EnemyBigIceGimos(); // 002E5D18
    virtual void calc(); // 002E4F78 v1C
    virtual void postCalc(s32 result); // 002E43C8 v20
    virtual bool isInRange(); // 002E4D48 v34
    virtual f32 getDamageRate(HitInfo* hit); // 002E4AC4 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002E4E7C v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002E4D70 v60
    void updateShapes(); // 002E4DE8
    void enterWait(); // 002E4858
    void executeWait(); // 002E5378
    void exitWait(); // 002E4534
    void enterStartUp(); // 002E4B88
    void executeStartUp(); // 002E44B8
    void exitStartUp(); // 002E4B50
    void enterJump(); // 002E4588
    void executeJump(); // 002E5268
    void exitJump(); // 002E4518
    void enterFall(); // 002E4544
    void executeFall(); // 002E5194
    void exitFall(); // 002E44E0
    void enterStore(); // 002E4C0C
    void executeStore(); // 002E43A4
    void enterFixed(); // 002E4A28
    void executeFixed(); // 002E43A0
    void enterMelt(); // 002E47D0
    void executeMelt(); // 002E5308
    void exitMelt(); // 002E4524
    void enterReaction(); // 002E4CB0
    void executeReaction(); // 002E4908
    void enterDie(); // 002E449C
    void executeDie(); // 002E5184
    bool onWeaponContact(ContactInfo* contact); // 002E497C
    bool onMeltContact(ContactInfo* contact); // 002E4CC8
    bool onFallContact(ContactInfo* contact); // 002E4D2C
    void playLandEffect(); // 002E4C30
    bool isPlayerOutOfRange(f32 height); // 005487BC

    CollisionShape* mBlockShape; // 8BC
    CollisionShape* mMeltShape; // 8C0
    CollisionBody* mCollisionBody; // 8C4
    Collider* mFallCollider; // 8C8
    StateMachine<EnemyBigIceGimos> mStateMachine; // 8CC
    HitAttr* mWaitHitAttr; // 8F0
    HitAttr* mFallHitAttr; // 8F4
    Timer mHoverTimer; // 8F8
    f32 mGravity; // 904
    f32 mStartHeight; // 908
    f32 mMinVelocityY; // 90C
    f32 mChaseRadius; // 910
    s16 mRecoilTimer; // 914
    bool mIsHovering; // 916
    u8 unk917[0x1];
    EnemyBigIceGimosDelegate mWeaponDelegate; // 918
    EnemyBigIceGimosDelegate mMeltDelegate; // 928
    EnemyBigIceGimosDelegate mFallDelegate; // 938
};
