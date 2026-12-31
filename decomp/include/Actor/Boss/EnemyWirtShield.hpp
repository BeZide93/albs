#pragma once

#include "Actor/Boss/EnemyWirtShieldDelegate.hpp"
#include "Actor/Boss/EnemyWirtShieldJointCallback.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyWirtBody;
class EnemyWirtShield;
class HitAttr;
struct S_00229DEC;
struct S_00229DEC_CB4;
struct S_002BDDA4;
struct S_002BDE2C;
struct S_C_006DB7C8_8BC;
struct S_C_006DB7C8_8C8;
struct S_C_006DB7C8_8D4;
struct S_C_006DB7C8_8DC;
struct S_C_006DB7C8_93C;

// 0x4 bytes, as far as is known
struct S_00229DEC_CB4
{
    u8 unk0[0x4];
};

// 0xe0 bytes, as far as is known
struct S_C_006DB7C8_8C8
{
    u8 unk0[0xd8];
    sead::SafeString unkD8; // D8
};

// 0x4 bytes, as far as is known
struct S_C_006DB7C8_8BC
{
    u8 unk0[0x4];
};

// 0x8e0 bytes, as far as is known
struct S_002BDE2C
{
    u8 unk0[0x8bc];
    StateMachine<EnemyWirtShield> unk8BC; // 8BC
};

// 0x4 bytes, as far as is known
struct S_C_006DB7C8_93C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006DB7C8_8DC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006DB7C8_8D4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002BDDA4
{
    s32* unk0; // 0
};

// 0xcb8 bytes, as far as is known
struct S_00229DEC
{
    u8 unk0[0xcb4];
    S_00229DEC_CB4* unkCB4; // CB4
};

// One of the small ones that protect Arrghus: a hookshot pulls it away from the body, and then it can be hurt.
// 0x960 bytes
class EnemyWirtShield : public EnemyBase
{
public:
    enum State {
        cState_Hide = 0,
        cState_Appear = 1,
        cState_Wait = 2,
        cState_ShotReady = 3,
        cState_Shooting = 4,
        cState_ShotBack = 5,
        cState_Hookshot = 6,
        cState_PullWait = 7,
        cState_PullBack = 8,
        cState_ReturnTarget = 9,
        cState_Reaction = 10,
        cState_Die = 11,
    };

    SEAD_RTTI_OVERRIDE(EnemyWirtShield, EnemyBase);
    EnemyWirtShield(ActorParam* param); // 002BE030
    ~EnemyWirtShield(); // 002BE8AC
    virtual void calc(); // 002BD860 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002BD4C0 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002BD498 v60
    EnemyWirtBody* getBody(); // 002BDDA4
    void enterHide(); // 002BC930
    void executeHide(); // 002BDE64
    void exitHide(s32 next); // 002BC7A4
    void enterAppear(); // 002BD070
    void executeAppear(); // 002BC5AC
    void exitAppear(s32 next); // 002BD05C
    void enterWait(); // 002BC9C8
    void executeWait(); // 002BDEBC
    void enterShotReady(); // 002BD42C
    void executeShotReady(); // 002BCF24
    void enterShooting(); // 002BD27C
    void executeShooting(); // 002BCCBC
    void enterShotBack(); // 002BD2D4
    void executeShotBack(); // 002BCD98
    void enterHookshot(); // 002BD150
    void executeHookshot(); // 002BC7F8
    void enterPullWait(); // 002BD210
    void executePullWait(); // 002BCC2C
    void enterPullBack(); // 002BD17C
    void executePullBack(); // 002BC9F4
    void enterReturnTarget(); // 002BD45C
    void executeReturnTarget(); // 002BD304
    void enterReaction(); // 002BD278
    void executeReaction(); // 002BCC84
    void enterDie(); // 002BC79C
    void executeDie(); // 002BDD6C
    void turnToPlayer(); // 002BC6B0
    bool shoot(); // 002BC580
    bool onContact(ContactInfo* contact); // 002BDE2C

    StateMachine<EnemyWirtShield> mStateMachine; // 8BC
    EnemyWirtShieldJointCallback mJointCallback; // 8E0
    HitAttr* mPulledHitAttr; // 91C
    sead::Vector3f mTargetPosition; // 920
    EnemyWirtShieldDelegate mOwnContactDelegate; // 92C
    Timer mTimer; // 93C
    s32 mWobbleTimer; // 948
    xlink::HandleELink mEffect; // 94C
    f32 mEffectScale; // 954
    s32 mEffectState; // 958
    bool mIsVulnerable; // 95C
    u8 unk95D[0x3];
};
