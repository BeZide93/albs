#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyOmugaiDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyOmugai;
class HitAttr;
class ObjOmugaiShell;
struct S_0028AA74;
struct S_0028AE30;
struct S_0028AEF8;
struct S_0028B008;
struct S_0028B008_478;
struct S_C_006C8604_8BC;
struct S_C_006C8604_908;
struct S_C_006C8604_914;

// 0x4 bytes, as far as is known
struct S_C_006C8604_8BC
{
    u8 unk0[0x4];
};

// 0x518 bytes, as far as is known
struct S_0028AA74
{
    u8 unk0[0x4f4];
    StateMachine<ObjOmugaiShell> unk4F4; // 4F4
};

// 0xc bytes, as far as is known
struct S_0028AEF8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_006C8604_908
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006C8604_914
{
    u8 unk0[0x4];
};

// 0xb0 bytes, as far as is known
struct S_0028B008_478
{
    u8 unk0[0x80];
    sead::Matrix34f unk80; // 80
};

// 0x47c bytes, as far as is known
struct S_0028B008
{
    u8 unk0[0x3d0];
    s32 unk3D0; // 3D0
    s32 unk3D4; // 3D4
    s32 unk3D8; // 3D8
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x8c];
    S_0028B008_478* unk478; // 478
};

// 0x5d8 bytes, as far as is known
struct S_0028AE30
{
    u8 unk0[0x4f4];
    StateMachine<ObjOmugaiShell> unk4F4; // 4F4
    u8 unk518[0xbe];
    u8 unk5D6; // 5D6
    u8 unk5D7[0x1];
};

// Flies in a shell and hides in it. The hookshot pulls it out; it then walks back to its shell and puts it on again.
// 0x924 bytes
class EnemyOmugai : public EnemyBase
{
public:
    enum State {
        cState_FlyWait = 0,
        cState_FlyWalk = 1,
        cState_FlyHide = 2,
        cState_FlyHideEd = 3,
        cState_FlyUp = 4,
        cState_Hooked = 5,
        cState_Carry = 6,
        cState_Wait = 7,
        cState_WalkSt = 8,
        cState_WalkEd = 9,
        cState_Ready = 10,
        cState_Reaction = 11,
        cState_Die = 12,
    };

    SEAD_RTTI_OVERRIDE(EnemyOmugai, EnemyBase);
    EnemyOmugai(ActorParam* param); // 00164284
    ~EnemyOmugai(); // 00164AD8
    virtual void init(); // 00163054 v14
    virtual void calc(); // 00164020 v1C
    virtual void postCalc(s32 result); // 00163210 v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 00163EE4 v5C
    void placeOnGround(f32 range); // 001635F8
    void executeDie(); // 001641D4
    void enterFlyWait(); // 00163B88
    void executeFlyWait(); // 00163378
    void enterFlyWalk(); // 00163C5C
    void executeFlyWalk(); // 001633AC
    void enterFlyHide(); // 00163B50
    void executeFlyHide(); // 00163304
    void exitFlyHide(s32 next); // 00163B4C
    void enterFlyHideEd(); // 00163E88
    void executeFlyHideEd(); // 0016377C
    void enterFlyUp(); // 00163870
    void executeFlyUp(); // 00162FDC
    void enterHooked(); // 001639D4
    void executeHooked(); // 0016312C
    void exitHooked(s32 next); // 001639AC
    void enterCarry(); // 001637A4
    void executeCarry(); // 00162F28
    void exitCarry(s32 next); // 00163768
    void enterWait(); // 00163524
    void executeWait(); // 001641E4
    void enterWalkSt(); // 00163A2C
    void executeWalkSt(); // 0016318C
    void exitWalkSt(s32 next); // 001639C0
    void enterWalkEd(); // 00163A1C
    void executeWalkEd(); // 00163130
    void enterReady(); // 0016392C
    void executeReady(); // 00163004
    void enterReaction(); // 00163DB0
    void executeReaction(); // 0016358C
    void enterDie(); // 001634B8
    bool onOwnHit(ContactInfo* contact); // 00162E64
    bool startHooked(); // 001634F8
    void startCarry(); // 00163988
    void endHooked(); // 00163D8C
    bool turnToShell(bool takesShell); // 00163DD4
    void setHasShell(bool hasShell); // 00163A30

    StateMachine<EnemyOmugai> mStateMachine; // 8BC
    EnemyOmugaiDelegate mOwnHitDelegate; // 8E0
    HitAttr* mShellHitAttr; // 8F0
    HitAttr* mBareHitAttr; // 8F4
    s32 mShellId; // 8F8
    s32 mCaughtHookShotId; // 8FC
    s32 mShellJoint; // 900
    s32 mTargetAngle; // 904
    Timer mTimer; // 908
    Timer mHookShotWaitTimer; // 914
    bool mHasShell; // 920
    bool mHitWall; // 921
    u8 unk922[0x2];
};

extern s32 cActorId_ObjOmugaiShell;
