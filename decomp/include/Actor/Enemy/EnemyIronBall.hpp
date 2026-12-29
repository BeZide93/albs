#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyIronBall;
class RailMover;
struct S_00217A0C;
struct S_C_006D2DBC_8C0;

// 0x3c4 bytes, as far as is known
struct S_00217A0C
{
    u8 unk0[0x4];
    u8 unk4; // 4
    u8 unk5[0x45];
    s16 unk4A; // 4A
    u8 unk4C[0x374];
    s32 unk3C0; // 3C0
};

// 0x4 bytes, as far as is known
struct S_C_006D2DBC_8C0
{
    u8 unk0[0x4];
};

// Rolls along a rail until its flag is set, then shrinks away; mArgs[1] doubles its attack.
// 0x908 bytes
class EnemyIronBall : public EnemyBase
{
public:
    enum State {
        cState_Wait = 0,
        cState_RailTrail = 1,
        cState_Erase = 2,
    };

    SEAD_RTTI_OVERRIDE(EnemyIronBall, EnemyBase);
    EnemyIronBall(ActorParam* param); // 0021807C
    ~EnemyIronBall(); // 00218674
    virtual void calc(); // 00217E58 v1C
    virtual void postCalc(s32 result); // 00217C80 v20
    virtual bool calcOutOfRange(); // 00217DC0 v38
    virtual f32 getAttackRate(bool isFirst); // 00531968 v50
    void enterWait(); // 00217C84
    void executeWait(); // 00218078
    void enterRailTrail(); // 00217E54
    void executeRailTrail(); // 00217CD4
    void enterErase(); // 00217C94
    void executeErase(); // 00217978
    void updateSound(); // 00217A0C

    RailMover* mRailMover; // 8BC
    StateMachine<EnemyIronBall> mStateMachine; // 8C0
    Timer mEraseTimer; // 8E4
    f32 mNormalScale; // 8F0
    s32 mRecoilWaitFrames; // 8F4
    sead::Vector3f mLastMove; // 8F8
    bool mHasPlayedAppearSound; // 904
    u8 unk905[0x3];
};
