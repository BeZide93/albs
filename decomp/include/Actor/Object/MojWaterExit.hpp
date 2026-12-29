#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/Object/MojWaterExitJointCallback.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class MojWaterExit;
struct S_001C811C;
struct S_MojWaterExit_430;

// 0x4 bytes, as far as is known
struct S_MojWaterExit_430
{
    u8 unk0[0x4];
};

// 0x30 bytes, as far as is known
struct S_001C811C
{
    u8 unk0[0x10];
    f32 unk10; // 10
    sead::Vector3f* unk14; // 14
    sead::Vector3f* unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    u16 unk28; // 28
    u16 unk2A; // 2A
    u8 unk2C[0x2];
    u16 unk2E; // 2E
};

// Way out of the water that opens and closes with its flag.
// 0x464 bytes
class MojWaterExit : public Actor
{
public:
    enum State {
        cState_Close = 0,
        cState_WaitToOpen = 1,
        cState_ToOpen = 2,
        cState_Open = 3,
        cState_WaitToClose = 4,
        cState_ToClose = 5,
    };

    SEAD_RTTI_OVERRIDE(MojWaterExit, Actor);
    MojWaterExit(ActorParam* param); // 001C811C
    ~MojWaterExit(); // 001C8D78
    virtual void calc(); // 001C800C v1C
    void executeClose(); // 001C7B48
    void enterClose(); // 001C7DB0
    s32 findModelResource(const sead::SafeString& name); // 005279FC
    void enterWaitToOpen(); // 001C7F7C
    void executeWaitToOpen(); // 001C7ED8
    void enterToOpen(); // 001C7E90
    void executeToOpen(); // 001C7BB4
    void enterOpen(); // 001C7CE4
    void executeOpen(); // 001C80A4
    void enterWaitToClose(); // 001C7FC4
    void executeWaitToClose(); // 001C7F4C
    void enterToClose(); // 001C7F08
    void executeToClose(); // 001C7C4C

    MojWaterExitJointCallback mJointCallback; // 40C
    CollisionBody* mCollisionBody; // 424
    ActorModel* mModel; // 428
    Animator* mAnimator; // 42C
    StateMachine<MojWaterExit> mStateMachine; // 430
    Timer mWaitTimer; // 454
    bool mIsFlagInverted; // 460
    u8 unk461[0x3];
};

extern sead::SafeString sMojWaterExitAnimNames[1];
