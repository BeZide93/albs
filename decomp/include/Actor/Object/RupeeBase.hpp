#pragma once

#include "Actor/Item/PickupItemTypes.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/RupeeDelegate.hpp"
#include "Actor/Object/RupeeKind.hpp"
#include "Actor/Object/RupeeMode.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class Animator;
class Event;
class RupeeBase;
struct S_C_006D16A0_4D4;
struct S_C_006D16A0_548;

// 0x4 bytes, as far as is known
struct S_C_006D16A0_4D4
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006D16A0_548
{
    u8 unk0[0x4];
};

// A rupee of any color. How it came into the world (RupeeMode) decides in which state it starts.
// 0x558 bytes, as far as is known
class RupeeBase : public PickupItem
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
        cState_Rock = 7,
        cState_GetDemo = 8,
        cState_TreasureBox = 9,
        cState_RuralStadium = 10,
        cState_FloorBreak = 11,
        cState_RuralColosseum = 12,
        cState_Ku = 13,
        cState_HappyLake = 14,
        cState_Tree = 15,
        cState_RupeeFountain = 16,
        cState_Erase = 17,
    };

    SEAD_RTTI_OVERRIDE(RupeeBase, PickupItem);
    RupeeBase(ActorParam* param); // 001D7B04
    ~RupeeBase(); // 001D8658
    virtual bool preCalc(); // 001D64A8 v18
    virtual void calc(); // 001D74E8 v1C
    virtual void postCalc(s32 result); // 001D66C0 v20
    virtual void onEventCalc(Event* event); // 001D6D94 v28
    virtual bool onPlayerTouch(s32 hitKind); // 001D7238 v4C
    virtual void onPullStart(); // 001D76C0 v54
    virtual void onPullEnd(); // 001D6464 v58
    void executeBound(); // 001D628C
    bool isLit(); // 001D656C
    void enterBound(); // 001D6A74
    bool usesGetDemo(); // 001D6AFC
    void onGetDemoEnd(); // 001D6CA8
    void enterBlow(); // 001D68B0
    void executeBlow(); // 001D76D8
    void enterFall(); // 001D68D0
    void executeFall(); // 001D7744
    void enterStop(); // 001D6924
    void executeStop(); // 001D7950
    void enterCarry(); // 001D6AC8
    void executeCarry(); // 001D645C
    void enterWaterFloat(); // 001D6E38
    void executeWaterFloat(); // 001D6CA4
    void enterShrink(); // 001D6C68
    void executeShrink(); // 001D6548
    void enterRock(); // 001D6920
    void executeRock(); // 001D7844
    void enterGetDemo(); // 001D6CFC
    void executeGetDemo(); // 001D6704
    void enterTreasureBox(); // 001D6F84
    void executeTreasureBox(); // 001D6D00
    void enterRuralStadium(); // 001D6FA8
    void executeRuralStadium(); // 001D6D04
    void enterFloorBreak(); // 001D6E28
    void executeFloorBreak(); // 001D6B40
    void enterRuralColosseum(); // 001D6FC4
    void executeRuralColosseum(); // 001D6E64
    void enterKu(); // 001D64D4
    void executeKu(); // 001D7348
    void enterHappyLake(); // 001D6DE0
    void executeHappyLake(); // 001D6994
    void enterTree(); // 001D6988
    void executeTree(); // 001D79E4
    void enterRupeeFountain(); // 001D6FC0
    void executeRupeeFountain(); // 001D6DE4
    void enterErase(); // 001D6ACC
    void executeErase(); // 001D6460
    void playBoundSound(); // 001D681C

    StateMachine<RupeeBase> mStateMachine; // 4D4
    Timer mTimer; // 4F8
    f32 unk504; // 504
    f32 mBoundHeight; // 508
    f32 mPrevBoundHeight; // 50C
    s32 mRupeeNum; // 510
    RupeeMode mMode; // 514
    RupeeKind mKind; // 515
    u8 mBounceNum; // 516
    u8 unk517[0x1];
    Animator* mAnimator; // 518
    RupeeDelegate mGetDemoDelegate; // 51C
    bool mNeedsGetDemo; // 52C
    bool mIsBoundSoundReady; // 52D
    u8 mStadiumStep; // 52E
    u8 unk52F[0x1];
    sead::Vector3f mTargetPosition; // 530
    bool mHasLanded; // 53C
    u8 unk53D[0x3];
    f32 mFlightStartY; // 540
    f32 mFlightDrop; // 544
    Timer mWaitTimer; // 548
    bool mHasBounced; // 554
    bool mIsInDark; // 555
    u8 unk556; // 556
    u8 unk557[0x1];
};

inline RupeeBase::~RupeeBase()
{

}

s32 getRupeeValue(s32 kind); // 001D6738
f32 getRupeeColorFrame(s32 kind, s32 variant); // 001D6794

extern u8 data_006F0EAC[];
