#pragma once

#include "Actor/InteractActorTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Collision/Collider.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "System/StateMachineEnemyKodongo.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorModel;
class ActorParam;
class Animator;
class CameraEvent;
class CollisionBody;
class EnemyOmugai;
class EnemySubModel;
class Event;
class MenuMgr;
class ObjGtEvSwordB;
class PlayerMgr;
class PlayerStateMgr;
struct S_00143CD8;
struct S_00143CD8_;
struct S_00143CD8_2D0;
struct S_00143CD8_3A0;
struct S_00143CD8_40C;
struct S_00143CD8_40C_24;
struct S_00143CD8_4C0;
struct S_00143CD8_4C4;
struct S_00143CD8_7A0;
struct S_00143CD8_7A0_24;
struct S_00248E68_47C;
struct S_00248E68_47C_14;
struct S_00248E68_4BC;
struct S_00248E68_4C8;
struct S_00248E68_4D4;
struct S_00248E68_4DC;
struct S_00248E68_4DC_0;
struct S_0024959C_4C8;
struct S_002923F0;
struct S_002923F8;
struct S_00726AA8;
struct S_ObjGtEvSwordB_488;
class Shadow;
class WaitEvent;

// 0x4 bytes, as far as is known
struct S_00248E68_4D4
{
    u8 unk0[0x4];
};

// 0x18 bytes, as far as is known
struct S_00248E68_47C
{
    u8 unk0[0x14];
    S_00248E68_47C_14* unk14; // 14
};

// 0x8 bytes, as far as is known
struct S_00248E68_47C_14
{
    u8 unk0[0x8];
};

// 0x40 bytes, as far as is known
struct S_00248E68_4DC_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
};

// 0x4 bytes, as far as is known
struct S_ObjGtEvSwordB_488
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_00143CD8_
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x18 bytes, as far as is known
struct S_002923F0
{
    u8 unk0[0x14];
    S_002923F8* unk14; // 14
};

// 0x28 bytes, as far as is known
struct S_00143CD8_7A0
{
    u8 unk0[0x24];
    S_00143CD8_7A0_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00143CD8_7A0_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0x64 bytes, as far as is known
struct S_00143CD8_4C4
{
    u8 unk0[0x64];
};

// 0x4 bytes, as far as is known
struct S_00143CD8_4C0
{
    u8 unk0[0x4];
};

// 0x28 bytes, as far as is known
struct S_00143CD8_40C
{
    u8 unk0[0x24];
    S_00143CD8_40C_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00143CD8_40C_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// 0xc bytes, as far as is known
struct S_00143CD8_2D0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_00248E68_4BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00248E68_4C8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00248E68_4DC
{
    S_00248E68_4DC_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0024959C_4C8
{
    u8 unk0[0x4];
};

// 0x14a8 bytes, as far as is known
struct S_00143CD8
{
    s32* unk0; // 0
    u8 unk4[0x28];
    u16 unk2C; // 2C
    u16 unk2E; // 2E
    s16 unk30; // 30
    u16 unk32; // 32
    u8 unk34[0x1c];
    s32 unk50; // 50
    u8 unk54[0x278];
    s32 unk2CC; // 2CC
    S_00143CD8_2D0* unk2D0; // 2D0
    u8 unk2D4[0x3];
    u8 unk2D7; // 2D7
    u8 unk2D8[0xc8];
    S_00143CD8_3A0* unk3A0; // 3A0
    u8 unk3A4[0x2c];
    sead::Vector3f unk3D0; // 3D0
    sead::Vector3f unk3DC; // 3DC
    s32 unk3E8; // 3E8
    u8 unk3EC[0x20];
    S_00143CD8_40C* unk40C; // 40C
    u8 unk410; // 410
    u8 unk411[0x3];
    Collider unk414; // 414
    u8 unk478[0x18];
    s32 unk490; // 490
    s32 unk494; // 494
    f32 unk498; // 498
    u8 unk49C[0x4];
    s32 unk4A0; // 4A0
    s32 unk4A4; // 4A4
    s32 unk4A8; // 4A8
    s32 unk4AC; // 4AC
    f32 unk4B0; // 4B0
    u8 unk4B4[0x4];
    Shadow* unk4B8; // 4B8
    u8 unk4BC; // 4BC
    u8 unk4BD; // 4BD
    u8 unk4BE; // 4BE
    u8 unk4BF[0x1];
    S_00143CD8_4C0* unk4C0; // 4C0
    S_00143CD8_4C4* unk4C4; // 4C4
    s32 unk4C8; // 4C8
    u8 unk4CC[0x5];
    u8 unk4D1; // 4D1
    u8 unk4D2[0x1f];
    u8 unk4F1; // 4F1
    u8 unk4F2[0x2ae];
    S_00143CD8_7A0* unk7A0; // 7A0
    u8 unk7A4[0x85];
    u8 unk829; // 829
    u8 unk82A[0x28];
    u8 unk852; // 852
    u8 unk853[0x69];
    StateMachine<EnemyOmugai> unk8BC; // 8BC
    u8 unk8E0[0x2c];
    S_0065AD50 unk90C; // 90C
    u8 unk930[0x1c];
    s32 unk94C; // 94C
    s32 unk950; // 950
    s32 unk954; // 954
    u8 unk958[0x23];
    u8 unk97B; // 97B
    s32 unk97C; // 97C
    u8 unk980[0x18];
    EnemySubModel* unk998; // 998
    u8 unk99C[0x6a];
    s16 unkA06; // A06
    u8 unkA08[0x10];
    s32 unkA18; // A18
    u8 unkA1C[0x18];
    u8 unkA34; // A34
    u8 unkA35[0x14b];
    s32 unkB80; // B80
    u8 unkB84[0xf0];
    S_00726AA8* unkC74; // C74
    u8 unkC78[0x830];
};

// 0x6 bytes, as far as is known
struct S_00143CD8_3A0
{
    u8 unk0[0x4];
    u16 unk4; // 4
};

// The Master Sword in its pedestal: the three pendants appear, the player pulls it out, and it gets the player's size.
// 0x4f0 bytes
class ObjGtEvSwordB : public InteractActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_GetDemo = 1,
        cState_ScaleUp = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjGtEvSwordB, InteractActor);
    ObjGtEvSwordB(ActorParam* param); // 00249AEC
    ~ObjGtEvSwordB(); // 0024A1FC
    virtual void calc(); // 00249620 v1C
    virtual void onEventCalc(Event* event); // 00249A1C v28
    virtual s32 getAction(ActionInfo* info); // 00536938 v4C
    virtual s32 startAction(ActionInfo* info); // 00248E48 v50
    void enterWait(); // 0024961C
    void updateModel(); // 002496A4
    void executeWait(); // 00249AE8
    void enterGetDemo(); // 0024973C
    void executeGetDemo(); // 00248E68
    void executeScaleUp(); // 0024959C
    bool spawnPendants(); // 00143C00
    void startScaleUp(s32 frames); // 00249920

    ActorModel* mModel; // 478
    Animator* mAnimator; // 47C
    u8 unk480[0x4];
    CollisionBody* mBody; // 484
    StateMachine<ObjGtEvSwordB> mStateMachine; // 488
    sead::Vector3f mScale; // 4AC
    bool mIsPulled; // 4B8
    bool mIsHideRequested; // 4B9
    bool mIsWaitRequested; // 4BA
    bool mIsHidden; // 4BB
    Timer mTimer; // 4BC
    Timer mScaleTimer; // 4C8
    s32 mDemoStep; // 4D4
    f32 mModelScale; // 4D8
    CameraEvent* mCameraEvent; // 4DC
    WaitEvent* mWaitEvent; // 4E0
    s32 mPendantIds[3]; // 4E4
};

PlayerStateMgr* func_002919E8(PlayerMgr* a0, bool a1); // 002919E8
void func_0051B480(MenuMgr* a0); // 0051B480
void func_0051B89C(MenuMgr* a0); // 0051B89C

extern s32 cActorId_ObjPendant;
