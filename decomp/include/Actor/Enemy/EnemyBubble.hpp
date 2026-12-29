#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyBubbleDelegate.hpp"
#include "Actor/Enemy/EnemyBubbleModelDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyBubble;
class EnemyDamage;
class EnemyParam;
class HitAttr;
class HitInfo;
struct S_00153C18;
struct S_00153D98;
struct S_C_006C7FAC_8FC;
struct S_C_006C7FAC_90C;

// 0x4 bytes, as far as is known
struct S_C_006C7FAC_8FC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C7FAC_90C
{
    u8 unk0[0x4];
};

// 0x934 bytes, as far as is known
struct S_00153C18
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x50c];
    s32 unk8F8; // 8F8
    u8 unk8FC[0x14];
    s8 unk910; // 910
    u8 unk911[0x1f];
    u8 unk930; // 930
    u8 unk931[0x3];
};

// 0x2e bytes, as far as is known
struct S_00153D98
{
    u8 unk0[0x2a];
    s16 unk2A; // 2A
    u16 unk2C; // 2C
};

// Flaming skull that bounces off walls. A tornado puts its fire out; it then hops away and lights up again after three hops.
// 0x934 bytes
class EnemyBubble : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
        cState_Tornado = 1,
        cState_Fall = 2,
        cState_Escape = 3,
        cState_Revival = 4,
        cState_Event = 5,
        cState_Reaction = 6,
        cState_Die = 7,
    };

    SEAD_RTTI_OVERRIDE(EnemyBubble, EnemyBase);
    EnemyBubble(ActorParam* param); // 00153D98
    ~EnemyBubble(); // 00154448
    virtual void calc(); // 00153A18 v1C
    virtual f32 getDamageRate(HitInfo* hit); // 0015375C v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0015395C v5C
    virtual void onFocusStart(); // 00153950 v6C
    virtual void onFocusEnd(); // 00153944 v70
    void enterMove(); // 001533B8
    void executeMove(); // 00153CB4
    void enterTornado(); // 00153874
    void executeTornado(); // 00153094
    void enterFall(); // 00153394
    void executeFall(); // 001531E0
    void enterEscape(); // 0015379C
    void executeEscape(); // 00152D40
    void enterRevival(); // 0015381C
    void executeRevival(); // 00152F90
    void enterEvent(); // 0015358C
    void executeEvent(); // 00152CD4
    void enterReaction(); // 0015390C
    void executeReaction(); // 00153408
    void enterDie(); // 00152F88
    void executeDie(); // 00153C08
    bool onCollide(ContactInfo* contact); // 00153C18
    bool filterHit(ContactInfo* contact); // 004F8200
    void updateOwnModel(); // 004F5BC8
    void updateFallHeight(); // 00153230
    bool updateHopHeight(); // 001535E4
    static f32 getFallHeight(f32 top, f32 bottom, f32 time, f32 startTime, f32 endTime); // 001534C0
    static f32 getRiseHeight(f32 top, f32 bottom, f32 time, f32 startTime, f32 endTime); // 00153528

    EnemyBubbleDelegate mCollideDelegate; // 8BC
    EnemyBubbleModelDelegate mUpdateModelDelegate; // 8CC
    EnemyBubbleDelegate mOwnHitFilterDelegate; // 8DC
    f32 mHopTime; // 8EC
    f32 mHopSpeed; // 8F0
    s32 mModelAngle; // 8F4
    s32 mBounceAngle; // 8F8
    u32 mTimer; // 8FC
    s32 mHopWaitFrames; // 900
    HitAttr* mBurningHitAttr; // 904
    HitAttr* mPutOutHitAttr; // 908
    StateMachine<EnemyBubble> mStateMachine; // 90C
    bool mHasBounced; // 930
    bool mIsCameraFocused; // 931
    u8 unk932[0x2];
};

extern sead::SafeString sEnemyBubbleMaterialAnimNames[1];
extern sead::SafeString sEnemyBubbleAnimNames[9];
extern EnemyParam sEnemyBubbleParam;
