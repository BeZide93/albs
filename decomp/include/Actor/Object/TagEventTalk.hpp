#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Event/TalkEventTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

class ActionInfo;
class ActorParam;
class Event;
struct S_TagEventTalk_788;
class TagEventTalk;

// 0x4 bytes, as far as is known
struct S_TagEventTalk_788
{
    u8 unk0[0x4];
};

// Starts a talk by itself as soon as its flag allows.
// 0xabc bytes
class TagEventTalk : public TalkActor
{
public:
    enum State {
        cState_Wait = 0,
        cState_Event = 1,
        cState_End = 2,
    };

    SEAD_RTTI_OVERRIDE(TagEventTalk, TalkActor);
    TagEventTalk(ActorParam* param); // 001E29C0
    ~TagEventTalk(); // 001E2E80
    virtual void calc(); // 001E28B8 v1C
    virtual void onEventCalc(Event* event); // 001E2850 v28
    virtual sead::SafeString* getEventPlayerName(); // 0052F24C v48
    virtual s32 getAction(ActionInfo* info); // 0052F244 v4C
    void executeWait(); // 001E2934
    void executeEvent(); // 001E2804
    void executeEnd(); // 001E2930

    StateMachine<TagEventTalk> mStateMachine; // 788
    TalkEvent mAutoTalkEvent; // 7AC
    ActorTalker mAutoTalker; // A90
    bool mIsAutoTalkRequested; // AB8
    u8 unkAB9[0x3];
};
