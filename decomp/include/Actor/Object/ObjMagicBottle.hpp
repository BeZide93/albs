#pragma once

#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/ObjMagicBottleDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Event;
class ObjMagicBottle;
struct S_ObjMagicBottle_4DC;
struct S_ObjMagicBottle_534;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjMagicBottle_4DC
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_ObjMagicBottle_534
{
    u8 unk0[0x4];
};

// A bottle of magic that bounces when it is dropped and fills up the whole gauge.
// 0x540 bytes
class ObjMagicBottle : public PickupItem
{
public:
    enum State {
        cState_Bound = 0,
        cState_Blow = 1,
        cState_Fall = 2,
        cState_Stop = 3,
        cState_Carry = 4,
        cState_WaterFloat = 5,
        cState_Shrink = 6,
        cState_GetDemo = 7,
    };

    SEAD_RTTI_OVERRIDE(ObjMagicBottle, PickupItem);
    ObjMagicBottle(ActorParam* param); // 00288698
    ~ObjMagicBottle(); // 00288C7C
    virtual void calc(); // 0028838C v1C
    virtual void postCalc(s32 result); // 00287FA0 v20
    virtual void onEventCalc(Event* event); // 002881BC v28
    virtual bool onPlayerTouch(s32 hitKind); // 002882B4 v4C
    virtual void onPullStart(); // 0028848C v54
    virtual void onPullEnd(); // 00287F44 v58
    void executeBound(); // 00287D70
    void enterBound(); // 002880F0
    void onGetDemoStart(); // 00288168
    void enterBlow(); // 00288020
    void executeBlow(); // 002884A4
    void enterFall(); // 00288040
    void executeFall(); // 00288510
    void enterStop(); // 00288090
    void executeStop(); // 00288604
    void enterCarry(); // 0028813C
    void executeCarry(); // 00287F40
    void enterWaterFloat(); // 002881F8
    void executeWaterFloat(); // 00288164
    void enterShrink(); // 00288140
    void executeShrink(); // 00287F7C
    void enterGetDemo(); // 002881B8
    void executeGetDemo(); // 00287FE4

    ActorModel* mBottleModel; // 4D4
    Shadow* mBottleShadow; // 4D8
    StateMachine<ObjMagicBottle> mStateMachine; // 4DC
    Timer mBoundTimer; // 500
    f32 mHalfSizeY; // 50C
    f32 unk510; // 510
    f32 mPrevBoundHeight; // 514
    u8 mIsDropped; // 518
    u8 unk519[0x3];
    f32 mBoundHeight; // 51C
    ObjMagicBottleDelegate mGetDemoDelegate; // 520
    bool mIsBoundSoundReady; // 530
    bool mNeedsGetDemo; // 531
    u8 unk532[0x2];
    Timer mFallTimer; // 534
};
