#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojWaterFlowDelegate.hpp"
#include "Collision/Collider.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionShape;
class ContactInfo;
class MojWaterFlow;
struct S_MojWaterFlow_40C;
struct S_MojWaterFlow_4A4;

// 0x4 bytes, as far as is known
struct S_MojWaterFlow_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojWaterFlow_4A4
{
    u8 unk0[0x4];
};

// A current in the water that carries the player, and statues that move, along its length.
// 0x50c bytes
class MojWaterFlow : public Actor
{
public:
    enum State {
        cState_Off = 0,
        cState_ToOn = 1,
        cState_On = 2,
        cState_ToOff = 3,
    };

    SEAD_RTTI_OVERRIDE(MojWaterFlow, Actor);
    MojWaterFlow(ActorParam* param); // 001C9640
    ~MojWaterFlow(); // 001C9FDC
    virtual void calc(); // 001C9098 v1C
    void enterOff(); // 001C8E40
    bool onHit(ContactInfo* contact); // 001C8F60
    bool filterPlayer(ContactInfo* contact); // 001C8FF8
    void executeOff(); // 001C959C
    void enterToOn(); // 001C8ED0
    void executeToOn(); // 001C960C
    void enterOn(); // 001C8DB0
    void executeOn(); // 001C9028
    void enterToOff(); // 001C8F18
    void executeToOff(); // 001C8D7C

    StateMachine<MojWaterFlow> mStateMachine; // 40C
    ActorModel* mModel; // 430
    s32 unk434; // 434
    Animator* mMaterialAnimator; // 438
    CollisionShape* mShape; // 43C
    Collider mCollider; // 440
    Timer mDelayTimer; // 4A4
    bool mIsFlagInverted; // 4B0
    u8 unk4B1[0x7];
    f32 mLength; // 4B8
    sead::Vector3f mFlowVelocity; // 4BC
    sead::Matrix33f mRotation; // 4C8
    MojWaterFlowDelegate mHitDelegate; // 4EC
    MojWaterFlowDelegate mPlayerFilter; // 4FC
};
