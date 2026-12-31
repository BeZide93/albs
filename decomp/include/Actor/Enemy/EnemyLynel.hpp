#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyLynelDelegate.hpp"
#include "Actor/Enemy/EnemyLynelJointCallback.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// A Lynel: looks around, walks near its home and breathes fire at the player; one kind throws fire balls, too.
// 0x980 bytes
class EnemyLynel : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Find = 2,
        cState_Search = 3,
        cState_Fire = 4,
        cState_Blaze = 5,
        cState_Reaction = 6,
        cState_Die = 7,
    };

    SEAD_RTTI_OVERRIDE(EnemyLynel, EnemyBase);
    EnemyLynel(ActorParam* param); // 0012ABB8
    ~EnemyLynel(); // 0012B42C
    virtual void calc(); // 0012A57C v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0012A3DC v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0012A3B8 v60
    void enterWait(); // 00129C28
    void executeWait(); // 0012AB58
    void enterMove(); // 00129A64
    void executeMove(); // 0012AA00
    void enterFind(); // 001299C8
    void executeFind(); // 0012A924
    void enterSearch(); // 0012A124
    void executeSearch(); // 0012994C
    void enterFire(); // 004FABC4
    void executeFire(); // 0012A978
    void enterBlaze(); // 0012A0EC
    void executeBlaze(); // 0012953C
    void enterReaction(); // 0012A394
    void executeReaction(); // 00129CF4
    void enterDie(); // 001299C0
    void executeDie(); // 0012A858
    bool isWayBlocked(sead::Vector3f* target); // 00129460
    void lookAround(); // 00129D60
    void chooseState(); // 00129EE4
    bool findPlayer(); // 0012A134
    bool turnToTarget(bool isFast); // 0012A4C4
    bool onCollide(ContactInfo* contact); // 0012A868

    StateMachine<EnemyLynel> mStateMachine; // 8BC
    EnemyLynelDelegate mOwnCollisionDelegate; // 8E0
    EnemyLynelJointCallback mJointCallback; // 8F0
    sead::Vector3f mMouthPosition; // 90C
    sead::Vector3f mHomePosition; // 918
    s32 mNoseJoint; // 924
    s32 mMouthJoint; // 928
    f32 mSpeed; // 92C
    s32 mTargetAngle; // 930
    s32 mFirePitch; // 934
    s32 mTargetHeadAngle; // 938
    s32 mFireAngle; // 93C
    s32 unk940; // 940
    Timer unk944; // 944
    Timer mBlazeTimer; // 950
    Timer mLookTimer; // 95C
    Timer mStateTimer; // 968
    u8 mLookStep; // 974
    u8 mBlazeStep; // 975
    u8 unk976; // 976
    bool mSeesPlayer; // 977
    u8 unk978; // 978
    bool mHasFired; // 979
    bool mHasTurnedAtWall; // 97A
    bool mIsReacting; // 97B
    bool mThrowsFireBalls; // 97C
    u8 unk97D[0x3];
};
