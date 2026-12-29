#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class DropRentalItemParam;
class ObjDropRentalItem;
struct S_0033B070;
struct S_ObjDropRentalItem_414;
struct S_ObjDropRentalItem_420;
struct S_ObjDropRentalItem_42C;
struct S_ObjDropRentalItem_434;
struct S_ObjDropRentalItem_438;

// 0xc bytes, as far as is known
struct S_0033B070
{
    f32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_ObjDropRentalItem_414
{
    u8 unk0[0x4];
};

// 0x2c bytes, as far as is known
struct S_ObjDropRentalItem_420
{
    u8 unk0[0x24];
    sead::SafeString unk24; // 24
};

// 0x4 bytes, as far as is known
struct S_ObjDropRentalItem_438
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_ObjDropRentalItem_434
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x8 bytes, as far as is known
struct S_ObjDropRentalItem_42C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// A rented item that the bird carries away, or that falls to the ground.
// 0x47c bytes
class ObjDropRentalItem : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Drop = 1,
        cState_Chain = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjDropRentalItem, Actor);
    ObjDropRentalItem(ActorParam* param); // 0033B298
    ~ObjDropRentalItem(); // 0033BA7C
    virtual void calc(); // 0033AE10 v1C
    void enterWait(); // 0033AD54
    void updateModel(); // 0033AE94
    void executeWait(); // 0033B294
    void enterDrop(); // 0033ACD8
    void executeDrop(); // 0033B128
    void exitDrop(s32 next); // 0033ACD4
    void enterChain(); // 0033AD64
    void executeChain(); // 0033AA14
    static s32 spawn(sead::Vector3f* position, s32 angle, s16 item); // 0033B070

    ActorModel* mModel; // 40C
    ActorModel* mSecondModel; // 410
    StateMachine<ObjDropRentalItem> mStateMachine; // 414
    Timer mDropTimer; // 438
    f32 mSpeed; // 444
    f32 mChainLength; // 448
    sead::Vector3f mScale; // 44C
    s32 unk458; // 458
    s32 unk45C; // 45C
    s32 unk460; // 460
    sead::Vector3f unk464; // 464
    DropRentalItemParam* mItemParam; // 470
    u16 mBounceNum; // 474
    u8 unk476[0x2];
    s32 mCarrierId; // 478
};
