#pragma once

#include "Actor/Actor.hpp"
#include "Collision/TransformedKclShape.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class AreaRockChecker;
struct S_AreaRockChecker_40C;

// 0x4 bytes, as far as is known
struct S_AreaRockChecker_40C
{
    u8 unk0[0x4];
};

// Sets its flag when there is no rock left in the area.
// 0x454 bytes
class AreaRockChecker : public Actor
{
public:
    enum State {
        cState_Wait = 0,
        cState_End = 1,
    };

    SEAD_RTTI_OVERRIDE(AreaRockChecker, Actor);
    AreaRockChecker(ActorParam* param); // 0029F49C
    ~AreaRockChecker(); // 0029F888
    virtual void init(); // 0029F1F0 v14
    virtual void calc(); // 0029F288 v1C
    virtual sead::SafeString* getEventPlayerName(); // 005420CC v48
    void enterWait(); // 0029F284
    void executeWait(); // 0029F304
    void enterEnd(); // 0029F280
    void executeEnd(); // 0029F300

    StateMachine<AreaRockChecker> mStateMachine; // 40C
    sead::BoundBox3f mBox; // 430
    u8 unk448; // 448
    u8 unk449[0x3];
    s32 mMassRockId; // 44C
    u8 unk450[0x4];
};

extern s32 cActorId_AreaRockChecker;
