#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/AreaDropBaseDelegate.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class AreaDropBase;
class CollisionShape;
struct S_004E0CEC;
struct S_004E0CEC_;
struct S_00663D20;

// 0xc bytes, as far as is known
struct S_004E0CEC
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0xc bytes, as far as is known
struct S_004E0CEC_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_00663D20
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Base of the areas around trees that let things fall when the player dashes into them.
// 0x448 bytes
class AreaDropBase : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_End = 1,
    };

    SEAD_RTTI_OVERRIDE(AreaDropBase, Actor);
    AreaDropBase(ActorParam* param); // 002E0DAC
    ~AreaDropBase(); // 002E116C
    virtual void calc(); // 002E0B68 v1C
    virtual sead::SafeString* getEventPlayerName(); // 00548148 v48
    virtual void drop() = 0; // v4C
    void dropBomb(); // 002E0510
    void dropApple(); // 002E0820
    void dropItem(s16 item); // 002E0994
    void enterWait(); // 002E0B5C
    void executeWait(); // 002E0BE4
    void enterEnd(); // 002E0B50
    void executeEnd(); // 002E0BE0
    bool contains(sead::Vector3f* position); // 00548068

    StateMachine<AreaDropBase> mStateMachine; // 40C
    CollisionShape* mAreaShape; // 430
    AreaDropBaseDelegate mDelegate; // 434
    bool mIsEnd; // 444
    u8 unk445[0x3];
};

inline AreaDropBase::~AreaDropBase()
{

}

s32 func_004E0CEC(s32 a0, S_004E0CEC* a1, S_004E0CEC_* a2); // 004E0CEC
