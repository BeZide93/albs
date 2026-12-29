#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/AreaFirstSaveEventDelegate.hpp"
#include "Event/TalkEventTypes.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class AreaFirstSave;
class CollisionShape;
class Event;
struct S_AreaFirstSave_788;

// 0x4 bytes, as far as is known
struct S_AreaFirstSave_788
{
    u8 unk0[0x4];
};

// Starts the talk about saving once its first flag is on and the player is about to walk through its area; it is over with the first save.
// 0xae0 bytes
class AreaFirstSave : public TalkActor
{
public:
    enum State {
        cState_Idle = 0,
        cState_Enable = 1,
        cState_Event = 2,
    };

    SEAD_RTTI_OVERRIDE(AreaFirstSave, TalkActor);
    AreaFirstSave(ActorParam* param); // 001E7B4C
    ~AreaFirstSave(); // 001E7FDC
    virtual void calc(); // 001E7AA0 v1C
    virtual void onEventCalc(Event* event); // 001E7A2C v28
    void enterIdle(); // 001E78A0
    void calcWalkTarget(); // 001E78AC
    void executeIdle(); // 001E7B20
    void enterEnable(); // 001E78A8
    void executeEnable(); // 001E77E8
    void enterEvent(); // 001E78A4
    void executeEvent(); // 001E775C
    bool handleEvent(s32 event); // 001E7798

    StateMachine<AreaFirstSave> mStateMachine; // 788
    CollisionShape* mShape; // 7AC
    TalkEvent mAreaTalkEvent; // 7B0
    ActorTalker mAreaTalker; // A94
    AreaFirstSaveEventDelegate mEventDelegate; // ABC
    sead::Vector3f mWalkTarget; // ACC
    s32 mWalkAngle; // AD8
    bool mIsPlayerWalking; // ADC
    bool mIsTalkWanted; // ADD
    u8 unkADE[0x2];
};
