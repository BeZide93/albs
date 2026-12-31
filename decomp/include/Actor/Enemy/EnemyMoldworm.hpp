#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyMoldwormDamage.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class EnemyDamage;
class EnemyMoldworm;
class EnemyMoldwormSegment;
class EnemyParam;
struct S_0021ACB8;
struct S_0021AE78;
struct S_0021AE78_510;
struct S_0021B518;
struct S_0021B518_1378;
struct S_0021B518_1378_20;
struct S_0021B638;
struct S_0021B638_1354;
struct S_0021BA8C;
struct S_0021BC14;
struct S_0021C338;
struct S_0021C358;
struct S_0021C358_1360;
struct S_0021C400;
struct S_C_006D332C_134C;
struct S_C_006D332C_8BC;
struct S_C_006D332C_AE8;
class Shadow;
namespace xlink { class EventELink; }
namespace xlink { class UserInstanceELink; }

// 0x1378 bytes, as far as is known
struct S_0021ACB8
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
    u8 unk5A0[0xd88];
    f32 unk1328; // 1328
    f32 unk132C; // 132C
    u8 unk1330[0x20];
    s32 unk1350; // 1350
    s32 unk1354; // 1354
    s32 unk1358; // 1358
    f32 unk135C; // 135C
    s32 unk1360; // 1360
    s32 unk1364; // 1364
    f32 unk1368; // 1368
    s32 unk136C; // 136C
    u8 unk1370[0x4];
    u8 unk1374; // 1374
    u8 unk1375[0x3];
};

// 0x1378 bytes, as far as is known
struct S_0021AE78
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x120];
    s16 unk508; // 508
    u8 unk50A[0x6];
    S_0021AE78_510* unk510; // 510
    u8 unk514[0x3a8];
    StateMachine<EnemyMoldworm> unk8BC; // 8BC
    u8 unk8E0[0xa48];
    f32 unk1328; // 1328
    f32 unk132C; // 132C
    u8 unk1330[0x45];
    u8 unk1375; // 1375
    u8 unk1376; // 1376
    u8 unk1377[0x1];
};

// 0x5 bytes, as far as is known
struct S_0021AE78_510
{
    u8 unk0[0x4];
    u8 unk4; // 4
};

// 0x1380 bytes, as far as is known
struct S_0021B638
{
    u8 unk0[0x344];
    xlink::UserInstanceELink* unk344; // 344
    u8 unk348[0xfbc];
    sead::Vector3f unk1304; // 1304
    u8 unk1310[0x44];
    S_0021B638_1354* unk1354; // 1354
    s32 unk1358; // 1358
    u8 unk135C[0x1c];
    xlink::EventELink* unk1378; // 1378
    xlink::EventELink* unk137C; // 137C
};

// 0x136c bytes, as far as is known
struct S_0021BA8C
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x114];
    s32 unk500; // 500
    u8 unk504[0xe28];
    f32 unk132C; // 132C
    u8 unk1330[0x8];
    f32 unk1338; // 1338
    u8 unk133C[0x24];
    s32 unk1360; // 1360
    s32 unk1364; // 1364
    f32 unk1368; // 1368
};

// 0x1370 bytes, as far as is known
struct S_0021BC14
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0xd88];
    f32 unk1328; // 1328
    u8 unk132C[0x24];
    s32 unk1350; // 1350
    u8 unk1354[0x18];
    s32 unk136C; // 136C
};

// 0x1380 bytes, as far as is known
struct S_0021B518
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    f32 unk3E8; // 3E8
    u8 unk3EC[0x114];
    s32 unk500; // 500
    u8 unk504[0x98];
    s32 unk59C; // 59C
    u8 unk5A0[0xd7c];
    sead::Vector3f unk131C; // 131C
    u8 unk1328[0x14];
    s32 unk133C; // 133C
    s32 unk1340; // 1340
    s32 unk1344; // 1344
    s32 unk1348; // 1348
    u8 unk134C[0x4];
    s32 unk1350; // 1350
    u8 unk1354[0x18];
    s32 unk136C; // 136C
    u8 unk1370[0x1];
    u8 unk1371; // 1371
    u8 unk1372[0x1];
    u8 unk1373; // 1373
    u8 unk1374[0x1];
    u8 unk1375; // 1375
    u8 unk1376[0x2];
    S_0021B518_1378* unk1378; // 1378
    s32 unk137C; // 137C
};

// 0x30 bytes, as far as is known
class EnemyMoldwormSegment
{
public:
    EnemyMoldwormSegment(); // 0021C124

    sead::Vector3f mPosition; // 0
    ActorModel* mModel; // C
    Animator* mAnim; // 10
    Animator* mMaterialAnim; // 14
    Shadow* mShadow; // 18
    s32 mAngle; // 1C
    s32 unk20; // 20
    sead::Vector3f mScale; // 24
};

// 0x4 bytes, as far as is known
struct S_C_006D332C_134C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D332C_8BC
{
    u8 unk0[0x4];
};

// 0x1370 bytes, as far as is known
struct S_0021C338
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
    u8 unk5A0[0xdb0];
    s32 unk1350; // 1350
    u8 unk1354[0x18];
    s32 unk136C; // 136C
};

// 0x1368 bytes, as far as is known
struct S_0021C358
{
    u8 unk0[0xc];
    s32 unkC; // C
    u8 unk10[0x3c4];
    s32 unk3D4; // 3D4
    u8 unk3D8[0x4e4];
    StateMachine<EnemyMoldworm> unk8BC; // 8BC
    u8 unk8E0[0xa54];
    f32 unk1334; // 1334
    u8 unk1338[0x8];
    s32 unk1340; // 1340
    u8 unk1344[0x1c];
    S_0021C358_1360* unk1360; // 1360
    s32 unk1364; // 1364
};

// 0x40 bytes, as far as is known
struct S_0021B518_1378
{
    u8 unk0[0x1c];
    s32 unk1C; // 1C
    S_0021B518_1378_20* unk20; // 20
    s32 unk24; // 24
    u8 unk28[0x14];
    s32 unk3C; // 3C
};

// 0x284 bytes, as far as is known
struct S_0021B518_1378_20
{
    u8 unk0[0x4];
    s32 unk4; // 4
    u8 unk8[0x4];
    s32 unkC; // C
    u8 unk10[0x270];
    u8 unk280; // 280
    u8 unk281[0x3];
};

// 0x4 bytes, as far as is known
struct S_0021B638_1354
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_0021C358_1360
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D332C_AE8
{
    u8 unk0[0x4];
};

// 0x2a0 bytes, as far as is known
struct S_0021C400
{
    u8 unk0[0x2a];
    s16 unk2A; // 2A
    s16 unk2C; // 2C
    s16 unk2E; // 2E
    u8 unk30[0x26c];
    s32 unk29C; // 29C
};

// A worm of a head and four segments that jumps out of a whirlpool in the sand, flies in an arc and dives in again. Also the actor EnemyFireMoldworm. States: 0 Wait, 1 NormalMove, 2 AttackMove, 3 Reaction, 4 Damage, 5 Die.
// 0x1380 bytes
class EnemyMoldworm : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_NormalMove = 1,
        cState_AttackMove = 2,
        cState_Reaction = 3,
        cState_Damage = 4,
        cState_Die = 5,
    };

    SEAD_RTTI_OVERRIDE(EnemyMoldworm, EnemyBase);
    EnemyMoldworm(ActorParam* param); // 0021C400
    ~EnemyMoldworm(); // 0021CC18
    virtual void init(); // 0021AEFC v14
    virtual void calc(); // 0021C134 v1C
    virtual void postCalc(s32 result); // 0021A59C v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 0021BFB8 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 0021BF84 v60
    void updateSegments(); // 0021AF14
    void enterWait(); // 0021ACB8
    void executeWait(); // 0021C358
    void enterNormalMove(); // 0021BEF8
    void executeNormalMove(); // 0021BB4C
    void enterAttackMove(); // 0021BDC0
    void executeAttackMove(); // 0021B74C
    void enterReaction(); // 0021BC14
    void executeReaction(); // 0021AE78
    void enterDamage(); // 0021BA8C
    void executeDamage(); // 0021A2EC
    void enterDie(); // 0021A740
    void executeDie(); // 0021C338
    void playAppear(); // 0021A4F0
    void createSegments(); // 0021A748
    void updateSpeed(); // 0021ABB0
    void startMove(); // 0021B518
    bool updateWhirlpool(); // 0021B638
    void checkDisappear(); // 0021BC40

    StateMachine<EnemyMoldworm> mStateMachine; // 8BC
    Shadow* mHeadShadow; // 8E0
    EnemyMoldwormSegment mSegments[4]; // 8E4
    EnemyMoldwormTrailPoint mTrail[100]; // 9A4
    sead::Vector3f mWhirlpoolPosition; // 1304
    sead::Vector3f mTailPosition; // 1310
    sead::Vector3f mTargetPosition; // 131C
    f32 mSegmentInterval; // 1328
    f32 mSpeed; // 132C
    f32 mRange; // 1330
    f32 mPlayerRange; // 1334
    f32 mTailAnimFrame; // 1338
    f32 mAppearHeight; // 133C
    s32 mRailNumber; // 1340
    s32 mRailPointNum; // 1344
    s32 mRailPoint; // 1348
    s32 mTrailIndex; // 134C
    s32 mRoll; // 1350
    Timer mWhirlpoolTimer; // 1354
    Timer mTimer; // 1360
    s32 mWavePhase; // 136C
    u8 mJumpKind; // 1370
    bool mHasPlayedAppear; // 1371
    bool mIsRailPointChosen; // 1372
    bool mRollsBackward; // 1373
    bool mIsWhirlpoolPlaced; // 1374
    u8 mMovePhase; // 1375
    u8 mDamagePhase; // 1376
    u8 unk1377[0x1];
    xlink::HandleELink mWhirlpoolEffect; // 1378
};

extern s32 cActorId_EnemyFireMoldworm;
extern s32 sEnemyMoldwormRollStep;
extern sead::SafeString sEnemyMoldwormAnimNames[4];
extern EnemyParam sEnemyMoldwormParam;
