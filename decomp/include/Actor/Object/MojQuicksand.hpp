#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class Animator;
class CollisionBody;
class MojQuicksand;
struct S_001C2280;
struct S_MojQuicksand_41C;
struct S_MojQuicksand_440;
struct S_MojQuicksand_450;

// 0x4 bytes, as far as is known
struct S_MojQuicksand_41C
{
    u8 unk0[0x4];
};

// 0x40 bytes, as far as is known
struct S_001C2280
{
    u8 unk0[0x10];
    sead::Matrix34f unk10; // 10
};

// 0x2e bytes, as far as is known
struct S_MojQuicksand_450
{
    u8 unk0[0x2c];
    u16 unk2C; // 2C
};

// 0x4 bytes, as far as is known
struct S_MojQuicksand_440
{
    u8 unk0[0x4];
};

// Pool of quicksand that can be hidden until its flag is on.
// 0x454 bytes
class MojQuicksand : public Actor
{
public:
    enum State {
        cState_Hide = 0,
        cState_PreAppear = 1,
        cState_Appear = 2,
        cState_Wait = 3,
    };

    SEAD_RTTI_OVERRIDE(MojQuicksand, Actor);
    MojQuicksand(ActorParam* param); // 001C2280
    ~MojQuicksand(); // 001C2B7C
    virtual void calc(); // 001C21A4 v1C
    virtual void postCalc(s32 result); // 001C1E54 v20
    virtual bool isInRange(); // 001C215C v34
    void enterHide(); // 001C1E74
    void updateModel(); // 001C2080
    void executeHide(); // 001C221C
    void enterPreAppear(); // 001C2128
    void executePreAppear(); // 001C1F8C
    void enterAppear(); // 001C1FBC
    void executeAppear(); // 001C1DDC
    void enterWait(); // 001C1EA8
    void executeWait(); // 001C227C

    ActorModel* mModel; // 40C
    Animator* mAnimator; // 410
    Animator* mWaitMaterialAnimator; // 414
    Animator* mStartMaterialAnimator; // 418
    StateMachine<MojQuicksand> mStateMachine; // 41C
    Timer mAppearDelay; // 440
    bool mIsShown; // 44C
    u8 unk44D[0x3];
    CollisionBody* mCollisionBody; // 450
};
