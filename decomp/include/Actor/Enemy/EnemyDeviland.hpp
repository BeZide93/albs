#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDevilandDelegate.hpp"
#include "Actor/Enemy/EnemyDevilandSandDiver.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;

// Devalant: it hides in the sand; the ones with mArgs[1] 1 shoot, the ones with mArgs[2] 0 are the big ones.
// 0x998 bytes
class EnemyDeviland : public EnemyBase
{
public:
    enum State {
        cState_Standby = 0,
        cState_Wait = 1,
        cState_DiveGround = 2,
        cState_Hide = 3,
        cState_AppearReady = 4,
        cState_Appear = 5,
        cState_Fire = 6,
        cState_InSandPillar = 7,
        cState_OnSandPillar = 8,
        cState_Fall = 9,
        cState_Struggle = 10,
        cState_StruggleDown = 11,
        cState_Reaction = 12,
        cState_Die = 13,
    };

    SEAD_RTTI_OVERRIDE(EnemyDeviland, EnemyBase);
    EnemyDeviland(ActorParam* param); // 0021219C
    ~EnemyDeviland(); // 00212AAC
    virtual void init(); // 00210D08 v14
    virtual bool preCalc(); // 00210D50 v18
    virtual void calc(); // 00211CF4 v1C
    virtual f32 getAttackRate(bool isFirst); // 00531490 v50
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00211890 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00211874 v60
    void enterDie(); // 00210DB8
    void executeReaction(); // 00210F14
    void executeStruggle(); // 00210F4C
    void enterReaction(); // 00211248
    void executeStruggleDown(); // 002112C4
    void pushShadowLink(); // 00211328
    void turnToPlayer(); // 00211574
    void exitStruggleDown(s32 next); // 0021181C
    void enterStruggleDown(); // 00211858
    void executeDie(); // 00211F0C
    void enterStandby(); // 003C25F0
    void executeStandby(); // 00210E24
    void exitStandby(s32 next); // 00211230
    void enterWait(); // 00210ECC
    void executeWait(); // 0021214C
    void enterDiveGround(); // 00211524
    void executeDiveGround(); // 00210FB4
    void exitDiveGround(s32 next); // 00211510
    void enterHide(); // 00210EA0
    void executeHide(); // 00212108
    void exitHide(s32 next); // 00210E5C
    void enterAppearReady(); // 00211714
    void executeAppearReady(); // 002111B0
    void exitAppearReady(s32 next); // 00211704
    void enterAppear(); // 00211050
    void executeAppear(); // 00210D54
    void exitAppear(s32 next); // 0021103C
    void enterFire(); // 00210E90
    void executeFire(); // 00211F44
    void exitFire(s32 next); // 00210E50
    void enterInSandPillar(); // 00211838
    void executeInSandPillar(); // 00211244
    void exitInSandPillar(s32 next); // 00211814
    void enterOnSandPillar(); // 00211848
    void executeOnSandPillar(); // 0021127C
    void exitOnSandPillar(s32 next); // 00211818
    void enterFall(); // 00210E6C
    void executeFall(); // 00211F1C
    void enterStruggle(); // 0021124C
    bool onCollide(ContactInfo* contact); // 00211B00

    StateMachine<EnemyDeviland> mStateMachine; // 8BC
    EnemyDevilandSandDiver mSandDiver; // 8E0
    u8 unk958[0x4];
    bool mIsShooter; // 95C
    u8 unk95D[0x3];
    s32 mSandPillarId; // 960
    s32 mShadowLinkId; // 964
    s32 mMouthJoint; // 968
    s32 mShotNum; // 96C
    Timer mWaitTimer; // 970
    EnemyDevilandDelegate mCollideDelegate; // 97C
    xlink::HandleELink mEffect; // 98C
    bool mIsCrossBattle; // 994
    u8 unk995[0x3];
};
