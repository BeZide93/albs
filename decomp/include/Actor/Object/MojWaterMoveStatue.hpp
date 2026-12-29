#pragma once

#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojWaterMoveStatueDelegate.hpp"
#include "Actor/Object/PushPullActor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ContactInfo;
class MojWaterMoveStatue;
struct S_MojWaterMoveStatue_4F8;
struct S_MojWaterMoveStatue_52C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_MojWaterMoveStatue_4F8
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojWaterMoveStatue_52C
{
    u8 unk0[0x4];
};

// A statue that can be pushed and pulled and that flowing water carries along; it comes back when it is lost.
// 0x548 bytes
class MojWaterMoveStatue : public PushPullActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_PushPullMove = 1,
        cState_Revert = 2,
        cState_Water = 3,
        cState_Valley = 4,
        cState_Appear = 5,
    };

    SEAD_RTTI_OVERRIDE(MojWaterMoveStatue, PushPullActor);
    MojWaterMoveStatue(ActorParam* param); // 0035D078
    ~MojWaterMoveStatue(); // 0035D624
    virtual void calc(); // 0035CD60 v1C
    virtual bool isPushHeightWrong(f32 groundHeight, f32 height, f32 tolerance); // 00555CF8 v60
    virtual bool isAtTarget(); // 00555CFC v68
    void enterWait(); // 0035C814
    bool onHit(ContactInfo* contact); // 0035C9B4
    void executeWait(); // 0035CF64
    void enterPushPullMove(); // 0035CCFC
    void executePushPullMove(); // 0035C930
    void enterRevert(); // 0035C8AC
    void executeRevert(); // 0035C758
    void enterWater(); // 0035C838
    void executeWater(); // 0035C6B8
    void enterValley(); // 0035C8D0
    void executeValley(); // 0035C7B0
    void enterAppear(); // 0035C860
    void executeAppear(); // 0035C71C

    ActorModel* mModel; // 4F0
    Shadow* mShadow; // 4F4
    StateMachine<MojWaterMoveStatue> mStateMachine; // 4F8
    s16 mHitCooldown; // 51C
    u8 unk51E[0x2];
    sead::Vector3f mFlowVelocity; // 520
    Timer mTimer; // 52C
    MojWaterMoveStatueDelegate mHitDelegate; // 538
};

bool isHigher(f32 height, f32 otherHeight, f32 tolerance); // 0054EA70
