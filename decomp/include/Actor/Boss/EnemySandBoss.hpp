#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Boss/EnemySandBossDelegate.hpp"
#include "Actor/Boss/EnemySandBossEvent.hpp"
#include "Actor/Boss/SandBossPhase.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "Math/Vector.hpp"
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
class Rail;

// Moves under the sand along the points of a rail and comes up near the player; from its second phase on it creates children, in the last one it shoots a beam.
// 0xb04 bytes
class EnemySandBoss : public EnemyBase
{
public:
    enum State {
        cState_Stay = 0,
        cState_EntryMoveGround = 1,
        cState_Entry = 2,
        cState_EntryWait = 3,
        cState_EntryDiveGround = 4,
        cState_Wait = 5,
        cState_CreateChildStart = 6,
        cState_CreateChild = 7,
        cState_CreateChildEnd = 8,
        cState_ChargeStart = 9,
        cState_Charge = 10,
        cState_BeamStart = 11,
        cState_Beam = 12,
        cState_BeamEnd = 13,
        cState_Stun = 14,
        cState_DiveGroundStart = 15,
        cState_DiveGround = 16,
        cState_MoveGround = 17,
        cState_StayInGround = 18,
        cState_Appear = 19,
        cState_AppearEnd = 20,
        cState_DemoAppear = 21,
        cState_DemoAppearEnd = 22,
        cState_Reaction = 23,
        cState_Die = 24,
    };

    SEAD_RTTI_OVERRIDE(EnemySandBoss, EnemyBase);
    EnemySandBoss(ActorParam* param); // 0022141C
    ~EnemySandBoss(); // 0022268C
    virtual void init(); // 0021EE24 v14
    virtual bool preCalc(); // 0021EE28 v18
    virtual void calc(); // 00220F20 v1C
    virtual void postCalc(s32 result); // 0021EF8C v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00220C70 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00220B78 v60
    void updateAngle(); // 0021F564
    void updateBeam(); // 00220964
    void updateHittable(s32 state); // 00220AE0
    void updateKnockBackAnim(s32 state); // 00220BD0
    void enterStay(); // 0021F260
    void executeStay(); // 00221318
    void exitStay(s32 next); // 0021F220
    void enterEntryMoveGround(); // 002208B4
    void executeEntryMoveGround(); // 002204B8
    void enterEntry(); // 0021F848
    void executeEntry(); // 0021ED80
    void exitEntry(s32 next); // 0021F844
    void enterEntryWait(); // 0036C070
    void executeEntryWait(); // 0021F810
    void enterEntryDiveGround(); // 00220848
    void executeEntryDiveGround(); // 0022041C
    void enterWait(); // 0021F358
    void executeWait(); // 002213D0
    void enterCreateChildStart(); // 00220930
    void executeCreateChildStart(); // 00220608
    void enterCreateChild(); // 002205B0
    void executeCreateChild(); // 0021FB9C
    void enterCreateChildEnd(); // 002206E8
    void executeCreateChildEnd(); // 0021FF08
    void enterChargeStart(); // 00220550
    void executeChargeStart(); // 0021FB54
    void enterCharge(); // 0021FAC8
    void executeCharge(); // 0021EF14
    void exitCharge(s32 next); // 0021FA40
    void enterBeamStart(); // 0021FEE8
    void executeBeamStart(); // 0021F7A8
    void enterBeam(); // 0021F228
    void executeBeam(); // 002212B8
    void exitBeam(s32 next); // 0021F210
    void enterBeamEnd(); // 0021FCCC
    void executeBeamEnd(); // 0021F064
    void enterStun(); // 0021F318
    void executeStun(); // 00221378
    void exitStun(s32 next); // 0021F224
    void enterDiveGroundStart(); // 00220780
    void executeDiveGroundStart(); // 002203EC
    void exitDiveGroundStart(s32 next); // 0022077C
    void enterDiveGround(); // 002200A4
    void executeDiveGround(); // 0021F9A8
    void exitDiveGround(s32 next); // 0021FFCC
    void enterMoveGround(); // 00220104
    void executeMoveGround(); // 0021FAE8
    void exitMoveGround(s32 next); // 0021FFD0
    void enterStayInGround(); // 0022062C
    void executeStayInGround(); // 0021FCF0
    void enterAppear(); // 0021FA4C
    void executeAppear(); // 0021EE2C
    void exitAppear(s32 next); // 0021FA3C
    void enterAppearEnd(); // 0021FDFC
    void executeAppearEnd(); // 0021F778
    void exitAppearEnd(s32 next); // 0021FDF8
    void enterDemoAppear(); // 0021FFF0
    void executeDemoAppear(); // 0021F88C
    void enterDemoAppearEnd(); // 0022066C
    void executeDemoAppearEnd(); // 0021FD94
    void enterReaction(); // 0021FCEC
    void executeReaction(); // 0021F4A8
    void enterDie(); // 0021F088
    void executeDie(); // 00221234
    s32 chooseNextPoint(bool isFighting); // 002201E4
    void startDie(); // 00220F08
    bool onHit(ContactInfo* contact); // 0021ED2C
    bool onBeamHit(ContactInfo* contact); // 0021FD20
    bool filterHit(ContactInfo* contact); // 0021F20C
    bool onCollide(ContactInfo* contact); // 00220F1C

    ActorHeap mAnimHeap; // 8BC
    StateMachine<EnemySandBoss> mStateMachine; // 8C0
    SandBossPhase mPhase; // 8E4
    u8 unk8E5[0x3];
    EnemySandBossEvent mBossEvent; // 8E8
    CollisionShape* mBeamShape; // 9F0
    Collider* mBeamAttack; // 9F4
    CollisionShape* mWallShape; // 9F8
    CollisionBody* mWallBody; // 9FC
    Rail* mFightRail; // A00
    Rail* mRoamRail; // A04
    s32 mFightPointNum; // A08
    s32 mPoint; // A0C
    s32 mNextPoint; // A10
    sead::Vector3f mTargetPosition; // A14
    sead::Vector3f mMoveDirection; // A20
    f32 unkA2C; // A2C
    f32 unkA30; // A30
    f32 unkA34; // A34
    s32 mRotorJoint; // A38
    sead::Vector3f mRotorPosition; // A3C
    s32 mBeamPitch; // A48
    f32 mBeamLength; // A4C
    HitAttr* mBeamHitAttr; // A50
    f32 mUpperHeight; // A54
    f32 mLowerHeight; // A58
    sead::Vector3f mCameraTarget; // A5C
    Timer mStateTimer; // A68
    Timer mHurtTimer; // A74
    Timer mBeamTimer; // A80
    sead::BoundBox3f mChildArea; // A8C
    sead::Vector3f mStartBodyOffset; // AA4
    s32 mRoundStartLife; // AB0
    s32 mCreatedChildNum; // AB4
    s32 mHandJoint; // AB8
    EnemySandBossDelegate mBeamDelegate; // ABC
    EnemySandBossDelegate mHurtDelegate; // ACC
    EnemySandBossDelegate mCollideDelegate; // ADC
    EnemySandBossDelegate mFilterDelegate; // AEC
    bool mIsHurt; // AFC
    bool mHasEndedRoaming; // AFD
    bool mRestoresLife; // AFE
    bool mChangesPhase; // AFF
    bool mThrowsRight; // B00
    bool mTurnsBeamBack; // B01
    bool mDivesAfterReaction; // B02
    u8 unkB03[0x1];
};
