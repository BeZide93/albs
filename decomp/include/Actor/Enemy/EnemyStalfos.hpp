#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyStalfosDelegate.hpp"
#include "Actor/Enemy/EnemyStalfosJointCallback.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyParam;
class EnemyStalfos;
struct S_001B3C90;
struct S_C_006CEC90_8BC;
struct S_C_006CEC90_908;

// 0x4 bytes, as far as is known
struct S_C_006CEC90_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CEC90_908
{
    u8 unk0[0x4];
};

// 0x2e bytes, as far as is known
struct S_001B3C90
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
    u16 unk2C; // 2C
};

// Skeleton that jumps away from sword swings; the red kind throws bones.
// 0x94c bytes
class EnemyStalfos : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_BornAfter = 1,
        cState_Walk = 2,
        cState_Run = 3,
        cState_Escape = 4,
        cState_EscapeLand = 5,
        cState_Throw = 6,
        cState_EventWait = 7,
        cState_Event = 8,
        cState_Reaction = 9,
        cState_Die = 10,
        cState_WakeUp = 11,
        cState_Fall = 12,
    };

    SEAD_RTTI_OVERRIDE(EnemyStalfos, EnemyBase);
    EnemyStalfos(ActorParam* param); // 001B3C90
    ~EnemyStalfos(); // 001B4580
    virtual void calc(); // 001B305C v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001B302C v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001B2F68 v60
    virtual void onFocusStart(); // 001B3020 v6C
    virtual void onFocusEnd(); // 001B3014 v70
    void enterWait(); // 001B2734
    void executeWait(); // 001B369C
    void enterBornAfter(); // 001B2E28
    void executeBornAfter(); // 001B296C
    void enterWalk(); // 001B278C
    void executeWalk(); // 001B3970
    void enterRun(); // 001B26E4
    void executeRun(); // 001B33FC
    void enterEscape(); // 001B2C60
    void executeEscape(); // 001B2424
    void enterEscapeLand(); // 001B2EA4
    void executeEscapeLand(); // 001B2AF8
    void enterThrow(); // 001B2ACC
    void executeThrow(); // 001B2130
    void enterEventWait(); // 001B2E68
    void executeEventWait(); // 001B2A50
    void enterEvent(); // 001B2A74
    void executeEvent(); // 001B20E8
    void enterReaction(); // 001B2E24
    void executeReaction(); // 001B280C
    void enterDie(); // 001B26DC
    void executeDie(); // 001B33EC
    void enterWakeUp(); // 001B2DAC
    void executeWakeUp(); // 001B2660
    void enterFall(); // 001B26F4
    void executeFall(); // 001B3660
    bool onAttackContact(ContactInfo* contact); // 001B23F0

    StateMachine<EnemyStalfos> mStateMachine; // 8BC
    sead::Vector3f mTarget; // 8E0
    f32 mJumpSpeed; // 8EC
    f32 mJumpRate; // 8F0
    f32 mJumpStartHeight; // 8F4
    EnemyStalfosJointCallback mJointCallback; // 8F8
    s32 mStep; // 908
    f32 mSpeed; // 90C
    bool mIsFocused; // 910
    u8 unk911[0x3];
    f32 mJumpGroundHeight; // 914
    u16 mEscapeWaitFrames; // 918
    u8 unk91A[0x2];
    sead::Vector3f mSweepStart; // 91C
    sead::Vector3f mSweepEnd; // 928
    EnemyStalfosDelegate mAttackDelegate; // 934
    s32 mShadowTimer; // 944
    u16 mFallFrames; // 948
    u8 unk94A[0x2];
};

extern s32 cActorId_EnemyGibdo;
extern s32 sEnemyStalfosSightAngle;
extern s32 sEnemyStalfosLookTurnSpeed;
extern s32 sEnemyStalfosWalkTurnSpeed;
extern sead::SafeString sEnemyStalfosAnimNames[11];
extern sead::Vector3f sEnemyStalfosExtraSphereOffset;
extern EnemyParam sEnemyStalfosParam;
