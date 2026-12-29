#pragma once

#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldierDelegate.hpp"
#include "Actor/Enemy/EnemySoldierStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKodongo.hpp"
#include "Types.hpp"

class ActorParam;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyDamage;
class EnemyJointModel;
class EnemySoldier;
class EnemySoldierSpeeds;
class HitAttr;
class HitInfo;
class ObjHookShot;
class PlayerMgr;
struct S_0018EC1C;
struct S_001B09B4;
struct S_001B0C48;
struct S_001B0D2C;
struct S_001B0D2C_510;
struct S_001B0DF4;
struct S_C_006CEBA4_9A4;

// 0x524 bytes, as far as is known
struct S_0018EC1C
{
    u8 unk0[0x49c];
    StateMachine<ObjHookShot> unk49C; // 49C
    u8 unk4C0[0x60];
    s32 unk520; // 520
};

// 0xa1c bytes, as far as is known
struct S_001B0C48
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x524];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0xe8];
    s32 unkA18; // A18
};

// 0xa20 bytes, as far as is known
struct S_001B0D2C
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    f32 unk3E0; // 3E0
    f32 unk3E4; // 3E4
    u8 unk3E8[0x128];
    S_001B0D2C_510* unk510; // 510
    u8 unk514[0x3d0];
    f32 unk8E4; // 8E4
    u8 unk8E8[0x20];
    u8 unk908; // 908
    u8 unk909[0x3];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0x4c];
    s32 unk97C; // 97C
    u8 unk980[0x9c];
    s32 unkA1C; // A1C
};

// 0x6 bytes, as far as is known
struct S_001B0D2C_510
{
    u8 unk0[0x5];
    u8 unk5; // 5
};

// 0x4 bytes, as far as is known
struct S_001B0DF4
{
    PlayerMgr* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_001B09B4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x10 bytes, as far as is known
struct S_C_006CEBA4_9A4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// The soldiers of both worlds with sword, spear or dagger, and the Moriblins.
// 0xa38 bytes, as far as is known
class EnemySoldier : public EnemySoldierStateBase
{
public:
    enum State {
        cState_Charge = 9,
        cState_AvoidWall = 10,
        cState_ShieldHook = 11,
    };

    SEAD_RTTI_OVERRIDE(EnemySoldier, EnemySoldierStateBase);
    EnemySoldier(ActorParam* param); // 001B11F8
    ~EnemySoldier(); // 001B20D0
    virtual void calc(); // 001B0EEC v1C
    virtual void postCalc(s32 result); // 001B0010 v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 001B0ED4 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 001B0DF4 v60
    void func_004FB134(); // 004FB134
    void enterCharge(); // 001B044C
    void executeCharge(); // 001AFE14
    void exitCharge(s32 next); // 001B040C
    void enterAvoidWall(); // 001B089C
    void executeAvoidWall(); // 001B025C
    void exitAvoidWall(s32 next); // 001B0878
    void enterShieldHook(); // 001B0C48
    void executeShieldHook(); // 001B0550
    void exitShieldHook(s32 next); // 001B0B98
    void loseShield(); // 001B03EC
    void endShieldHook(); // 001B083C
    bool onShieldContact(ContactInfo* contact); // 001B05C8
    bool onSwordContact(ContactInfo* contact); // 001B06C4
    void searchPlayer(); // 001B0744
    void dropShield(); // 001AFCB4
    bool onHit(ContactInfo* contact); // 001AFA80
    bool filterShieldContact(ContactInfo* contact); // 001B00E4
    bool onWeaponContact(ContactInfo* contact); // 001B03A4
    void onFound(); // 001B0854
    bool checkShieldHit(); // 001B09B4
    void onReactionEnd(); // 001B0D2C

    EnemyJointModel* mWeapon; // 994
    EnemyJointModel* mShield; // 998
    Collider* mWeaponCollider; // 99C
    CollisionShape* mWeaponShape; // 9A0
    CollisionShape* mGuardShape; // 9A4
    CollisionShape* mShieldShape; // 9A8
    sead::Vector3f mWeaponOffset; // 9AC
    EnemySoldierSpeeds* mSpeeds; // 9B8
    HitAttr* mWeaponHitAttr; // 9BC
    HitAttr* mShieldHitAttr; // 9C0
    EnemySoldierDelegate mBodyHitDelegate; // 9C4
    EnemySoldierDelegate mWeaponDelegate; // 9D4
    EnemySoldierDelegate mSwordDelegate; // 9E4
    EnemySoldierDelegate mShieldDelegate; // 9F4
    EnemySoldierDelegate mShieldFilterDelegate; // A04
    HitInfo* mShieldHit; // A14
    s32 mShieldHookShotId; // A18
    s32 mLostFrames; // A1C
    s32 mAvoidSide; // A20
    s32 mShieldHitKind; // A24
    s32 mTilt; // A28
    s32 mWallAngle; // A2C
    bool mIsDashAnim; // A30
    bool mIsShieldChecked; // A31
    bool mHasGuarded; // A32
    bool mIsShieldHit; // A33
    bool mHasShield; // A34
    u8 unkA35[0x3];
};

extern s32 cActorId_EnemySoldierDagger;
extern s32 cActorId_EnemySoldierGreat;
extern EnemySoldierSpeeds sEnemySoldierSpeeds[10];
extern sead::Vector3f sEnemySoldierShieldOffset;
extern sead::SafeString* data_0074B5E8;
extern f32 data_0074B5EC;
extern sead::Vector3f sEnemySoldierGreatShieldOffset;
