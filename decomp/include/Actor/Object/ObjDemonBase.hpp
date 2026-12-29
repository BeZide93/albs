#pragma once

#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/DemonAppearKind.hpp"
#include "Actor/Object/DemonKind.hpp"
#include "Actor/Object/ObjDemonDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Event;

// The monster parts Monster Guts, Monster Horn and Monster Tail to pick up.
// 0x510 bytes
class ObjDemonBase : public PickupItem
{
public:
    enum State {
        cState_Blow = 0,
        cState_Fall = 1,
        cState_Stop = 2,
        cState_Carry = 3,
        cState_WaterFloat = 4,
        cState_Shrink = 5,
        cState_GetDemo = 6,
        cState_TreasureBox = 7,
        cState_Erase = 8,
        cState_Lava = 9,
    };

    SEAD_RTTI_OVERRIDE(ObjDemonBase, PickupItem);
    ObjDemonBase(ActorParam* param); // 001CD73C
    ~ObjDemonBase(); // 001CDDC0
    virtual void calc(); // 001CD438 v1C
    virtual void onEventCalc(Event* event); // 001CD15C v28
    virtual bool onPlayerTouch(s32 hitKind); // 001CD2E4 v4C
    virtual void onPullStart(); // 001CD558 v54
    virtual void onPullEnd(); // 001CCEF4 v58
    void enterBlow(); // 001CCFA4
    void executeBlow(); // 001CD570
    void enterFall(); // 001CCFC4
    void executeFall(); // 001CD5DC
    void enterStop(); // 001CD024
    void executeStop(); // 001CD6C4
    void enterCarry(); // 001CD064
    void executeCarry(); // 001CCEEC
    void enterWaterFloat(); // 001CD1A8
    void executeWaterFloat(); // 001CD0F4
    void enterShrink(); // 001CD0D0
    void executeShrink(); // 001CCF2C
    void enterGetDemo(); // 001CD158
    void executeGetDemo(); // 001CCF50
    void enterTreasureBox(); // 001CD1D4
    void executeTreasureBox(); // 0037CC28
    void enterErase(); // 001CD068
    void executeErase(); // 001CCEF0
    void enterLava(); // 001CCFF4
    void executeLava(); // 001CD6C0
    bool isFirst(); // 001CD098
    void onGetDemoStart(); // 001CD0F8
    static void create(sead::Vector3f* position, s16 kind, s16 appearKind, s16 room); // 001CD204

    StateMachine<ObjDemonBase> mStateMachine; // 4D4
    DemonAppearKind mAppearKind; // 4F8
    DemonKind mKind; // 4F9
    u8 unk4FA[0x2];
    ObjDemonDelegate mGetDemoDelegate; // 4FC
    bool mIsGetDemoRequested; // 50C
    u8 unk50D[0x3];
};

inline ObjDemonBase::~ObjDemonBase()
{

}
