#pragma once

#include "Actor/ActorHeap.hpp"
#include "Actor/Enemy/ActorIdRingBuffer.hpp"
#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemyShadowLinkDelegate.hpp"
#include "Actor/Enemy/ShadowLinkAIDelegate.hpp"
#include "Actor/Enemy/ShadowLinkMove.hpp"
#include "Actor/Enemy/ShadowLinkStance.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Enemy/ShadowLinkStateArrow.hpp"
#include "Actor/Enemy/ShadowLinkStateBomb.hpp"
#include "Actor/Enemy/ShadowLinkStateBoomerang.hpp"
#include "Actor/Enemy/ShadowLinkStateDash.hpp"
#include "Actor/Enemy/ShadowLinkStateFireRod.hpp"
#include "Actor/Enemy/ShadowLinkStateHammer.hpp"
#include "Actor/Enemy/ShadowLinkStateHookShot.hpp"
#include "Actor/Enemy/ShadowLinkStateIceRod.hpp"
#include "Actor/Enemy/ShadowLinkStateInsect.hpp"
#include "Actor/Enemy/ShadowLinkStateItem.hpp"
#include "Actor/Enemy/ShadowLinkStateSandRod.hpp"
#include "Actor/Enemy/ShadowLinkStateShield.hpp"
#include "Actor/Enemy/ShadowLinkStateSword.hpp"
#include "Actor/Enemy/ShadowLinkStateTornadeRod.hpp"
#include "Actor/Enemy/ShadowLinkWeaponKind.hpp"
#include "Actor/Enemy/ShadowLinkWeaponsFar.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Player/PlayerMagic.hpp"
#include "Actor/Player/PlayerStateMove.hpp"
#include "Math/Vector.hpp"
#include "Net/ShadowLinkItem.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class Actor;
class ActorParam;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyShadowLink;
class HitInfo;
class ObjBombS;
struct S_002B613C_1050;
struct S_002B613C_1050_24;
struct S_002B613C_11E4;
struct S_002B613C_11E4_24;
struct S_002B613C_2D0;
struct S_002B613C_2D0_1C8;
struct S_002B613C_2D0_1C8_D0;
struct S_002B613C_2D0_1CC;
struct S_002B613C_510;
struct S_002B613C_8BC;
struct S_002B613C_8D4;
struct S_002B613C_8D4_24;
struct S_002B613C_8DC;
struct S_002B613C_8DC_14;
struct S_002B613C_93C;
struct S_002B613C_93C_120;
struct S_002B613C_93C_12C;
struct S_002B613C_93C_134;
struct S_002B613C_93C_4;
struct S_002B613C_93C_4_0;
struct S_002B613C_93C_A8;
struct S_002B86E4_8BC;
struct S_002B90A4_93C;
struct S_002B90A4_93C_4;
struct S_002B90A4_93C_4_0;
struct S_002B929C_510;
struct S_002B929C_93C;
struct S_002B929C_93C_4;
struct S_002B929C_93C_4_0;
struct S_002BA7E4_510;
struct S_002BA7E4_93C;
struct S_002BA7E4_93C_4;
struct S_002BA7E4_93C_4_0;
struct S_00394FD0_18;
struct S_00394FD0_2C;
struct S_0039518C_0_93C;
struct S_0039518C_0_93C_4;
struct S_0039518C_0_93C_4_0;
struct S_00396FE8_18;
struct S_00396FE8_2C;
struct S_003A2ABC_4;
struct S_003A2ABC_5E8;
struct S_003A2ABC_6F8;
struct S_003A2ABC_8;
struct S_003A2ABC_834;
struct S_003A2ABC_8C4_8BC;
struct S_003ABA74_0;
struct S_003ABA74_5D0;
struct S_003ABA74_648;
struct S_003ABA74_654;
struct S_003ABA74_65C;
struct S_003B1230_0;
struct S_005430B0;
class Shadow;
class ShadowLinkAI;
class ShadowLinkEntry;
class ShadowLinkMgr;
class ShadowLinkProgressSaveData;
class ShadowLinkStateMgr;

// The state classes of all weapons and which of them is in use.
// 0x820 bytes, as far as is known
class ShadowLinkStateMgr
{
public:
    ShadowLinkStateMgr(EnemyShadowLink* owner); // 003AC354
    bool changeWeapon(ShadowLinkWeaponKind weapon, s32 isForced); // 003ABB24
    void postUpdate(); // 003ABA74
    void init(); // 003ABA84
    void update(); // 003AC308
    bool pickUpBomb(); // 003AC318

    EnemyShadowLink* mOwner; // 0
    ShadowLinkState* mCurrentState; // 4
    ShadowLinkStateSword mSwordState; // 8
    ShadowLinkStateShield mShieldState; // A8
    ShadowLinkStateArrow mBowState; // 144
    ShadowLinkStateBoomerang mBoomerangState; // 1D4
    ShadowLinkStateFireRod mFireRodState; // 264
    ShadowLinkStateIceRod mIceRodState; // 2F4
    ShadowLinkStateTornadeRod mTornadeRodState; // 384
    ShadowLinkStateSandRod mSandRodState; // 418
    ShadowLinkStateHammer mHammerState; // 4A8
    ShadowLinkStateBomb mBombState; // 53C
    ShadowLinkStateHookShot mHookShotState; // 5D0
    ShadowLinkStateDash mDashState; // 660
    ShadowLinkStateInsect mInsectNetState; // 6F4
    u8 unk784[0x4];
    ShadowLinkStateItem mItemState; // 788
    ShadowLinkWeaponKind mWeapon; // 81C
    u8 unk81D[0x3];
};

// 0x108 bytes, as far as is known
struct S_003ABA74_5D0
{
    u8 unk0[0x104];
    s32 unk104; // 104
};

// 0x170 bytes, as far as is known
struct S_003ABA74_648
{
    u8 unk0[0x168];
    sead::SafeString unk168; // 168
};

// 0x10 bytes, as far as is known
struct S_002B86E4_8BC
{
    u8 unk0[0xc];
    s8 unkC; // C
    s8 unkD; // D
    u8 unkE; // E
    u8 unkF; // F
};

// 0x128 bytes, as far as is known
struct S_003B1230_0
{
    u8 unk0[0x124];
    s32 unk124; // 124
};

// 0x8 bytes, as far as is known
struct S_002B90A4_93C
{
    u8 unk0[0x4];
    S_002B90A4_93C_4* unk4; // 4
};

// 0x108 bytes, as far as is known
struct S_002B90A4_93C_4_0
{
    u8 unk0[0x104];
    s32 unk104; // 104
};

// 0x8 bytes, as far as is known
struct S_002B929C_93C
{
    u8 unk0[0x4];
    S_002B929C_93C_4* unk4; // 4
};

// 0x108 bytes, as far as is known
struct S_002B929C_93C_4_0
{
    u8 unk0[0x104];
    s32 unk104; // 104
};

// 0x6 bytes, as far as is known
struct S_002B929C_510
{
    u8 unk0[0x5];
    u8 unk5; // 5
};

// 0x8 bytes, as far as is known
struct S_002BA7E4_93C
{
    u8 unk0[0x4];
    S_002BA7E4_93C_4* unk4; // 4
};

// 0x108 bytes, as far as is known
struct S_002BA7E4_93C_4_0
{
    u8 unk0[0x104];
    s32 unk104; // 104
};

// 0x6 bytes, as far as is known
struct S_002BA7E4_510
{
    u8 unk0[0x5];
    u8 unk5; // 5
};

// 0x1d0 bytes, as far as is known
struct S_002B613C_2D0
{
    u8 unk0[0x1c8];
    S_002B613C_2D0_1C8* unk1C8; // 1C8
    S_002B613C_2D0_1CC* unk1CC; // 1CC
};

// 0x8 bytes, as far as is known
struct S_002B613C_2D0_1C8_D0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0xb bytes, as far as is known
struct S_002B613C_8BC
{
    u8 unk0; // 0
    u8 unk1[0x8];
    s8 unk9; // 9
    u8 unkA; // A
};

// 0x13c bytes, as far as is known
struct S_002B613C_93C_4_0
{
    u8 unk0[0x138];
    s32 unk138; // 138
};

// 0x18 bytes, as far as is known
struct S_002B613C_8DC
{
    u8 unk0[0x14];
    S_002B613C_8DC_14* unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_0039518C_0_93C
{
    u8 unk0[0x4];
    S_0039518C_0_93C_4* unk4; // 4
};

// 0x118 bytes, as far as is known
struct S_0039518C_0_93C_4_0
{
    u8 unk0[0x114];
    s32 unk114; // 114
};

// Chooses the next weapon every 20 frames from the distance and what the player is doing, and takes the shield when something flies at it.
// 0x60 bytes, as far as is known
class ShadowLinkAI
{
public:
    ShadowLinkAI(EnemyShadowLink* owner); // 00396FE8
    void think(); // 003953EC
    void update(); // 00396C1C
    bool considerGuard(); // 00394FD0
    void reactToProjectile(sead::Vector3f* position, ContactInfo* contact); // 0039518C
    bool filterProjectile(ContactInfo* contact); // 003969BC
    bool onPlayerContact(ContactInfo* contact); // 0039652C
    bool onMiddleContact(ContactInfo* contact); // 00396994
    bool filterKind3(ContactInfo* contact); // 00396978
    bool canCatchInsects(); // 00395134
    void chooseCloseItem(); // 00395E88
    bool chooseAreaItem(); // 00395FC0
    bool chooseMidItem(); // 0039611C
    void chooseMidWeapon(); // 00396260
    bool chooseHealItem(); // 003963B8
    bool chooseSupportItem(); // 00396534
    bool chooseFarItem(); // 00396678
    bool chooseToolItem(); // 00396834
    bool choosePotionYellow(); // 00396E9C
    void setNextWeapon(ShadowLinkItem item); // 00396AC0
    bool isPlayerClose(); // 0039699C
    bool isPlayerAtMidRange(); // 00396E74
    bool isPlayerInFront(f32 minDot); // 0055C4AC
    bool isPlayerAimingAtOwner(); // 0055C524
    bool isAimingPlayerInFront(); // 0055C658

    EnemyShadowLink* mOwner; // 0
    f32 mChanceRate; // 4
    u16 mPlayerWeaponTimer; // 8
    u16 unkA; // A
    u16 mThinkTimer; // C
    u16 mGuardTimer; // E
    ShadowLinkWeaponKind mPlayerWeapon; // 10
    u8 unk11[0x1];
    bool mIsMoveWanted; // 12
    ShadowLinkWeaponKind mNextWeapon; // 13
    u8 mWantedMove; // 14
    u8 unk15[0x3];
    CollisionShape* mPlayerShape; // 18
    ShadowLinkAIDelegate mPlayerContactDelegate; // 1C
    CollisionShape* mMiddleShape; // 2C
    ShadowLinkAIDelegate mMiddleContactDelegate; // 30
    ShadowLinkAIDelegate mFilterDelegate; // 40
    ShadowLinkAIDelegate mUnusedFilterDelegate; // 50
};

// 0x2a bytes, as far as is known
struct S_00396FE8_18
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0x2a bytes, as far as is known
struct S_00396FE8_2C
{
    u8 unk0[0x28];
    u16 unk28; // 28
};

// 0xc bytes, as far as is known
struct S_002B613C_8DC_14
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x28 bytes, as far as is known
struct S_002B613C_1050
{
    u8 unk0[0x24];
    S_002B613C_1050_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002B613C_1050_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_002B613C_11E4
{
    u8 unk0[0x24];
    S_002B613C_11E4_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_002B613C_11E4_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x138 bytes, as far as is known
struct S_002B613C_93C
{
    u8 unk0[0x4];
    S_002B613C_93C_4* unk4; // 4
    u8 unk8[0xa0];
    S_002B613C_93C_A8* unkA8; // A8
    u8 unkAC[0x68];
    s32 unk114; // 114
    s8 unk118; // 118
    u8 unk119; // 119
    u8 unk11A[0x2];
    s32 unk11C; // 11C
    S_002B613C_93C_120* unk120; // 120
    EventPlayer* unk124; // 124
    s32 unk128; // 128
    S_002B613C_93C_12C* unk12C; // 12C
    u8 unk130[0x4];
    S_002B613C_93C_134* unk134; // 134
};

// 0x140 bytes, as far as is known
struct S_002B613C_93C_A8
{
    u8 unk0[0x13c];
    s32 unk13C; // 13C
};

// 0x170 bytes, as far as is known
struct S_002B613C_93C_120
{
    u8 unk0[0x168];
    sead::SafeString unk168; // 168
};

// 0xb bytes, as far as is known
struct S_003A2ABC_8C4_8BC
{
    u8 unk0[0xa];
    u8 unkA; // A
};

// 0x14 bytes, as far as is known
struct S_003A2ABC_5E8
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_003A2ABC_6F8
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x14 bytes, as far as is known
struct S_003A2ABC_834
{
    u8 unk0[0x10];
    s32 unk10; // 10
};

// 0x34 bytes, as far as is known
struct S_002B613C_8D4
{
    u8 unk0[0x24];
    S_002B613C_8D4_24* unk24; // 24
    u8 unk28[0x8];
    u8 unk30; // 30
    u8 unk31[0x3];
};

// 0xa9c bytes, as far as is known
struct S_003ABA74_0
{
    u8 unk0[0xa6c];
    sead::Matrix34f unkA6C; // A6C
};

// 0x18 bytes, as far as is known
struct S_002B613C_8D4_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x25 bytes, as far as is known
struct S_005430B0
{
    u8 unk0[0x24];
    u8 unk24; // 24
};

// What the save file holds beside the shadow Links themselves: medals, wins and the rooms visited.
// 0x24 bytes, as far as is known
class ShadowLinkProgressSaveData
{
public:
    u16 mFileId; // 0
    u16 mWinStreak; // 2
    s32 mWinNum; // 4
    s32 mPlayTime; // 8
    u32 mMedals[2]; // C
    u32 mVisitedRooms[4]; // 14
};

// 0x8 bytes, as far as is known
struct S_003ABA74_65C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_003ABA74_654
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_002B90A4_93C_4
{
    S_002B90A4_93C_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002B929C_93C_4
{
    S_002B929C_93C_4_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002BA7E4_93C_4
{
    S_002BA7E4_93C_4_0* unk0; // 0
};

// 0xd4 bytes, as far as is known
struct S_002B613C_2D0_1CC
{
    u8 unk0[0xc8];
    s32 unkC8; // C8
    u8 unkCC[0x4];
    S_002B613C_2D0_1C8_D0* unkD0; // D0
};

// 0x54 bytes, as far as is known
struct S_002B613C_510
{
    u8 unk0[0x48];
    sead::Vector3f* unk48; // 48
    sead::Vector3f* unk4C; // 4C
    sead::Vector3f* unk50; // 50
};

// 0x4 bytes, as far as is known
struct S_0039518C_0_93C_4
{
    S_0039518C_0_93C_4_0* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_00394FD0_18
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_00394FD0_2C
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x4 bytes, as far as is known
struct S_002B613C_93C_4
{
    S_002B613C_93C_4_0* unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_002B613C_93C_134
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_002B613C_93C_12C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003A2ABC_4
{
    s32* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003A2ABC_8
{
    s32* unk0; // 0
};

// 0xd4 bytes, as far as is known
struct S_002B613C_2D0_1C8
{
    u8 unk0[0xc8];
    s32 unkC8; // C8
    u8 unkCC[0x4];
    S_002B613C_2D0_1C8_D0* unkD0; // D0
};

// The opponent of a StreetPass battle: Link's double, which moves, thinks and uses its equipment much as the player does.
// 0x14ec bytes, as far as is known
class EnemyShadowLink : public EnemyBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyShadowLink, EnemyBase);
    EnemyShadowLink(ActorParam* param); // 002BABF4
    ~EnemyShadowLink(); // 002BB304
    virtual void calc(); // 002B9EE4 v1C
    virtual void postCalc(s32 result); // 002B666C v20
    virtual f32 getDamageRate(HitInfo* hit); // 002B7DEC v54
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002B9250 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 002B920C v60
    virtual f32 getKnockBackRate(EnemyReactionKind reaction, EnemyDamage* damage, s32* frames); // 005430B0 v68
    bool findNearBomb(); // 002B5F70
    bool sweepAhead(s32 angle, f32 distance, f32 radius); // 002B64F0
    void chooseCircle(); // 002B7634
    Actor* checkNextAppleRed(); // 002B7880
    bool changeWeapon(ShadowLinkWeaponKind weapon, s32 isForced); // 002B7CAC
    void updateTarget(); // 002B7E40
    Actor* checkNextAppleGreen(); // 002B841C
    Actor* findNearestActor(s32 actorId); // 002B8568
    void updateHitFlags(); // 002B8738
    void updateSafePosition(); // 002B89F0
    void updateStatus(); // 002B9760
    void resetReaction(); // 004FB3A0
    bool isPlayerOpen(); // 00542E58
    bool avoidActor(s32 actorId, s32* angle, f32* distance, f32 range, s32* actorAngle); // 002B6B0C
    bool avoidBoomerang(s32* angle); // 002B6898
    bool turnFromActor(s32 actorId, s32* angle, f32 range); // 002B6DEC
    void playResultAnim(s32 result); // 002B90A4
    void refreshItems(); // 002B86E4
    void moveByHookShot(sead::Vector3f* move); // 002B76FC
    void onHookShotEnd(); // 002B6240
    void getHandsPosition(sead::Vector3f* position); // 00542C88
    bool canShootSwordBeam(); // 005430D4
    void addLife(s32 num); // 002B9EA4
    void turnTo(s32 angle); // 002B55C8
    void turnToCamera(); // 002B5608
    bool isWallAhead(f32 distance); // 002B614C
    bool onSweepContact(ContactInfo* contact); // 002B5DB8
    void startClash(); // 002B613C
    f32 playStrafeAnim(); // 002B6294
    void startAim(u16 frames); // 002B79CC
    void startBrace(u16 frames, s32 isFourWay); // 002B7508
    void aimAtPlayer(); // 002B7A88
    void updateMove(); // 002B7AD0
    void startInvincible(); // 002B7E1C
    bool isBombBurning(ObjBombS* bomb); // 002B83E4
    void chasePosition(sead::Vector3f* position, f32 rate, f32 speed); // 002B840C
    bool avoidSandPillar(s32* angle); // 002B8B34
    void judgeMedals(); // 002B8C84
    f32 accelerate(sead::Vector3f* move); // 002B91C0
    bool onMoveContact(ContactInfo* contact); // 002B929C
    void takeDamage(s32 damage); // 002B9ED0
    bool onAttackContact(ContactInfo* contact); // 002BA63C
    bool filterOwnHit(ContactInfo* contact); // 002BA7E4
    f32 circlePlayer(f32 rate); // 002BA9A0
    bool onOwnHit(ContactInfo* contact); // 002BAABC
    void walk(); // 002B705C
    void updateGoal(); // 002B66B0
    void avoidObstacles(s32* angle); // 002B5638
    bool isPlayerBehindAim(); // 00542D84
    bool isLifeLow(); // 00543104
    bool isInvincible(); // 00543170
    void restoreModelScale(); // 002B8AFC

    ShadowLinkEntry* mEntry; // 8BC
    ShadowLinkModel mLinkModel; // 8C0
    u8 unk934[0x1];
    ShadowLinkMove mMove; // 935
    ShadowLinkStance mStance; // 936
    u8 unk937[0x1];
    s32 mHitFlags; // 938
    ShadowLinkStateMgr* mStateMgr; // 93C
    sead::Vector3f mSafePosition; // 940
    sead::Vector3f mSmoothPosition; // 94C
    sead::Vector3f mFaceDirection; // 958
    sead::Vector3f mMoveDirection; // 964
    sead::Vector3f mCarryMove; // 970
    sead::Vector3f mTargetPosition; // 97C
    sead::Vector3f mWalkVelocity; // 988
    sead::Vector3f mPlayerForward; // 994
    sead::Vector3f mFromPlayer; // 9A0
    sead::Vector3f mToPlayer; // 9AC
    sead::Vector3f mPushedWallNormal; // 9B8
    sead::Vector3f mSandPillarNormal; // 9C4
    sead::Vector3f mCrackedIcePosition; // 9D0
    sead::Vector3f mIceAheadPosition; // 9DC
    sead::Vector3f mPlayerFront; // 9E8
    sead::Vector3f mSandRodPosition; // 9F4
    f32 mPlayerDistance; // A00
    f32 mDangerDistance; // A04
    sead::Vector3f mGoalPosition; // A08
    f32 mCircleStep; // A14
    s32 mCircleAngle; // A18
    s32 mMoveAngle; // A1C
    s32 mTargetAngle; // A20
    s32 mSandRodAngle; // A24
    u8 unkA28[0x4];
    sead::Vector3f mMoveInput; // A2C
    EnemyShadowLinkDelegate mShadowContactDelegate; // A38
    EnemyShadowLinkDelegate mSweepContactDelegate; // A48
    f32 mFriction; // A58
    f32 mFrictionRate; // A5C
    f32 mIceFrictionRate; // A60
    f32 mNearestAppleRedDistance; // A64
    f32 mNearestAppleGreenDistance; // A68
    PlayerMagic mMagic; // A6C
    PlayerWallInfo mWallInfo; // AA8
    u16 mClashTimer; // AF0
    u16 mMoveTimer; // AF2
    u16 mNoHitTimer; // AF4
    u16 mStanceTimer; // AF6
    u16 unkAF8; // AF8
    u16 unkAFA; // AFA
    u16 unkAFC; // AFC
    u16 mRespawnTimer; // AFE
    u16 mFrame; // B00
    u16 unkB02; // B02
    u16 mSandPillarTimer; // B04
    u16 mAvoidFrames; // B06
    u8 mCheckedAppleRedNum; // B08
    u8 mCheckedAppleGreenNum; // B09
    u8 unkB0A[0x2];
    s32 mBoomerangId; // B0C
    s32 mBombId; // B10
    s32 mWallActorId; // B14
    s32 mFairyId; // B18
    s32 mAppleGreenId; // B1C
    s32 mAppleRedId; // B20
    s32 mNearestAppleGreenId; // B24
    s32 mNearestAppleRedId; // B28
    s32 mHeartId; // B2C
    s32 mAttackerParentId; // B30
    bool mIsOnGround; // B34
    bool mIsOnCrackedIce; // B35
    bool mWasOnCrackedIce; // B36
    bool mIsIceAhead; // B37
    bool mTouchesCode6; // B38
    bool mIsPushingWall; // B39
    bool mTouchesSandPillar; // B3A
    bool mIsSandPillarAhead; // B3B
    bool mIsOnSandPillar; // B3C
    bool mAvoidsSandPillar; // B3D
    bool mIsHit; // B3E
    bool mStopsMove; // B3F
    bool mIsInDanger; // B40
    bool mAvoidsPlayer; // B41
    bool mIsInvincible; // B42
    bool mHasGravity; // B43
    bool mIsResultWanted; // B44
    bool mIsHookShotDone; // B45
    bool mIsBeeNear; // B46
    bool mWantsOtherWeapon; // B47
    ShadowLinkAI mAI; // B48
    u8 mHitCounts[32]; // BA8
    ShadowLinkWeapons mWeapons; // BC8
    u8 unk1490[0x4];
    Shadow* mGroundShadow; // 1494
    ActorIdRingBuffer mAppleRedIds; // 1498
    ActorIdRingBuffer mAppleGreenIds; // 14A8
    EnemyShadowLinkDelegate mOwnHitDelegate; // 14B8
    EnemyShadowLinkDelegate mAttackDelegate; // 14C8
    EnemyShadowLinkDelegate mOwnHitFilterDelegate; // 14D8
    ActorHeap mStateHeap; // 14E8
};

bool canPlayerShootSwordBeam(); // 00542E14

extern s32 cActorId_MojLavaUp;
extern ShadowLinkMgr* sShadowLinkMgr;
extern sead::SafeString sShadowLinkModelRootJointName;
extern sead::SafeString sShadowLinkModelCenterJointName;
extern sead::SafeString sShadowLinkModelLeftHandJointName;
extern sead::SafeString sShadowLinkModelRightHandJointName;
extern sead::SafeString sShadowLinkModelHeadJointName;
extern sead::SafeString sShadowLinkModelLeftShoulderJointName;
extern sead::SafeString sShadowLinkModelStomachJointName;
extern sead::SafeString sShadowLinkModelWaistJointName;
extern u8 data_00726388[];
extern sead::SafeString sShadowLinkModelRootJointNames[2];
