#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjBombLDelegate.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class HitInfo;
class ObjBombL;
struct S_004E5290;
struct S_004E52B4;
struct S_004E52B4_47C;
struct S_004E52B4_47C_14;
struct S_004E52B4_480;
struct S_004E52B4_480_14;
struct S_004E5620;
struct S_ObjBombL_484;
struct S_ObjBombL_490;
struct S_ObjBombL_49C;
struct S_ObjBombL_4A0;
struct S_ObjBombL_4A4;
struct S_ObjBombL_4A8;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjBombL_484
{
    u8 unk0[0x4];
};

// 0x540 bytes, as far as is known
struct S_004E5290
{
    u8 unk0[0x4cc];
    Shadow* unk4CC; // 4CC
    u8 unk4D0[0x5c];
    FallMotion unk52C; // 52C
};

// 0x484 bytes, as far as is known
struct S_004E52B4
{
    u8 unk0[0x47c];
    S_004E52B4_47C* unk47C; // 47C
    S_004E52B4_480* unk480; // 480
};

// 0x18 bytes, as far as is known
struct S_004E52B4_480
{
    u8 unk0[0x14];
    S_004E52B4_480_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_004E52B4_480_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x18 bytes, as far as is known
struct S_004E52B4_47C
{
    u8 unk0[0x14];
    S_004E52B4_47C_14* unk14; // 14
};

// 0x14 bytes, as far as is known
struct S_004E52B4_47C_14
{
    u8 unk0[0x10];
    f32 unk10; // 10
};

// 0x3ec bytes, as far as is known
struct S_004E5620
{
    u8 unk0[0x2cc];
    f32 unk2CC; // 2CC
    u8 unk2D0[0x100];
    S_004E5620* unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0xc];
    f32 unk3E8; // 3E8
};

// 0x20 bytes, as far as is known
struct S_ObjBombL_490
{
    s32 unk0; // 0
    s32 unk4; // 4
    u8 unk8[0x18];
};

// 0x40 bytes, as far as is known
struct S_ObjBombL_49C
{
    f32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    f32 unk10; // 10
    s32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    s32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_ObjBombL_4A8
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_ObjBombL_4A4
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    f32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
};

// 0x40 bytes, as far as is known
struct S_ObjBombL_4A0
{
    f32 unk0; // 0
    s32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    f32 unk10; // 10
    f32 unk14; // 14
    f32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    s32 unk38; // 38
    f32 unk3C; // 3C
};

// The big bomb that follows the player and explodes when something hits it.
// 0x6d0 bytes
class ObjBombL : public InteractActor
{
public:
    enum State {
        cState_Hide = 0,
        cState_Fixed = 1,
        cState_Birth = 2,
        cState_Wait = 3,
        cState_Follow = 4,
        cState_WaterDrop = 5,
        cState_PreExplose = 6,
        cState_Explose = 7,
    };

    SEAD_RTTI_OVERRIDE(ObjBombL, InteractActor);
    ObjBombL(ActorParam* param); // 004E5710
    ~ObjBombL(); // 004E624C
    virtual void calc(); // 004E5128 v1C
    virtual void onRoomLeave(s32 kind, s32 roomParity); // 004E415C v24
    virtual s32 getAction(ActionInfo* info); // 00586F40 v4C
    virtual s32 startAction(ActionInfo* info); // 004E422C v50
    void updateShapes(); // 004E4388
    void updateModel(); // 004E51AC
    void moveNearPlayer(); // 004E53B0
    bool onHit(ContactInfo* contact); // 004E41C8
    void updateMove(); // 004E4788
    bool onBlockContact(ContactInfo* contact); // 004E4E1C
    bool onMoveContact(ContactInfo* contact); // 004E54D4
    bool filterHit(ContactInfo* contact); // 004E5504
    bool onExplosionContact(ContactInfo* contact); // 004E55F8
    void enterHide(); // 004E4C24
    void executeHide(); // 004E5620
    void enterFixed(); // 004E4D80
    void executeFixed(); // 004E4760
    void enterBirth(); // 004E4CA0
    void executeBirth(); // 004E427C
    void enterWait(); // 004E4C5C
    void executeWait(); // 004E56F8
    void enterFollow(); // 004E4E80
    void executeFollow(); // 004E45D0
    void exitFollow(s32 next); // 004E4E64
    void enterWaterDrop(); // 004E5290
    void executeWaterDrop(); // 004E4DE8
    void enterPreExplose(); // 004E52B4
    void executePreExplose(); // 004E4FA4
    void enterExplose(); // 004E5050
    void executeExplose(); // 004E4C00

    ActorModel* mModel; // 478
    Animator* mAnimator; // 47C
    Animator* mMaterialAnimator; // 480
    StateMachine<ObjBombL> mStateMachine; // 484
    Timer mTimer; // 4A8
    Timer unk4B4; // 4B4
    Timer mTurnTimer; // 4C0
    Shadow* mShadow; // 4CC
    s32 unk4D0; // 4D0
    sead::Vector3f mRestPosition; // 4D4
    sead::Vector3f mBaseScale; // 4E0
    sead::Vector3f mContactNormal; // 4EC
    sead::Vector3f mFloorMove; // 4F8
    u8 unk504[0xc];
    f32 mGravity; // 510
    f32 mBodyHalfHeight; // 514
    f32 mExplosionHalfHeight; // 518
    f32 mBlockHalfHeight; // 51C
    f32 mSpeed; // 520
    f32 mGroundY; // 524
    f32 mBlockRadius; // 528
    FallMotion mFallMotion; // 52C
    CollisionShape* mBodyShape; // 540
    CollisionShape* mWeaponShape; // 544
    Collider mExplosionCollider; // 548
    Collider mExplosionCollider2; // 5AC
    Collider mBlockCollider; // 610
    HitInfo* mHitInfo; // 674
    ObjBombLDelegate mHitDelegate; // 678
    ObjBombLDelegate mHitFilterDelegate; // 688
    ObjBombLDelegate mMoveDelegate; // 698
    ObjBombLDelegate mExplosionDelegate; // 6A8
    ObjBombLDelegate mBlockDelegate; // 6B8
    u8 unk6C8[0x1];
    bool mIsInDungeon; // 6C9
    bool mIsCrossBattle; // 6CA
    bool mIsHit; // 6CB
    bool mHasPlayedMoveSound; // 6CC
    u8 unk6CD[0x3];
};

extern s32 cActorId_ObjBombL;
