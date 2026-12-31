#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKodongoDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyKodongo;
class EnemyParam;
struct S_001A6E30;
struct S_001A7F24;
struct S_001A82F8;
struct S_005287F4;
struct S_005287F4_;
struct S_005287F4__;
struct S_C_006CE718_8BC;
struct S_C_006CE718_8E8;
struct S_C_006CE718_8F4;
struct S_C_006CE718_900;
struct S_C_006CE718_90C;

// 0x3ec bytes, as far as is known
struct S_001A6E30
{
    u8 unk0[0x54];
    u16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x100];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
};

// 0x4 bytes, as far as is known
struct S_C_006CE718_8BC
{
    u8 unk0[0x4];
};

// 0x938 bytes, as far as is known
struct S_001A7F24
{
    u8 unk0[0x3e8];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x52c];
    s32 unk918; // 918
    u8 unk91C[0x18];
    u8 unk934; // 934
    u8 unk935[0x3];
};

// 0x4 bytes, as far as is known
struct S_005287F4_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_005287F4__
{
    s32 unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_005287F4
{
    f32 unk0; // 0
    sead::Vector3f unk4; // 4
    sead::Vector3f unk10; // 10
};

// 0x4 bytes, as far as is known
struct S_C_006CE718_90C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE718_900
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE718_8F4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE718_8E8
{
    u8 unk0[0x4];
};

// 0x54 bytes, as far as is known
struct S_001A82F8
{
    u8 unk0[0x20];
    s32 unk20; // 20
    u8 unk24[0x2c];
    s16 unk50; // 50
    u8 unk52[0x2];
};

// Lizard that walks along the four directions and breathes fire at the player.
// 0x970 bytes
class EnemyKodongo : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Move = 1,
        cState_ToPlayer = 2,
        cState_ToPlayerEd = 3,
        cState_FireSt = 4,
        cState_Fire = 5,
        cState_FireEd = 6,
        cState_Reaction = 7,
        cState_Die = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyKodongo, EnemyBase);
    EnemyKodongo(ActorParam* param); // 001A82F8
    ~EnemyKodongo(); // 001A8B30
    virtual void calc(); // 001A7DF4 v1C
    virtual void postCalc(s32 result); // 001A70CC v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001A7D74 v5C
    void enterWait(); // 001A7490
    void executeWait(); // 001A82B0
    void enterMove(); // 001A73C4
    void executeMove(); // 001A80F4
    void exitMove(s32 next); // 001A72A4
    void enterToPlayer(); // 001A7A90
    void executeToPlayer(); // 001A75E4
    void enterToPlayerEd(); // 001A7B30
    void executeToPlayerEd(); // 001A77B8
    void enterFireSt(); // 001A7764
    void executeFireSt(); // 001A7090
    void enterFire(); // 001A72C4
    void executeFire(); // 001A8024
    void exitFire(s32 next); // 001A7258
    void enterFireEd(); // 001A76B8
    void executeFireEd(); // 001A701C
    void exitFireEd(s32 next); // 001A7650
    void enterReaction(); // 001A7A8C
    void executeReaction(); // 001A7574
    void enterDie(); // 001A71A0
    void executeDie(); // 001A7F14
    bool isWallAhead(); // 001A6E30
    void chooseDirection(); // 001A6F14
    f32 updateFireShape(bool isEnding); // 001A786C
    void updateFireEffect(xlink::HandleELink* effect); // 001A7B50
    bool onCollide(ContactInfo* contact); // 001A7F24
    bool onFireContact(ContactInfo* contact); // 001A71A8
    bool canFireAtPlayer(); // 005285A4
    f32 getFireReach(sead::Vector3f* position, bool isPitched); // 00528734
    f32 checkFireReach(f32* playerReach, s32* angleY, s32* angleX); // 005287F4

    StateMachine<EnemyKodongo> mStateMachine; // 8BC
    CollisionShape* mFireShape; // 8E0
    Collider* mFireCollider; // 8E4
    Timer mStateTimer; // 8E8
    Timer mTurnTimer; // 8F4
    Timer mTurnBackTimer; // 900
    Timer mAttackWaitTimer; // 90C
    s32 mTurnSpeed; // 918
    s32 mFirePitch; // 91C
    s32 mTargetAngle; // 920
    s8 mDirection; // 924
    u8 unk925[0x3];
    f32 mFireLength; // 928
    s32 mFireFrames; // 92C
    s32 mMouthJoint; // 930
    bool mIsTouchingWall; // 934
    bool mWasTouchingWall; // 935
    bool mHasFired; // 936
    bool mAimsAtPlayer; // 937
    bool mHasFireHit; // 938
    bool mFiresAfterReaction; // 939
    u8 unk93A[0x2];
    EnemyKodongoDelegate mOwnCollisionDelegate; // 93C
    EnemyKodongoDelegate mFireDelegate; // 94C
    f32 mFireReach; // 95C
    xlink::HandleELink mBreathEffect; // 960
    xlink::HandleELink mBreathEndEffect; // 968
};

extern s32 sEnemyKodongoPitchMax;
extern s32 sEnemyKodongoSightAngle;
extern sead::SafeString sEnemyKodongoAnimNames[13];
extern f32 sEnemyKodongoFireWidth;
extern f32 sEnemyKodongoFireHeight;
extern f32 sEnemyKodongoFireLength;
extern EnemyParam sEnemyKodongoParam;
