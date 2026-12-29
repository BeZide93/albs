#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyGiiboDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class HitInfo;

// The nucleus of a Giibo (Gibo): its jelly swims ahead and it follows; it can only be hurt outside of the jelly.
// 0x914 bytes
class EnemyGiibo : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(EnemyGiibo, EnemyBase);
    EnemyGiibo(ActorParam* param); // 0012665C
    ~EnemyGiibo(); // 00126CAC
    virtual void calc(); // 00125C80 v1C
    virtual void postCalc(s32 result); // 001257AC v20
    virtual f32 getDamageRate(HitInfo* hit); // 00125A18 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00125C30 v5C
    bool isInJelly(bool checksHeight); // 0051D960
    bool isJellyMoving(); // 0051DA04
    sead::Vector3f* getJellyPosition(); // 0051DAA4
    void enterWait(); // 00125980
    void executeWait(); // 001263A0
    void enterMove(); // 001258F0
    void executeMove(); // 0012615C
    void enterReaction(); // 00125BCC
    void executeReaction(); // 001259E0
    void enterDie(); // 00125828
    void executeDie(); // 00125FE4
    void dieWithJelly(); // 00125A6C
    void freezeWithJelly(); // 001258CC
    bool filterPush(ContactInfo* contact); // 00125BD0
    bool onCollide(ContactInfo* contact); // 00126088

    StateMachine<EnemyGiibo> mStateMachine; // 8BC
    s32 mJellyId; // 8E0
    s32 mMoveAngle; // 8E4
    s32 mWaitFrames; // 8E8
    s32 mMoveFrames; // 8EC
    bool mIsUnited; // 8F0
    bool mWasInJelly; // 8F1
    u8 unk8F2[0x2];
    EnemyGiiboDelegate mOwnPushFilterDelegate; // 8F4
    EnemyGiiboDelegate mOwnCollisionDelegate; // 904
};
