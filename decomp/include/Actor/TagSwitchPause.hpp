#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/MojSwitchColor.hpp"
#include "Actor/TagSwitchPauseDelegate.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActorParam;
class CameraEvent;
class Event;
struct S_TagSwitchPause_40C;
struct S_TagSwitchPause_430;
class TagSwitchPause;

// 0x4 bytes, as far as is known
struct S_TagSwitchPause_40C
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_TagSwitchPause_430
{
    u8 unk0[0x4];
};

// Stops everything except the actors it is linked to for some time when its flag goes on, and again when it goes off.
// 0x464 bytes
class TagSwitchPause : public Actor
{
public:
    enum State {
        cState_OffWait = 0,
        cState_OnStart = 1,
        cState_OnEvent = 2,
        cState_OnEnd = 3,
        cState_OnWait = 4,
        cState_OffStart = 5,
        cState_OffEvent = 6,
        cState_OffEnd = 7,
    };

    SEAD_RTTI_OVERRIDE(TagSwitchPause, Actor);
    TagSwitchPause(ActorParam* param); // 0029ABC0
    ~TagSwitchPause(); // 0029B158
    virtual void calc(); // 0029AB48 v1C
    virtual void onEventCalc(Event* event); // 0029AB08 v28
    virtual bool isInRange(); // 0029AB40 v34
    void onEventEnd(); // 0029A7F4
    void executeOffWait(); // 0029A800
    void onEventStart(); // 0029A880
    void enterOffWait(); // 0029A8FC
    void enterOnStart(); // 0029A9F8
    void executeOnStart(); // 0029A85C
    void enterOnEvent(); // 0029A900
    void executeOnEvent(); // 0029A82C
    void enterOnEnd(); // 0029A8E0
    void executeOnEnd(); // 0029A780
    void enterOnWait(); // 0029A8F8
    void executeOnWait(); // 0029A7C8
    void enterOffStart(); // 0029AAFC
    void executeOffStart(); // 0029A8BC
    void enterOffEvent(); // 0029AA04
    void executeOffEvent(); // 0029A88C
    void enterOffEnd(); // 0029A8EC
    void executeOffEnd(); // 0029A7A4

    StateMachine<TagSwitchPause> mStateMachine; // 40C
    Timer mPauseTimer; // 430
    CameraEvent* mEvent; // 43C
    TagSwitchPauseDelegate mEventStartDelegate; // 440
    TagSwitchPauseDelegate mEventEndDelegate; // 450
    bool mIsEventPending; // 460
    bool mIsEventRunning; // 461
    u8 unk462[0x2];
};
