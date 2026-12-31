#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyShooterDelegate.hpp"
#include "Actor/Enemy/EnemyShooterStateBase.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKodongo.hpp"
#include "Types.hpp"

class ActorParam;
class ActorProfile;
class Collider;
class CollisionShape;
class ContactInfo;
class EnemyJointModel;
class EnemyShooter;
class EnemyShooterSpeeds;
class HitAttr;
class HitInfo;
struct S_001AE5E4;
struct S_001AE5E4_994;
struct S_001AE5E4_9A0;
struct S_001AE638;
struct S_001AE638_0;
struct S_001AE638_9A0;
struct S_001AE85C;
struct S_001AE868;
struct S_001AE868_9A0;
struct S_001AE888;
struct S_001AE8BC;
struct S_001AE8BC_9A0;
struct S_001AE934;
struct S_001AE958;
struct S_001AE958_510;
struct S_001AEB78_994;
struct S_001AEB78_9A0;
struct S_001AEB78_9B8;
struct S_001AEB78_9D4;
struct S_001AEB78_A1C;
struct S_001AF0AC;
struct S_001AF0AC_924;
struct S_001AF0AC_928;
struct S_001AF0AC_92C;
struct S_001AF0AC_994_18;
struct S_001AF0AC_998;
struct S_001AF0AC_998_18;
struct S_001AF0AC_99C;
struct S_001AF0AC_9A0;
struct S_001AF0AC_9A4;
struct S_001AF0AC_9A8;
struct S_001AF0AC_9B8;
struct S_C_006CEAB8_998;
struct S_C_006CEAB8_998_18;
struct S_C_006CEAB8_99C;
struct S_C_006CEAB8_9A4;

// 0x9e0 bytes, as far as is known
struct S_001AE5E4
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x521];
    u8 unk909; // 909
    u8 unk90A[0x8a];
    S_001AE5E4_994* unk994; // 994
    u8 unk998[0x4];
    s32 unk99C; // 99C
    S_001AE5E4_9A0* unk9A0; // 9A0
    u8 unk9A4[0x38];
    f32 unk9DC; // 9DC
};

// 0xc bytes, as far as is known
struct S_001AE5E4_994
{
    u8 unk0[0x8];
    f32 unk8; // 8
};

// 0x9e4 bytes, as far as is known
struct S_001AE638
{
    S_001AE638_0* unk0; // 0
    u8 unk4[0x3d8];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x26c];
    u8 unk654; // 654
    u8 unk655[0x2b4];
    u8 unk909; // 909
    u8 unk90A[0x7];
    u8 unk911; // 911
    u8 unk912[0x8e];
    S_001AE638_9A0* unk9A0; // 9A0
    u8 unk9A4[0x24];
    s32 unk9C8; // 9C8
    s32 unk9CC; // 9CC
    u8 unk9D0[0x4];
    s32 unk9D4; // 9D4
    u8 unk9D8[0x8];
    u8 unk9E0; // 9E0
    u8 unk9E1; // 9E1
    u8 unk9E2[0x2];
};

// 0x80 bytes, as far as is known
struct S_001AE638_0
{
    u8 unk0[0x7c];
    s32 unk7C; // 7C
};

// 0x90a bytes, as far as is known
struct S_001AE85C
{
    u8 unk0[0x909];
    u8 unk909; // 909
};

// 0x9e4 bytes, as far as is known
struct S_001AE868
{
    u8 unk0[0x909];
    u8 unk909; // 909
    u8 unk90A[0x96];
    S_001AE868_9A0* unk9A0; // 9A0
    u8 unk9A4[0x3c];
    u8 unk9E0; // 9E0
    u8 unk9E1[0x3];
};

// 0x90c bytes, as far as is known
struct S_001AE888
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x521];
    u8 unk909; // 909
    u8 unk90A[0x2];
};

// 0x9a4 bytes, as far as is known
struct S_001AE8BC
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x521];
    u8 unk909; // 909
    u8 unk90A[0x96];
    S_001AE8BC_9A0* unk9A0; // 9A0
};

// 0x62 bytes, as far as is known
struct S_001AE8BC_9A0
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x9d8 bytes, as far as is known
struct S_001AE934
{
    u8 unk0[0x90c];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0xa4];
    s32 unk9D4; // 9D4
};

// 0x9d8 bytes, as far as is known
struct S_001AE958
{
    u8 unk0[0x510];
    S_001AE958_510* unk510; // 510
    u8 unk514[0x3f4];
    u8 unk908; // 908
    u8 unk909[0x3];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0xa4];
    s32 unk9D4; // 9D4
};

// 0x6 bytes, as far as is known
struct S_001AE958_510
{
    u8 unk0[0x5];
    u8 unk5; // 5
};

// 0x1c bytes, as far as is known
struct S_C_006CEAB8_998
{
    u8 unk0[0x18];
    S_C_006CEAB8_998_18* unk18; // 18
};

// 0xc bytes, as far as is known
struct S_001AEB78_994
{
    u8 unk0[0x4];
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_001AEB78_9B8
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0xa38 bytes, as far as is known
struct S_001AF0AC
{
    s32 unk0; // 0
    u8 unk4[0x50];
    s16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
    ActorProfile* unk2D0; // 2D0
    u8 unk2D4[0x3];
    u8 unk2D7; // 2D7
    u8 unk2D8[0x48];
    s32 unk320; // 320
    u8 unk324[0x30];
    StateMachineBase* unk354; // 354
    u8 unk358[0x2];
    u16 unk35A; // 35A
    u8 unk35C[0xb0];
    s32 unk40C; // 40C
    u8 unk410[0x30];
    s32 unk440; // 440
    u8 unk444[0x9c];
    s32 unk4E0; // 4E0
    f32 unk4E4; // 4E4
    f32 unk4E8; // 4E8
    f32 unk4EC; // 4EC
    u8 unk4F0[0xac];
    s32 unk59C; // 59C
    u8 unk5A0[0x8];
    S_004FCF20 unk5A8; // 5A8
    u8 unk654[0x290];
    s32 unk8E4; // 8E4
    u8 unk8E8[0x10];
    f32 unk8F8; // 8F8
    u8 unk8FC[0x10];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0x3c];
    s32 unk96C; // 96C
    s32 unk970; // 970
    s32 unk974; // 974
    s32 unk978; // 978
    u8 unk97C[0x8];
    s32 unk984; // 984
    u8 unk988[0xc];
    EnemyShooterSpeeds* unk994; // 994
    S_001AF0AC_998* unk998; // 998
    S_001AF0AC_99C* unk99C; // 99C
    S_001AF0AC_9A0* unk9A0; // 9A0
    S_001AF0AC_9A4* unk9A4; // 9A4
    S_001AF0AC_9A8* unk9A8; // 9A8
    f32 unk9AC; // 9AC
    f32 unk9B0; // 9B0
    f32 unk9B4; // 9B4
    sead::SafeString unk9B8; // 9B8
    HitAttr* unk9C0; // 9C0
    s32 unk9C4; // 9C4
    S_001AF0AC* unk9C8; // 9C8
    s32 unk9CC; // 9CC
    sead::SafeString* unk9D0; // 9D0
    s32 unk9D4; // 9D4
    S_001AF0AC* unk9D8; // 9D8
    f32 unk9DC; // 9DC
    u8 unk9E0; // 9E0
    u8 unk9E1[0x3];
    s32 unk9E4; // 9E4
    S_001AF0AC* unk9E8; // 9E8
    s32 unk9EC; // 9EC
    s32 unk9F0; // 9F0
    s32 unk9F4; // 9F4
    S_001AF0AC* unk9F8; // 9F8
    s32 unk9FC; // 9FC
    s32 unkA00; // A00
    s32 unkA04; // A04
    S_001AF0AC* unkA08; // A08
    s32 unkA0C; // A0C
    s32 unkA10; // A10
    HitInfo* unkA14; // A14
    s32 unkA18; // A18
    s32 unkA1C; // A1C
    s32 unkA20; // A20
    u8 unkA24[0x4];
    s32 unkA28; // A28
    s32 unkA2C; // A2C
    u8 unkA30; // A30
    u8 unkA31; // A31
    u8 unkA32; // A32
    u8 unkA33; // A33
    u8 unkA34; // A34
    u8 unkA35[0x3];
};

// 0x14 bytes, as far as is known
struct S_001AF0AC_9B8
{
    s32 unk0; // 0
    u8 unk4[0x4];
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
};

// 0xc bytes, as far as is known
class EnemyShooterSpeeds
{
public:
    f32 mWalkSpeed; // 0
    f32 mMoveSpeed; // 4
    f32 mWeaponScaleSpeed; // 8
};

// 0x1c bytes, as far as is known
struct S_001AF0AC_998
{
    u8 unk0[0x18];
    S_001AF0AC_998_18* unk18; // 18
};

// 0x62 bytes, as far as is known
struct S_001AE5E4_9A0
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x62 bytes, as far as is known
struct S_001AE638_9A0
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x20 bytes, as far as is known
struct S_C_006CEAB8_99C
{
    u8 unk0[0x1c];
    sead::Vector3f* unk1C; // 1C
};

// 0x62 bytes, as far as is known
struct S_001AE868_9A0
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x168 bytes, as far as is known
struct S_C_006CEAB8_998_18
{
    u8 unk0[0x74];
    f32 unk74; // 74
    f32 unk78; // 78
    f32 unk7C; // 7C
    u8 unk80[0xe4];
    s32 unk164; // 164
};

// 0x10 bytes, as far as is known
struct S_C_006CEAB8_9A4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x62 bytes, as far as is known
struct S_001AEB78_9A0
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x4 bytes, as far as is known
struct S_001AEB78_9D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_001AEB78_A1C
{
    u8 unk0[0x4];
};

// 0x138 bytes, as far as is known
struct S_001AF0AC_994_18
{
    u8 unk0[0x134];
    f32 unk134; // 134
};

// 0x138 bytes, as far as is known
struct S_001AF0AC_998_18
{
    u8 unk0[0x134];
    f32 unk134; // 134
};

// 0x5c bytes, as far as is known
struct S_001AF0AC_9A4
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x18];
    u16 unk28; // 28
    u8 unk2A[0x2];
    s32 unk2C; // 2C
    u8 unk30[0x28];
    f32 unk58; // 58
};

// 0x5c bytes, as far as is known
struct S_001AF0AC_9A0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    u8 unk10[0x1c];
    s32 unk2C; // 2C
    u8 unk30[0x28];
    f32 unk58; // 58
};

// 0x34 bytes, as far as is known
struct S_001AF0AC_99C
{
    u8 unk0[0x32];
    u16 unk32; // 32
};

// 0x30 bytes, as far as is known
struct S_001AF0AC_9A8
{
    u8 unk0[0x28];
    u16 unk28; // 28
    u8 unk2A[0x2];
    s32 unk2C; // 2C
};

// 0x60 bytes, as far as is known
struct S_001AF0AC_924
{
    u8 unk0[0x48];
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
};

// 0x60 bytes, as far as is known
struct S_001AF0AC_928
{
    u8 unk0[0x48];
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    f32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
};

// 0x60 bytes, as far as is known
struct S_001AF0AC_92C
{
    u8 unk0[0x48];
    f32 unk48; // 48
    f32 unk4C; // 4C
    f32 unk50; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
};

// Archers and spear throwers.
// 0x9e4 bytes, as far as is known
class EnemyShooter : public EnemyShooterStateBase
{
public:
    SEAD_RTTI_OVERRIDE(EnemyShooter, EnemyShooterStateBase);
    EnemyShooter(ActorParam* param); // 001AF0AC
    ~EnemyShooter(); // 001AFA68
    virtual void calc(); // 001AE9E0 v1C
    virtual void postCalc(s32 result); // 001AE510 v20
    virtual void playWeaponAnim(s32 anim, s32 blendFrames); // 001AE6F8 v7C
    sead::Matrix34f* getHandMatrix(); // 00549010
    void enterMove(); // 001AE638
    void executeMove(); // 001AEB78
    void exitMove(s32 next); // 001AE5E4
    void enterShoot(); // 001AE888
    void executeShoot(); // 001AE2F4
    void exitShoot(s32 next); // 001AE85C
    void enterThrow(); // 001AE8BC
    void executeThrow(); // 001AE3F4
    void exitThrow(s32 next); // 001AE868
    bool onWeaponContact(ContactInfo* contact); // 001AE8FC
    void onFound(); // 001AE934
    void onReactionEnd(); // 001AE958

    EnemyShooterSpeeds* mSpeeds; // 994
    EnemyJointModel* mWeapon; // 998
    EnemyJointModel* mBow; // 99C
    Collider* mWeaponCollider; // 9A0
    CollisionShape* mWeaponShape; // 9A4
    HitAttr* mWeaponHitAttr; // 9A8
    sead::Vector3f mWeaponOffset; // 9AC
    EnemyShooterDelegate mWeaponDelegate; // 9B8
    s32 mSwayAngle; // 9C8
    s32 mShootWaitFrames; // 9CC
    s32 mProjectileModel; // 9D0
    s32 mLostFrames; // 9D4
    f32 mWeaponScale; // 9D8
    f32 mWeaponScaleSpeed; // 9DC
    bool mIsWeaponVisible; // 9E0
    bool mIsFindAnim; // 9E1
    u8 unk9E2[0x2];
};

extern s32 cActorId_EnemyShooterArrow;
