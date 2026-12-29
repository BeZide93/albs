#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyDeadRockDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Collision/CollisionBody.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyDeadRock;
class HitAttr;
class HitInfo;
struct S_0020695C;
struct S_00206FBC;
struct S_C_006D2764_8BC;
struct S_C_006D2764_900;
struct S_C_006D2764_920;

// 0x4 bytes, as far as is known
struct S_C_006D2764_8BC
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_0020695C
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_006D2764_920
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D2764_900
{
    u8 unk0[0x4];
};

// 0x2e bytes, as far as is known
struct S_00206FBC
{
    u8 unk0[0x2a];
    u16 unk2A; // 2A
    u16 unk2C; // 2C
};

// Turns to stone when it is hit; then it stands still for 300 frames, and only the hammer and bombs break it.
// 0x9a4 bytes
class EnemyDeadRock : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_Kyorokyoro = 1,
        cState_Walk = 2,
        cState_Stop = 3,
        cState_Reaction = 4,
        cState_Die = 5,
        cState_PetrifactionStart = 6,
        cState_PetrifactionStop = 7,
        cState_PetrifactionShake = 8,
        cState_PetrifactionRevive = 9,
        cState_Turn = 10,
        cState_UniqueDie = 11,
    };

    SEAD_RTTI_OVERRIDE(EnemyDeadRock, EnemyBase);
    EnemyDeadRock(ActorParam* param); // 00206FBC
    ~EnemyDeadRock(); // 00207898
    virtual void calc(); // 00206A54 v1C
    virtual void postCalc(s32 result); // 00205D20 v20
    virtual f32 getDamageRate(HitInfo* hit); // 002063A4 v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00206908 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00206780 v60
    void enterWait(); // 00205F1C
    void executeWait(); // 00206E20
    void enterKyorokyoro(); // 0020658C
    void executeKyorokyoro(); // 002063D8
    void enterWalk(); // 00205F48
    void executeWalk(); // 00206E44
    void enterStop(); // 00205DFC
    void executeStop(); // 00206D90
    void enterReaction(); // 002063FC
    void executeReaction(); // 00206018
    void enterDie(); // 00205DF4
    void executeDie(); // 00206D18
    void enterPetrifactionStart(); // 0020673C
    void executePetrifactionStart(); // 0020661C
    void enterPetrifactionStop(); // 002066CC
    void executePetrifactionStop(); // 0020659C
    void enterPetrifactionShake(); // 00206718
    void executePetrifactionShake(); // 002065C8
    void enterPetrifactionRevive(); // 002068A8
    void executePetrifactionRevive(); // 0020664C
    void enterTurn(); // 00205E38
    void executeTurn(); // 00206DB8
    void enterUniqueDie(); // 0020643C
    void executeUniqueDie(); // 002060E8
    bool onCollide(ContactInfo* contact); // 002069FC
    bool filterPush(ContactInfo* contact); // 00206D28

    StateMachine<EnemyDeadRock> mStateMachine; // 8BC
    EnemyDeadRockDelegate mOwnCollisionDelegate; // 8E0
    sead::Vector3f mWallNormalSum; // 8F0
    s32 mWalkDuration; // 8FC
    s32 mWalkTime; // 900
    s8 mDirection; // 904
    bool mHasHitWall; // 905
    u8 unk906[0x2];
    s32 mTargetAngle; // 908
    s32 mSpinDeceleration; // 90C
    u8 mShakeCount; // 910
    u8 mWallHitCount; // 911
    s16 mHitWaitFrames; // 912
    s32 mPetrifiedFrames; // 914
    bool mIsSpinning; // 918
    u8 unk919[0x3];
    HitAttr* mPetrifiedHitAttr; // 91C
    Timer mDieTimer; // 920
    Timer mDieTurnTimer; // 92C
    s32 mDieStartAngle; // 938
    sead::Vector3f mDieVelocity; // 93C
    CollisionShape* mPetrifiedShape; // 948
    CollisionBody mPetrifiedBody; // 94C
    EnemyDeadRockDelegate mOwnPushFilterDelegate; // 994
};

void spawnEnemyDeadRock(sead::Vector3f* position, s16 kind); // 0020695C
f32 func_00205F20(s32 a0, s32 a1, s32 a2, s32 a3); // 00205F20

extern s32 sEnemyDeadRockTurnStep;
