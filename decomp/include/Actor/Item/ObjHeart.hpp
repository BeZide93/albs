#pragma once

#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class EnemyShadowLink;
class ObjHeart;
struct S_ObjHeart_4DC;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjHeart_4DC
{
    u8 unk0[0x4];
};

// 0x518 bytes
class ObjHeart : public PickupItem
{
public:
    enum State {
        cState_Blow = 0,
        cState_Fall = 1,
        cState_Stop = 2,
        cState_WaterFloat = 3,
        cState_Shrink = 4,
        cState_Carry = 5,
    };

    SEAD_RTTI_OVERRIDE(ObjHeart, PickupItem);
    ObjHeart(ActorParam* param); // 004E8B98
    ~ObjHeart(); // 004E90E8
    virtual void calc(); // 0037D474 v1C
    virtual s32 onSignal(s32 signal); // 004E85FC v30
    virtual bool isInRange(); // 004E87A0 v34
    virtual bool onPlayerTouch(s32 hitKind); // 004E8860 v4C
    virtual bool onShadowLinkTouch(EnemyShadowLink* shadowLink); // 004E86FC v50
    virtual void onPullStart(); // 004E88E8 v54
    virtual void onPullEnd(); // 004E85A0 v58
    void enterBlow(); // 004E8618
    void executeBlow(); // 004E8900
    void enterFall(); // 004E8650
    void executeFall(); // 004E89CC
    void enterStop(); // 004E8690
    void executeStop(); // 004E8B2C
    void enterWaterFloat(); // 004E8774
    void executeWaterFloat(); // 004E86F8
    void enterShrink(); // 004E86D4
    void executeShrink(); // 004E85D8
    void enterCarry(); // 004E86D0
    void executeCarry(); // 004E859C

    ActorModel* mHeartModel; // 4D4
    Shadow* mHeartShadow; // 4D8
    StateMachine<ObjHeart> mStateMachine; // 4DC
    Timer mTimer; // 500
    s32 mSwayPhase; // 50C
    s32 mSwaySpeed; // 510
    bool mIsDropped; // 514
    u8 unk515[0x3];
};
