#pragma once

#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class EnemyShadowLink;
class ObjApple;
struct S_0037D62C;
struct S_004D74A8_620;
struct S_ObjApple_4D4;
struct S_ObjApple_4F8;
struct S_ObjApple_550;

// 0xc bytes, as far as is known
struct S_0037D62C
{
    s32 unk0; // 0
    f32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_004D74A8_620
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjApple_550
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjApple_4D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjApple_4F8
{
    u8 unk0[0x4];
};

// 0x554 bytes
class ObjApple : public PickupItem
{
public:
    enum State {
        cState_Fall = 0,
        cState_Stop = 1,
        cState_Fruit = 2,
        cState_DropAroundTree = 3,
        cState_DropByArea = 4,
        cState_Carry = 5,
        cState_WaterFloat = 6,
        cState_Shrink = 7,
    };

    SEAD_RTTI_OVERRIDE(ObjApple, PickupItem);
    ObjApple(ActorParam* param); // 004E10A4
    ~ObjApple(); // 004E16E0
    virtual void calc(); // 004E0EF4 v1C
    virtual bool onPlayerTouch(s32 hitKind); // 004E0E44 v4C
    virtual bool onShadowLinkTouch(EnemyShadowLink* shadowLink); // 004E0400 v50
    virtual void onPullStart(); // 004E0FB4 v54
    virtual void onPullEnd(); // 004E00AC v58
    void updateModel(sead::Matrix34f* rotation, sead::Vector3f* position); // 0037D62C
    void enterFall(); // 004E0108
    void executeFall(); // 004E0FCC
    void enterStop(); // 004E0138
    void executeStop(); // 004E1070
    void enterFruit(); // 004E0188
    void executeFruit(); // 004E00A8
    void enterDropAroundTree(); // 004E0AF4
    void executeDropAroundTree(); // 004E0550
    void enterDropByArea(); // 004E0948
    void executeDropByArea(); // 004E0210
    void enterCarry(); // 004E0184
    void executeCarry(); // 004E00A4
    void enterWaterFloat(); // 004E0AC8
    void executeWaterFloat(); // 004E03FC
    void enterShrink(); // 004E03D8
    void executeShrink(); // 004E00E4

    StateMachine<ObjApple> mStateMachine; // 4D4
    Timer mMoveTimer; // 4F8
    sead::Vector3f mDropPosition; // 504
    sead::Vector3f mDropGoal; // 510
    sead::Vector3f mGoalVelocity; // 51C
    sead::Quatf mRotation; // 528
    sead::Quatf mGoalRotation; // 538
    f32 mHangRate; // 548
    f32 mDropDistance; // 54C
    s32 mBounceNum; // 550
};

extern s32 cActorId_ObjAppleGreen;
