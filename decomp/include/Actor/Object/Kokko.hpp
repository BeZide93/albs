#pragma once

#include "Actor/Object/CarryObjectTypes.hpp"
#include "Actor/Object/KokkoActionDelegate.hpp"
#include "Actor/Object/KokkoBranchDelegate.hpp"
#include "Actor/Object/KokkoContactDelegate.hpp"
#include "Actor/Object/KokkoKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class Collider;
class CollisionShape;
class ContactInfo;
class Event;
class GuardContact;
class HitInfo;
class KokkoTalker;
class Shadow;
class TalkEvent;

// Cucco, also the skull one and those of the cucco mini-game; the mini-game's own manager is one of them as well (kind 2).
// 0x640 bytes
class Kokko : public CarryObject
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Run = 2,
        cState_Reaction = 3,
        cState_Fall = 4,
        cState_Lifted = 5,
        cState_Thrown = 6,
        cState_FlyAttack = 7,
        cState_GndAttack = 8,
        cState_GameWait = 9,
        cState_MiniGame = 10,
        cState_Flow = 11,
    };

    SEAD_RTTI_OVERRIDE(Kokko, CarryObject);
    Kokko(ActorParam* param); // 001D2BC4
    ~Kokko(); // 001D3CC4
    virtual void calc(); // 001D2078 v1C
    virtual void postCalc(s32 result); // 001D0528 v20
    virtual void onEventCalc(Event* event); // 001D17EC v28
    virtual bool calcOutOfRange(); // 001D14B8 v38
    virtual bool onLift(s32 carrierId); // 001D2780 v58
    virtual bool onThrow(s32 throwerId, sead::Vector3f* velocity); // 001D2718 v5C
    virtual f32 getCarrySpeedRate(); // 0052D8E4 v60
    bool collide(s32 codeMask); // 001CFB38
    void updateSwarm(); // 001CFBC4
    void changeAnim(s32 anim, f32 speed); // 001CFEF4
    void playWingSound(s32 anim, f32 volume, f32 pitch); // 001D0150
    bool filterPush(ContactInfo* contact); // 001D05EC
    void executeGameWait(); // 001D0638
    void executeGndAttack(); // 001D1044
    void updateModel(); // 001D134C
    void calcLiftScale(); // 001D1598
    void enterGameWait(); // 001D15F4
    void enterGndAttack(); // 001D1A38
    bool onHit(ContactInfo* contact); // 001D1B04
    bool onContact(ContactInfo* contact); // 001D1DEC
    void enterMiniGame(); // 001D1600
    void executeMiniGame(); // 001D085C
    void enterFlow(); // 001D0668
    void executeFlow(); // 001D2830
    void enterWait(); // 001D0794
    void executeWait(); // 001D2A74
    void enterMove(); // 001D0674
    void executeMove(); // 001D289C
    void enterRun(); // 001D0588
    void executeRun(); // 001D2614
    void enterReaction(); // 001D1604
    void executeReaction(); // 001D0B14
    void enterFall(); // 001D063C
    void executeFall(); // 001D27C4
    void enterLifted(); // 001D1228
    void executeLifted(); // 001D0238
    void enterThrown(); // 001D12BC
    void executeThrown(); // 001D02E0
    void enterFlyAttack(); // 001D189C
    void executeFlyAttack(); // 001D0C54
    bool onGuardContact(ContactInfo* contact); // 003248F0
    bool isWallAhead(s32 angle, f32 distance); // 001CFA58
    bool updateAction(s32 action); // 001CFFF0
    s32 evaluateBranch(s32 branchNum, s32 branch); // 001D039C
    void setFlash(bool isOn); // 001D1B20
    void spawnGameKokko(s16 kind, bool isFalling); // 001D1BC4

    ActorModel* mKokkoModel; // 4F4
    Animator* mAnimator; // 4F8
    StateMachine<Kokko> mStateMachine; // 4FC
    GuardContact* mGuardContact; // 520
    HitInfo* mHitInfo; // 524
    KokkoContactDelegate mOwnContactDelegate; // 528
    KokkoContactDelegate mHitDelegate; // 538
    KokkoContactDelegate mPushFilter; // 548
    KokkoContactDelegate mGuardDelegate; // 558
    Animator* mColorAnimator; // 568
    CollisionShape* mShape; // 56C
    Collider* mCollider; // 570
    Shadow* mShadow; // 574
    u8 unk578; // 578
    u8 unk579; // 579
    u8 unk57A; // 57A
    u8 unk57B[0xd];
    u16 unk588; // 588
    u16 unk58A; // 58A
    f32 unk58C; // 58C
    sead::Vector3f mTouchPosition; // 590
    Timer mTimer; // 59C
    Timer mSpawnTimer; // 5A8
    s32 mPitch; // 5B4
    s32 mTargetAngle; // 5B8
    s32 mFleeAngle; // 5BC
    u16 mSwayTime; // 5C0
    u16 mTurnWait; // 5C2
    f32 mSpeed; // 5C4
    f32 mGroundHeight; // 5C8
    f32 mLiftScale; // 5CC
    f32 mFallScale; // 5D0
    u16 mAngryTimer; // 5D4
    u8 mDamageNum; // 5D6
    u8 mLevel; // 5D7
    u8 mGameStep; // 5D8
    bool mIsFlashing; // 5D9
    bool mIsFleeAngleNew; // 5DA
    bool mCanSwarm; // 5DB
    bool mIsAttackPhase2; // 5DC
    bool mHasHitWall; // 5DD
    bool mIsWingSoundPlayed; // 5DE
    KokkoKind mKind; // 5DF
    u8 mAttackerKind; // 5E0
    u8 unk5E1[0x3];
    TalkEvent* mTalkEvent; // 5E4
    KokkoTalker* mTalker; // 5E8
    KokkoActionDelegate mActionDelegate; // 5EC
    KokkoBranchDelegate mBranchDelegate; // 5FC
    s32 mRecordSeconds; // 60C
    sead::WFixedSafeString<16> mRecordCentiseconds; // 610
    s8 mTalkRequest; // 63C
    bool mHasGameTalk; // 63D
    bool mHasNoRecord; // 63E
    bool mTouchesPit; // 63F
};
