#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKuChaseDelegate.hpp"
#include "Actor/Enemy/EnemyKuChaseJointCallback.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyKuChase;
class EnemyParam;
class HitInfo;
struct S_001A9468;
struct S_001A991C;
struct S_C_006CE800_8BC;
struct S_C_006CE800_8E4;
struct S_C_006CE800_8F4;
struct S_C_006CE800_900;
struct S_C_006CE800_920;

// 0x4 bytes, as far as is known
struct S_C_006CE800_8BC
{
    u8 unk0[0x4];
};

// 0x8fc bytes, as far as is known
struct S_001A9468
{
    u8 unk0[0x3d0];
    sead::Vector3f unk3D0; // 3D0
    u8 unk3DC[0x518];
    s32 unk8F4; // 8F4
    s32 unk8F8; // 8F8
};

// 0x22 bytes, as far as is known
struct S_001A991C
{
    u8 unk0[0x20];
    u16 unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_C_006CE800_8F4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE800_900
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE800_920
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006CE800_8E4
{
    u8 unk0[0x4];
};

// Zora that swims after the player and climbs onto land to chase them.
// 0x948 bytes
class EnemyKuChase : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_ToFieldSt = 1,
        cState_ToFieldEd = 2,
        cState_Chase = 3,
        cState_Reaction = 4,
        cState_Return = 5,
        cState_ToWaterSt = 6,
        cState_ToWaterEd = 7,
        cState_Die = 8,
    };

    SEAD_RTTI_OVERRIDE(EnemyKuChase, EnemyBase);
    EnemyKuChase(ActorParam* param); // 001A9CC4
    ~EnemyKuChase(); // 001AA3D4
    virtual void calc(); // 001A993C v1C
    virtual f32 getDamageRate(HitInfo* hit); // 001A93F0 v54
    void enterWait(); // 001A9098
    void executeWait(); // 001A9B8C
    void enterToFieldSt(); // 001A9814
    void executeToFieldSt(); // 001A92F4
    void enterToFieldEd(); // 001A97D8
    void executeToFieldEd(); // 001A92CC
    void enterChase(); // 001A9234
    void executeChase(); // 001A8B48
    void enterReaction(); // 001A9744
    void executeReaction(); // 001A9170
    void enterReturn(); // 001A9428
    void executeReturn(); // 001A8E1C
    void enterToWaterSt(); // 001A98D8
    void executeToWaterSt(); // 001A93BC
    void enterToWaterEd(); // 001A985C
    void executeToWaterEd(); // 001A9330
    void enterDie(); // 001A8F8C
    void executeDie(); // 001A9B7C
    void lookAtPlayer(); // 001A91A8
    F3 chooseTargetOffset(); // 001A9468
    bool isWaterAhead(); // 001A9610
    bool filterWater(ContactInfo* contact); // 001A991C

    StateMachine<EnemyKuChase> mStateMachine; // 8BC
    u8 unk8E0; // 8E0
    u8 unk8E1[0x3];
    Timer mWaitTimer; // 8E4
    f32 mSpeed; // 8F0
    Timer mChaseTimer; // 8F4
    Timer mTargetTimer; // 900
    sead::Vector3f mTargetOffset; // 90C
    f32 unk918; // 918
    f32 mLandShadowScale; // 91C
    s32 mWaterFrames; // 920
    EnemyKuChaseDelegate mWaterFilter; // 924
    EnemyKuChaseJointCallback mJointCallback; // 934
    s32 mTargetHeadAngle; // 944
};

extern EnemyParam sEnemyKuChaseParam;
