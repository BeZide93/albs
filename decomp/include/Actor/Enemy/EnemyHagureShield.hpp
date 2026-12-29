#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyHagureShield;
struct S_C_006E13B8_8BC;
struct S_C_006E13B8_8C8;
struct S_C_006E13B8_8C8_0;
struct S_C_006E13B8_8D4;
struct S_C_006E13B8_8DC;
struct S_C_006E13B8_934;

// 0x4 bytes, as far as is known
struct S_C_006E13B8_8BC
{
    u8 unk0[0x4];
};

// 0xc bytes, as far as is known
struct S_C_006E13B8_8C8_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_C_006E13B8_934
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_C_006E13B8_8DC
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006E13B8_8C8
{
    S_C_006E13B8_8C8_0* unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_C_006E13B8_8D4
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// The shield that flies off and disappears after 50 frames.
// 0x940 bytes
class EnemyHagureShield : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
    };

    SEAD_RTTI_OVERRIDE(EnemyHagureShield, EnemyBase);
    EnemyHagureShield(ActorParam* param); // 0032F6CC
    ~EnemyHagureShield(); // 0032FAB4
    virtual void calc(); // 0032F578 v1C
    void updateModelMatrix(); // 0032F488
    void enterMove(); // 0032F52C
    void executeMove(); // 0032F620

    StateMachine<EnemyHagureShield> mStateMachine; // 8BC
    sead::Vector3f mMoveStartPosition; // 8E0
    sead::Matrix34f mBaseMatrix; // 8EC
    f32 unk91C; // 91C
    s32 mAngleX; // 920
    s32 mAngleZ; // 924
    s32 mAngleSpeedX; // 928
    s32 mAngleSpeedY; // 92C
    s32 mAngleSpeedZ; // 930
    Timer mLifeTimer; // 934
};
