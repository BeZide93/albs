#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyHagureBoss;
class EnemyHagureHead;
struct S_002A8EFC_;
struct S_C_006DB258_8BC;
struct S_C_006DB258_900;

// 0x4 bytes, as far as is known
struct S_002A8EFC_
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_C_006DB258_8BC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006DB258_900
{
    u8 unk0[0x4];
};

// The head of Stalblind, which flies on its own after the boss has thrown it. It breathes fire and comes back when the boss is beaten.
// 0x910 bytes
class EnemyHagureHead : public EnemyBase
{
public:
    enum State {
        cState_Move = 0,
        cState_Return = 1,
    };

    SEAD_RTTI_OVERRIDE(EnemyHagureHead, EnemyBase);
    EnemyHagureHead(ActorParam* param); // 002A94DC
    ~EnemyHagureHead(); // 002A991C
    virtual bool preCalc(); // 002A8BF4 v18
    virtual void calc(); // 002A8F9C v1C
    void enterMove(); // 002A8E48
    void executeMove(); // 002A9170
    void enterReturn(); // 002A8EB0
    void executeReturn(); // 002A8BF8
    EnemyHagureBoss* getBoss(); // 002A90E8

    StateMachine<EnemyHagureHead> mStateMachine; // 8BC
    f32 mSpeed; // 8E0
    f32 mAlpha; // 8E4
    f32 mHoverHeight; // 8E8
    s32 mMoveAngle; // 8EC
    s32 mCurveAngle; // 8F0
    Timer unk8F4; // 8F4
    Timer mFireTimer; // 900
    u8 mStep; // 90C
    bool mBreathesFire; // 90D
    u8 unk90E[0x2];
};

void spawnHagureHead(sead::Vector3f* position, s32 angle, s32* parentId); // 002A8EFC

extern s32 sEnemyHagureHeadSpinStep;
