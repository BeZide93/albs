#pragma once

#include "Event/FlowEvent.hpp"
#include "Event/TalkFlowPlayer.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class FlowPlayer;
class Talker;

// The player talks to somebody; the messages come from the flow of that actor.
// 0x2e4 bytes
class TalkEvent : public FlowEvent
{
public:
    SEAD_RTTI_OVERRIDE(TalkEvent, FlowEvent);
    TalkEvent(); // 00503324
    ~TalkEvent(); // 00503368
    virtual void start(); // 0030DCB0 v10
    virtual bool calc(); // 00230AD8 v1C
    virtual void abort(); // 005032CC v28
    virtual bool isActorActive(ActorBase* actor); // 0058BABC v2C
    virtual FlowPlayer* getFlowPlayer(); // 00503178 v40
    virtual void startAreaChange(); // 00503064 v44
    virtual bool requestTalk(Talker* talker, u8* option, sead::SafeString* label); // 00503180 v48
    void changeFlow(const sead::SafeString& label); // 00502FF8

    TalkFlowPlayer mFlowPlayer; // 184
    Talker* mTalker; // 2E0
};
