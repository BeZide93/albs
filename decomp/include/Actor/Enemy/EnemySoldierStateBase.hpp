#pragma once

#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "Actor/Enemy/EnemySoldierBase.hpp"
#include "Actor/Enemy/EnemySoldierStateBaseDelegate.hpp"
#include "Actor/Enemy/EnemySoldierStateBaseModelDelegate.hpp"
#include "Actor/Enemy/SoldierBaseState.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Math/Vector.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyShooterStateBase;
class EnemySoldier;
class EnemySoldierStateBase;
class HitAttr;
struct S_001AF0AC;
struct S_006745B0;
struct S_00674A78;
struct S_00674C4C;
struct S_00674C5C;
struct S_00674D84;
struct S_00674F4C;
struct S_00674F4C_420;
struct S_00674F4C_924;
struct S_00674F4C_928;
struct S_00674F4C_92C;
struct S_C_006E61D0_90C;

// 0x990 bytes, as far as is known
struct S_006745B0
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x4];
    f32 unk3E0; // 3E0
    u8 unk3E4[0x4];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4f0];
    s32 unk8DC; // 8DC
    u8 unk8E0[0x30];
    u8 unk910; // 910
    u8 unk911[0x4f];
    s32 unk960; // 960
    s32 unk964; // 964
    s32 unk968; // 968
    u8 unk96C[0x21];
    u8 unk98D; // 98D
    u8 unk98E[0x2];
};

// 0x4 bytes, as far as is known
struct S_C_006E61D0_90C
{
    u8 unk0[0x4];
};

// 0x990 bytes, as far as is known
struct S_00674A78
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0xc];
    s32 unk3E8; // 3E8
    u8 unk3EC[0x4f0];
    s32 unk8DC; // 8DC
    u8 unk8E0[0x30];
    u8 unk910; // 910
    u8 unk911[0x7c];
    u8 unk98D; // 98D
    u8 unk98E; // 98E
    u8 unk98F[0x1];
};

// 0x5a0 bytes, as far as is known
struct S_00674C4C
{
    u8 unk0[0x59c];
    s32 unk59C; // 59C
};

// 0x980 bytes, as far as is known
struct S_00674C5C
{
    s32* unk0; // 0
    u8 unk4[0x598];
    s32 unk59C; // 59C
    u8 unk5A0[0x32c];
    S_0013C688 unk8CC; // 8CC
    u8 unk8D4[0x8];
    s32 unk8DC; // 8DC
    u8 unk8E0[0x2c];
    StateMachine<EnemyShooterStateBase> unk90C; // 90C
    u8 unk930[0x3c];
    s32 unk96C; // 96C
    s32 unk970; // 970
    u8 unk974[0x8];
    s32 unk97C; // 97C
};

// 0x980 bytes, as far as is known
struct S_00674D84
{
    u8 unk0[0x90c];
    StateMachine<EnemyShooterStateBase> unk90C; // 90C
    u8 unk930[0x4c];
    s32 unk97C; // 97C
};

// 0x994 bytes, as far as is known
struct S_00674F4C
{
    s32 unk0; // 0
    u8 unk4[0x50];
    s16 unk54; // 54
    u8 unk56[0x276];
    s32 unk2CC; // 2CC
    u8 unk2D0[0x50];
    s32 unk320; // 320
    u8 unk324[0x7c];
    HitAttr* unk3A0; // 3A0
    u8 unk3A4[0x48];
    s32 unk3EC; // 3EC
    u8 unk3F0[0x30];
    S_00674F4C_420* unk420; // 420
    s32 unk424; // 424
    u8 unk428[0x174];
    s32 unk59C; // 59C
    u8 unk5A0[0x1dd];
    u8 unk77D; // 77D
    u8 unk77E; // 77E
    u8 unk77F; // 77F
    u8 unk780[0x84];
    s32 unk804; // 804
    u8 unk808[0x104];
    StateMachineBase unk90C; // 90C
    S_001AF0AC* unk920; // 920
    S_00674F4C_924* unk924; // 924
    S_00674F4C_928* unk928; // 928
    S_00674F4C_92C* unk92C; // 92C
    s32 unk930; // 930
    S_00674F4C* unk934; // 934
    s32 unk938; // 938
    s32 unk93C; // 93C
    s32 unk940; // 940
    S_00674F4C* unk944; // 944
    s32 unk948; // 948
    s32 unk94C; // 94C
    s32 unk950; // 950
    S_00674F4C* unk954; // 954
    s32 unk958; // 958
    s32 unk95C; // 95C
    u8 unk960[0x1c];
    s32 unk97C; // 97C
    s32 unk980; // 980
    s32 unk984; // 984
    s32 unk988; // 988
    u8 unk98C; // 98C
    u8 unk98D; // 98D
    u8 unk98E; // 98E
    u8 unk98F; // 98F
    u8 unk990; // 990
    u8 unk991[0x3];
};

// 0x62 bytes, as far as is known
struct S_00674F4C_420
{
    u8 unk0[0x61];
    u8 unk61; // 61
};

// 0x48 bytes, as far as is known
struct S_00674F4C_924
{
    s32 unk0; // 0
    f32 unk4; // 4
    u8 unk8[0x40];
};

// 0x48 bytes, as far as is known
struct S_00674F4C_928
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// 0x48 bytes, as far as is known
struct S_00674F4C_92C
{
    f32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    f32 unk20; // 20
    f32 unk24; // 24
    f32 unk28; // 28
    f32 unk2C; // 2C
    f32 unk30; // 30
    f32 unk34; // 34
    f32 unk38; // 38
    f32 unk3C; // 3C
    s32 unk40; // 40
    s32 unk44; // 44
};

// The states that all soldiers have, as the template makes them for EnemySoldier. The same as EnemyShooterStateBase.
// 0x994 bytes, as far as is known
class EnemySoldierStateBase : public EnemySoldierBase
{
public:
    EnemySoldierStateBase(ActorParam* param, s32 stateNum, EnemySoldier* owner); // 00674F4C
    ~EnemySoldierStateBase(); // 003877A4
    virtual void calc(); // 006747C0 v1C
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 006744F0 v5C
    virtual void onReactionStart(EnemyReactionKind reaction, EnemyDamage* damage); // 00674418 v60
    void enterWait(); // 00673CFC
    void executeWait(); // 00674D84
    void enterWalk(); // 00673D20
    void executeWalk(); // 00674E08
    void exitWalk(SoldierBaseState next); // 00673C08
    void enterSearch(); // 0067409C
    void executeSearch(); // 00673BA8
    void enterFind(); // 00673C3C
    void executeFind(); // 00674C5C
    void exitFind(SoldierBaseState next); // 00673C00
    void enterReaction(); // 00674304
    void executeReaction(); // 00673E0C
    void enterDie(); // 00673BEC
    void executeDie(); // 00674C4C
    void enterAppear(); // 00673F8C
    void executeAppear(); // 00673A84
    void exitAppear(SoldierBaseState next); // 00673F54
    void enterGrassAppear(); // 006743D8
    void executeGrassAppear(); // 00674210
    void exitGrassAppear(SoldierBaseState next); // 006743A8
    void enterAppearAfter(); // 006743C0
    void executeAppearAfter(); // 00674110
    void exitAppearAfter(SoldierBaseState next); // 00674364
    bool onBodyContact(ContactInfo* contact); // 00674A78
    bool onWallContact(ContactInfo* contact); // 006745B0
    void updateModelAndShadow(); // 00674308

    StateMachine<EnemySoldier> mStateMachine; // 90C
    EnemySoldierStateBaseDelegate mGuardContactDelegate; // 930
    EnemySoldierStateBaseDelegate mCollideDelegate; // 940
    EnemySoldierStateBaseModelDelegate mUpdateModelDelegate; // 950
    sead::Vector3f mHitWallNormal; // 960
    s32 mOnFound[2]; // 96C
    s32 mOnReactionEnd[2]; // 974
    s32 mWaitFrames; // 97C
    s32 mAttackWaitFrames; // 980
    s32 mAppearAnim; // 984
    s32 mStuckFrames; // 988
    bool mIsUpdated; // 98C
    bool mIsBlocked; // 98D
    bool mIsAppearing; // 98E
    bool mTurnsFast; // 98F
    bool mIsStuck; // 990
    u8 unk991[0x3];
};
