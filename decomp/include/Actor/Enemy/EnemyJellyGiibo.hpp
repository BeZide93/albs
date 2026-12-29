#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyJellyGiiboDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class HitInfo;

// The jelly of a Giibo, made by its nucleus.
// 0x920 bytes
class EnemyJellyGiibo : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(EnemyJellyGiibo, EnemyBase);
    EnemyJellyGiibo(ActorParam* param); // 002AA6D4
    ~EnemyJellyGiibo(); // 002AAD64
    virtual void calc(); // 002AA124 v1C
    virtual void postCalc(s32 result); // 002A9AB8 v20
    virtual f32 getDamageRate(HitInfo* hit); // 002A9D70 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002A9EA8 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002A9E88 v60
    bool hasNucleus(bool checksHeight); // 005427C4
    void enterWait(); // 002A9CAC
    void executeWait(); // 002AA5F0
    void enterMove(); // 002A9BD8
    void executeMove(); // 002AA4C8
    void enterReaction(); // 002A9E24
    void executeReaction(); // 002A9D38
    void enterDie(); // 002A9B34
    void executeDie(); // 002AA2E8
    void getNucleusPosition(sead::Vector3f* position); // 00542868
    static void spawn(sead::Vector3f* position, s32* nucleusId); // 002AA08C
    bool filterPush(ContactInfo* contact); // 002A9E28
    bool onCollide(ContactInfo* contact); // 002AA3F4
    void dieWithNucleus(); // 002A9934

    StateMachine<EnemyJellyGiibo> mStateMachine; // 8BC
    s32 mNucleusId; // 8E0
    Timer mWaitTimer; // 8E4
    s32 mTargetAngle; // 8F0
    s32 mMoveAngle; // 8F4
    s32 mMoveFrames; // 8F8
    bool mWasHurt; // 8FC
    bool mIsUnited; // 8FD
    bool mHadNucleus; // 8FE
    bool mIsNucleusFrozen; // 8FF
    EnemyJellyGiiboDelegate mOwnPushFilterDelegate; // 900
    EnemyJellyGiiboDelegate mOwnCollisionDelegate; // 910
};
