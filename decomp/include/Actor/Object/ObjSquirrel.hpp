#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjSquirrelJointCallback.hpp"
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
class ObjSquirrel;
struct S_ObjSquirrel_41C;
struct S_ObjSquirrel_44C;
struct S_ObjSquirrel_464;
struct S_ObjSquirrel_468;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjSquirrel_41C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSquirrel_468
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjSquirrel_44C
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_ObjSquirrel_464
{
    u8 unk0[0x3c];
    f32 unk3C; // 3C
};

// The squirrel of the fields. In the battles of StreetPass and Shadow Link it keeps away from the fighters.
// 0x4cc bytes
class ObjSquirrel : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Search = 1,
        cState_Walk = 2,
        cState_Escape = 3,
        cState_OutScreen = 4,
        cState_RailMove = 5,
        cState_Return = 6,
        cState_BattleWait = 7,
        cState_BattleWalk = 8,
        cState_BattleEscape = 9,
    };

    SEAD_RTTI_OVERRIDE(ObjSquirrel, Actor);
    ObjSquirrel(ActorParam* param); // 00196914
    ~ObjSquirrel(); // 001973CC
    virtual void calc(); // 0019658C v1C
    virtual bool isInRange(); // 00196540 v34
    void enterWait(); // 001958EC
    void playAnim(s32 anim); // 00196330
    void executeWait(); // 001967EC
    void enterSearch(); // 00196328
    void executeSearch(); // 0019579C
    void enterWalk(); // 0019594C
    void executeWalk(); // 001968A4
    void enterEscape(); // 00195F74
    void executeEscape(); // 00195868
    void enterOutScreen(); // 0019629C
    void executeOutScreen(); // 00195B44
    void enterRailMove(); // 00196264
    void executeRailMove(); // 00195968
    void enterReturn(); // 00195FA4
    void executeReturn(); // 001956E8
    void enterBattleWait(); // 001963F4
    void executeBattleWait(); // 00195C34
    void enterBattleWalk(); // 00196450
    void executeBattleWalk(); // 00195DB4
    void enterBattleEscape(); // 00196584
    void executeBattleEscape(); // 00196024
    void leaveWhenOutOfView(); // 0019586C

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mSubAnimator; // 414
    Shadow* mShadow; // 418
    StateMachine<ObjSquirrel> mStateMachine; // 41C
    u8 mKind; // 440
    u8 unk441[0x3];
    s32 mStep; // 444
    u32 mWaitTime; // 448
    u32 mWaitCount; // 44C
    f32 unk450; // 450
    f32 unk454; // 454
    f32 unk458; // 458
    s32 mTargetAngle; // 45C
    CollisionShape* mShape; // 460
    Collider* mCollider; // 464
    Timer mOutScreenTimer; // 468
    sead::Vector3f mRailStart; // 474
    f32 mRailLength; // 480
    sead::Vector3f mReturnStart; // 484
    f32 mReturnDistance; // 490
    ObjSquirrelJointCallback mJointCallback; // 494
};

extern sead::SafeString sObjSquirrelHeadJointName;
extern sead::SafeString sObjSquirrelBodyJointName;
extern sead::SafeString sObjSquirrelAnimNames[4];
