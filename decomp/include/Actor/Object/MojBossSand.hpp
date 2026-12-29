#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class CollisionBody;
class MojBossSand;
struct S_MojBossSand_40C;
struct S_MojBossSand_430;

// 0x4 bytes, as far as is known
struct S_MojBossSand_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_MojBossSand_430
{
    u8 unk0[0x4];
};

// A floor of sand that sinks away when flag 0 is set and comes up again after flag 1.
// 0x454 bytes
class MojBossSand : public Actor
{
public:
    enum State {
        cState_Stay = 0,
        cState_Fall = 1,
        cState_Hide = 2,
        cState_Rise = 3,
        cState_Done = 4,
    };

    SEAD_RTTI_OVERRIDE(MojBossSand, Actor);
    MojBossSand(ActorParam* param); // 001732B4
    ~MojBossSand(); // 00173818
    virtual void postCalc(s32 result); // 00172B74 v20
    virtual bool isInRange(); // 00173130 v34
    void enterStay(); // 00172CBC
    void updateBody(); // 00172CC0
    void executeStay(); // 00173288
    void enterFall(); // 00172C14
    void executeFall(); // 00173164
    void enterHide(); // 00172C4C
    void executeHide(); // 001731D4
    void enterRise(); // 00172C78
    void executeRise(); // 00173218
    void enterDone(); // 00172C00
    void executeDone(); // 00173160

    StateMachine<MojBossSand> mStateMachine; // 40C
    Timer mTimer; // 430
    ActorModel* mModel; // 43C
    CollisionBody* mBody; // 440
    f32 mHalfHeight; // 444
    f32 mFadeOutSpeed; // 448
    f32 mFadeInSpeed; // 44C
    f32 mAlpha; // 450
};
