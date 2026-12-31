#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
struct S_TagSwitchTimer_40C;
struct S_TagSwitchTimer_430;
class TagSwitchTimer;

// 0x4 bytes, as far as is known
struct S_TagSwitchTimer_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_TagSwitchTimer_430
{
    u8 unk0[0x4];
};

// Sets its second flag some seconds after the first one.
// 0x43c bytes
class TagSwitchTimer : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Count = 1,
    };

    SEAD_RTTI_OVERRIDE(TagSwitchTimer, Actor);
    TagSwitchTimer(ActorParam* param); // 0029B290
    ~TagSwitchTimer(); // 0029B618
    virtual void calc(); // 0029B1EC v1C
    virtual bool isInRange(); // 0029B1E4 v34
    void enterWait(); // 0029B198
    void executeWait(); // 0029B264
    void enterCount(); // 0029B19C
    void executeCount(); // 0029B15C

    StateMachine<TagSwitchTimer> mStateMachine; // 40C
    Timer mTimer; // 430
};
