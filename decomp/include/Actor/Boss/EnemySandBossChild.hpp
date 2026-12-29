#pragma once

#include "Actor/Boss/EnemySandBossChildDelegate.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// The small snake that Zaganaga throws: it lands, then crawls to where Link was.
// 0x96c bytes
class EnemySandBossChild : public EnemyBase
{
public:
    enum State {
        cState_Launched = 0,
        cState_Move = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(EnemySandBossChild, EnemyBase);
    EnemySandBossChild(ActorParam* param); // 00358760
    ~EnemySandBossChild(); // 00358FA0
    virtual void calc(); // 003583B8 v1C
    virtual bool isInRange(); // 003581B4 v34
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 003581D4 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 003581D0 v60
    void executeLaunched(); // 00357DA8
    void turnBack(sead::Vector3f* velocity); // 00357F68
    void enterLaunched(); // 00358064
    void enterMove(); // 00357D3C
    void executeMove(); // 003584FC
    void enterReaction(); // 003581B0
    void executeReaction(); // 00357F08
    void enterDie(); // 00357D34
    void executeDie(); // 003584EC
    void startDie(); // 003583A0
    bool onHit(ContactInfo* contact); // 00357D0C
    bool onCollide(ContactInfo* contact); // 003582B0

    StateMachine<EnemySandBossChild> mStateMachine; // 8BC
    EnemySandBossChildDelegate mOwnHitDelegate; // 8E0
    EnemySandBossChildDelegate mCollideDelegate; // 8F0
    f32 mJumpAcceleration; // 900
    f32 mJumpSpeed; // 904
    f32 unk908; // 908
    f32 unk90C; // 90C
    f32 unk910; // 910
    Timer mBounceTimer; // 914
    Timer mStateTimer; // 920
    f32 unk92C; // 92C
    f32 mGroundHeight; // 930
    s32 mMovePitch; // 934
    sead::Vector3f mTargetPosition; // 938
    sead::BoundBox3f mArea; // 944
    sead::Vector3f mAreaCenter; // 95C
    bool mHasBounced; // 968
    bool mHasReachedTarget; // 969
    u8 unk96A[0x2];
};
