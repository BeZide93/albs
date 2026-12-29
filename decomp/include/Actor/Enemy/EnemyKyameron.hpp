#pragma once

#include "Actor/Enemy/EnemyBase.hpp"
#include "Actor/Enemy/EnemyKyameronDelegate.hpp"
#include "Actor/Enemy/EnemyReactionKind.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class ContactInfo;
class EnemyDamage;
class EnemyKyameron;
struct S_00218B9C;
struct S_00218EEC;
struct S_C_006D3074_8BC;
struct S_C_006D3074_8F0;

// 0x4 bytes, as far as is known
struct S_C_006D3074_8BC
{
    u8 unk0[0x4];
};

// 0x900 bytes, as far as is known
struct S_00218B9C
{
    u8 unk0[0x8f4];
    s32 unk8F4; // 8F4
    s32 unk8F8; // 8F8
    u8 unk8FC; // 8FC
    u8 unk8FD[0x3];
};

// 0x4 bytes, as far as is known
struct S_C_006D3074_8F0
{
    u8 unk0[0x4];
};

// 0x2e bytes, as far as is known
struct S_00218EEC
{
    u8 unk0[0x2a];
    s16 unk2A; // 2A
    u16 unk2C; // 2C
};

// Flies diagonally, bounces off walls and breaks when it hits something or after three seconds.
// 0x900 bytes
class EnemyKyameron : public EnemyBase
{
public:
    enum State {
        cState_Appear = 0,
        cState_Move = 1,
        cState_Reaction = 2,
        cState_Die = 3,
    };

    SEAD_RTTI_OVERRIDE(EnemyKyameron, EnemyBase);
    EnemyKyameron(ActorParam* param); // 00218EEC
    ~EnemyKyameron(); // 00219530
    virtual void calc(); // 00218AA0 v1C
    virtual void postCalc(s32 result); // 002186EC v20
    virtual EnemyReactionKind selectReaction(EnemyReactionKind reaction, EnemyDamage* damage); // 002189B8 v5C
    void updateHeight(); // 00218798
    void enterAppear(); // 002188A0
    void executeAppear(); // 002186BC
    void enterMove(); // 00218750
    void executeMove(); // 00218D20
    void enterReaction(); // 002189B4
    void executeReaction(); // 00218760
    void enterDie(); // 00218748
    void executeDie(); // 00218B8C
    bool onCollide(ContactInfo* contact); // 00218B9C

    StateMachine<EnemyKyameron> mStateMachine; // 8BC
    EnemyKyameronDelegate mCollideDelegate; // 8E0
    s32 mMoveTime; // 8F0
    s32 mMoveAngle; // 8F4
    s32 mBounceAngle; // 8F8
    bool mHasBounced; // 8FC
    bool mFollowsSurface; // 8FD
    u8 unk8FE[0x2];
};
