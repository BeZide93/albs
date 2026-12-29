#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/LittleBirdAnim.hpp"
#include "Actor/Object/LittleBirdKind.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class ObjLittleBird;
struct S_0024A434;
struct S_0065F7E8;
struct S_ObjLittleBird_41C;
struct S_ObjLittleBird_458;
class Shadow;

// 0x8c bytes, as far as is known
struct S_0024A434
{
    u8 unk0[0x88];
    f32 unk88; // 88
};

// 0x4 bytes, as far as is known
struct S_ObjLittleBird_41C
{
    u8 unk0[0x4];
};

// 0x8 bytes, as far as is known
struct S_0065F7E8
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_ObjLittleBird_458
{
    u8 unk0[0x4];
};

// A small bird: waits on the ground or on someone's head, flies through the picture, and flees from Link.
// 0x48c bytes
class ObjLittleBird : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Fly = 1,
        cState_Escape = 2,
        cState_OnNpcBridgeMan = 3,
        cState_OutScreen = 4,
        cState_RailMove = 5,
        cState_Return = 6,
    };

    SEAD_RTTI_OVERRIDE(ObjLittleBird, Actor);
    ObjLittleBird(ActorParam* param); // 0024B360
    ~ObjLittleBird(); // 0024BBD0
    virtual void calc(); // 0024B170 v1C
    virtual void postCalc(s32 result); // 0024A518 v20
    virtual bool isInRange(); // 0024B114 v34
    void enterWait(); // 0024A750
    void playMaterialAnim(s32 anim, f32 frame, f32 speed); // 0024AD28
    void playAnim(LittleBirdAnim anim, f32 frame, f32 speed); // 0024ADF4
    void executeWait(); // 0024B2F0
    void enterFly(); // 0024A6C0
    void executeFly(); // 0024B24C
    void enterEscape(); // 0024AB18
    void executeEscape(); // 0024A224
    void enterOnNpcBridgeMan(); // 0024B158
    void executeOnNpcBridgeMan(); // 0024B040
    void enterOutScreen(); // 0024AC98
    void executeOutScreen(); // 0024AA74
    void enterRailMove(); // 0024AC3C
    void executeRailMove(); // 0024A77C
    void enterReturn(); // 0024AB60
    void executeReturn(); // 0024A434
    void updateEscape(); // 0024A228
    bool findPerch(); // 0024AEBC

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mMaterialAnimator; // 414
    Shadow* mShadow; // 418
    StateMachine<ObjLittleBird> mStateMachine; // 41C
    LittleBirdKind mKind; // 440
    u8 unk441[0x3];
    s32 mStep; // 444
    s32 mFlyStep; // 448
    sead::Vector3f mScale; // 44C
    Timer mOutScreenTimer; // 458
    sead::Vector3f mRailStart; // 464
    f32 mRailLength; // 470
    s32 mPerchActorId; // 474
    f32 mPerchOffsetZ; // 478
    sead::Vector3f mReturnStart; // 47C
    f32 mReturnDistance; // 488
};

extern s32 cActorId_NpcBridgeMan;
