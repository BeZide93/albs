#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/ObjHookShotDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKodongo.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionShape;
class ContactInfo;
class EnemyOmugai;
class HitInfo;
class ModelResource;
class ObjHookShot;
class PullSwitchBase;
struct S_001634F8;
struct S_0018CB08;
struct S_0018E070;
struct S_0018E270;
struct S_0018EF54;
struct S_0018F62C;
struct S_0018F62C_34;
struct S_001B040C;
struct S_001B040C_9B8;
struct S_001B0550;
struct S_001B05C8;
struct S_001B06C4;
struct S_004EC324;
struct S_004EC410;
struct S_ObjHookShot_42C;
struct S_ObjHookShot_42C_0;
struct S_ObjHookShot_49C;
struct S_ObjHookShot_518;
struct S_ObjHookShot_524;
struct S_ObjHookShot_52C;
struct S_ObjHookShot_534;
class Shadow;
namespace xlink { class UserInstanceELink; }

// 0x924 bytes, as far as is known
struct S_001634F8
{
    u8 unk0[0x8bc];
    StateMachine<EnemyOmugai> unk8BC; // 8BC
    u8 unk8E0[0x40];
    u8 unk920; // 920
    u8 unk921[0x3];
};

// 0x2c bytes, as far as is known
struct S_0018CB08
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_ObjHookShot_52C
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_ObjHookShot_42C
{
    S_ObjHookShot_42C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_ObjHookShot_49C
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_0018E070
{
    u8 unk0[0x28];
    s32 unk28; // 28
};

// 0x4 bytes, as far as is known
struct S_ObjHookShot_524
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjHookShot_518
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_0018EF54
{
    u8 unk0[0x4];
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    sead::Vector3f unk10; // 10
    f32 unk1C; // 1C
    u16 unk20; // 20
    u8 unk22[0x2];
    s32 unk24; // 24
    s32 unk28; // 28
};

// 0x38 bytes, as far as is known
struct S_0018F62C
{
    u8 unk0[0x10];
    sead::Vector3f unk10; // 10
    u8 unk1C[0x4];
    u16 unk20; // 20
    u8 unk22[0x2];
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    u8 unk30[0x4];
    S_0018F62C_34* unk34; // 34
};

// 0x9bc bytes, as far as is known
struct S_001B040C
{
    u8 unk0[0x3dc];
    f32 unk3DC; // 3DC
    u8 unk3E0[0x4];
    f32 unk3E4; // 3E4
    u8 unk3E8[0x1b4];
    s32 unk59C; // 59C
    u8 unk5A0[0x344];
    s32 unk8E4; // 8E4
    u8 unk8E8[0x21];
    u8 unk909; // 909
    u8 unk90A[0xae];
    S_001B040C_9B8* unk9B8; // 9B8
};

// 0x4 bytes, as far as is known
struct S_001B040C_9B8
{
    s32 unk0; // 0
};

// 0x930 bytes, as far as is known
struct S_001B0550
{
    u8 unk0[0x368];
    f32 unk368; // 368
    u8 unk36C[0x4];
    f32 unk370; // 370
    u8 unk374[0x5c];
    f32 unk3D0; // 3D0
    u8 unk3D4[0x4];
    f32 unk3D8; // 3D8
    u8 unk3DC[0x530];
    S_0065AD50 unk90C; // 90C
};

// 0xa38 bytes, as far as is known
struct S_001B05C8
{
    u8 unk0[0x344];
    xlink::UserInstanceELink* unk344; // 344
    u8 unk348[0x5c4];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0xe4];
    HitInfo* unkA14; // A14
    s32 unkA18; // A18
    u8 unkA1C[0x8];
    s32 unkA24; // A24
    u8 unkA28[0xb];
    u8 unkA33; // A33
    u8 unkA34; // A34
    u8 unkA35[0x3];
};

// 0xa28 bytes, as far as is known
struct S_001B06C4
{
    u8 unk0[0xa14];
    HitInfo* unkA14; // A14
    u8 unkA18[0xc];
    s32 unkA24; // A24
};

// 0x1129 bytes, as far as is known
struct S_004EC324
{
    u8 unk0[0x1128];
    s8 unk1128; // 1128
};

// 0x1129 bytes, as far as is known
struct S_004EC410
{
    u8 unk0[0x1128];
    s8 unk1128; // 1128
};

// 0x4 bytes, as far as is known
struct S_ObjHookShot_534
{
    Shadow* unk0; // 0
};

// 0x10 bytes, as far as is known
struct S_ObjHookShot_42C_0
{
    u8 unk0[0x4];
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// 0x22 bytes, as far as is known
struct S_0018F62C_34
{
    u8 unk0[0x20];
    u16 unk20; // 20
};

// 0x8 bytes, as far as is known
struct S_0018E270
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The hook of the hookshot and its chain, shot by the player or by a Shadow Link.
// 0x580 bytes
class ObjHookShot : public Actor
{
public:
    enum State {
        cState_Release = 0,
        cState_Return = 1,
        cState_ReturnPutAway = 2,
        cState_Stick = 3,
        cState_StickLast = 4,
        cState_StickPutAway = 5,
        cState_HookedSwitchPull = 6,
        cState_HookedEnemy = 7,
    };

    SEAD_RTTI_OVERRIDE(ObjHookShot, Actor);
    ObjHookShot(ActorParam* param); // 0018FBA8
    ~ObjHookShot(); // 0019095C
    virtual bool preCalc(); // 0018CD68 v18
    virtual void calc(); // 0018F348 v1C
    virtual bool onSweepContact(ContactInfo* contact); // 0018EF54 v4C
    virtual bool filterLineContact(ContactInfo* contact); // 0018CB08 v50
    void updateModels(); // 0018CFAC
    void updateChainShapes(); // 0018D524
    void playReflect(sead::Vector3f* position, u8 material); // 0018DFE4
    bool onItemContact(ContactInfo* contact); // 0018E070
    void moveTip(); // 0018E15C
    void executeHookedEnemy(); // 0018E270
    void enterHookedEnemy(); // 0018E66C
    bool onHit(ContactInfo* contact); // 0018F62C
    void updatePosition(); // 0018FAD0
    void enterRelease(); // 0018E504
    void executeRelease(); // 0018D728
    void enterReturn(); // 0018E148
    void executeReturn(); // 0018CDEC
    void enterReturnPutAway(); // 0018EAB0
    void executeReturnPutAway(); // 0018E660
    void enterStick(); // 0018D9FC
    void executeStick(); // 0018C8C0
    void enterStickLast(); // 0018E5DC
    void executeStickLast(); // 0018DA54
    void enterStickPutAway(); // 0018CB6C
    void executeStickPutAway(); // 0018ECDC
    void enterHookedSwitchPull(); // 0018EAB4
    void executeHookedSwitchPull(); // 0018E6CC
    bool startReturn(); // 0018E508
    bool getTipPosition(sead::Vector3f* out, f32 minDistance); // 00525BE0
    void putAway(); // 0018CB70
    void checkWalls(bool onlyFirst); // 0018DC1C
    bool letGoOfEnemy(); // 0018EB94
    bool startHookedEnemy(s32 enemyId); // 0018EC1C
    bool cancel(); // 0018D3E4
    void finish(bool tellsOwner, bool isStuck); // 0018ECE8
    static s32 create(s32 shadowLinkId, sead::Vector3f* position, s32 angle, s32 isLv2, s32 isLv0); // 0018EDF8
    static s32 createForPlayer(sead::Vector3f* position, s32 angle, s32 isLv2, s32 isLv0); // 0018EF30
    bool getPosition(sead::Vector3f* out); // 0054C21C

    ObjHookShotDelegate mSweepDelegate; // 40C
    ObjHookShotDelegate mLineDelegate; // 41C
    CollisionShape** mChainShapes; // 42C
    Collider* mChainColliders; // 430
    CollisionShape* mItemShape; // 434
    Collider mItemCollider; // 438
    StateMachine<ObjHookShot> mStateMachine; // 49C
    sead::Vector3f mChainStartPosition; // 4C0
    sead::Vector3f mTipPosition; // 4CC
    sead::Vector3f mPrevTipPosition; // 4D8
    u8 mHitMaterial; // 4E4
    u8 unk4E5[0x3];
    s32 mHitActorId; // 4E8
    sead::Vector3f mStartOffset; // 4EC
    f32 mPushBackDistance; // 4F8
    PullSwitchBase* mHookedSwitch; // 4FC
    sead::Vector3f mHitPosition; // 500
    sead::Vector3f mSwitchOffset; // 50C
    s32 mSwitchFrames; // 518
    f32 mStickDistance; // 51C
    s32 mHookedEnemyId; // 520
    s32 mHookedFrames; // 524
    ActorModel* mHookModel; // 528
    ActorModel** mChainModels; // 52C
    Shadow* mHookShadow; // 530
    Shadow** mChainShadows; // 534
    ObjHookShotDelegate mHitDelegate; // 538
    ObjHookShotDelegate mItemDelegate; // 548
    u8 mHitCode; // 558
    u8 mHitReaction; // 559
    u16 mReleaseFrames; // 55A
    bool mHasSweepContact; // 55C
    bool mIsReturning; // 55D
    bool mIsLv2; // 55E
    bool mHasHitWall; // 55F
    bool mWasInLava; // 560
    bool mIsInLava; // 561
    bool mIsShadowLink; // 562
    bool mIsMaxLength; // 563
    sead::Vector3f mLavaNormal; // 564
    sead::Vector3f mLavaPosition; // 570
    s32 mShadowLinkId; // 57C
};

ModelResource* getPlayerHookShotResource(); // 00556CB8

extern s32 cActorId_MojSwitchColor;
extern s32 cActorId_MojSwitchHit;
extern s32 cActorId_NpcShadowLink;
