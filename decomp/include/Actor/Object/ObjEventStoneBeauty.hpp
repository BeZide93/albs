#pragma once

#include "Actor/Actor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorModel;
class ActorParam;
class ObjEventStoneBeauty;
struct S_ObjEventStoneBeauty_40C;
class Shadow;

// 0x4 bytes, as far as is known
struct S_ObjEventStoneBeauty_40C
{
    u8 unk0[0x4];
};

// Stone statue thrown in a scene: flies from the player to its place in a second.
// 0x43c bytes
class ObjEventStoneBeauty : public Actor
{
public:
    enum State {
        cState_ThrowWait = 0,
        cState_Throw = 1,
        cState_Wait = 2,
    };

    SEAD_RTTI_OVERRIDE(ObjEventStoneBeauty, Actor);
    ObjEventStoneBeauty(ActorParam* param); // 00376068
    ~ObjEventStoneBeauty(); // 00376548
    virtual void calc(); // 00375FBC v1C
    void executeThrowWait(); // 00375F5C
    void enterThrowWait(); // 00375F88
    void enterThrow(); // 00375EA4
    void executeThrow(); // 00375C40
    void enterWait(); // 00375E3C
    void executeWait(); // 00376064

    StateMachine<ObjEventStoneBeauty> mStateMachine; // 40C
    ActorModel* mModel; // 430
    Shadow* mShadow; // 434
    f32 mThrowHeight; // 438
};
