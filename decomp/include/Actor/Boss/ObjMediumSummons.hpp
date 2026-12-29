#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ObjMediumSummons;
struct S_00317788;
struct S_00317788_0;
struct S_003178B4;
struct S_003178B4_;
struct S_003178B4__;
struct S_00664ED8;
struct S_ObjMediumSummons_40C;

// 0x4 bytes, as far as is known
struct S_ObjMediumSummons_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_00317788
{
    S_00317788_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003178B4__
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003178B4
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003178B4_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00664ED8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x2e4 bytes, as far as is known
struct S_00317788_0
{
    u8 unk0[0x50];
    s32 unk50; // 50
    u8 unk54[0x28c];
    s32 unk2E0; // 2E0
};

// The magic of Yuga out of which soldiers appear.
// 0x440 bytes
class ObjMediumSummons : public Actor
{
public:
    enum State {
        cState_Appear = 0,
        cState_Summon = 1,
        cState_Erase = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjMediumSummons, Actor);
    ObjMediumSummons(ActorParam* param); // 00317A18
    ~ObjMediumSummons(); // 00317EC4
    virtual void calc(); // 003179A0 v1C
    void executeAppear(); // 00317350
    void enterAppear(); // 003175F4
    void enterSummon(); // 00317788
    void executeSummon(); // 00317374
    void enterErase(); // 003175F0
    void executeErase(); // 00317344
    void spawnSoldier(); // 00317414
    void fadeEffect(); // 00317820

    StateMachine<ObjMediumSummons> mStateMachine; // 40C
    xlink::HandleELink mEffect; // 430
    s32 mKind; // 438
    bool mReplacesSoldiers; // 43C
    u8 unk43D[0x3];
};

void requestMediumSummons(sead::Vector3f* position, s32* angle, s32* parentId, s16 kind, bool isPaint, s32* angleX, bool replacesSoldiers); // 003178B4

extern s32 cActorId_ObjMediumSummons;
extern s32 cActorId_EnemySoldierGreen;
extern s32 cActorId_EnemySoldierBlue;
extern s32 cActorId_EnemySoldierGreenSpear;
extern s32 cActorId_EnemySoldierRedSpear;
extern s32 cActorId_EnemyShooterSpear;
extern s32 cActorId_EnemyMoriblinSword;
extern s32 cActorId_EnemyMoriblinSpear;
extern sead::SafeString sObjMediumSummonsAnimNames[10];
