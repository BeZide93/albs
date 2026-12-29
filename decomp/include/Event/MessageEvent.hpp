#pragma once

#include "Event/FlowEvent.hpp"
#include "Event/MessageFlowPlayer.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class FlowPlayer;

// An event with a flow player of its own, for messages.
// 0x2cc bytes
class MessageEvent : public FlowEvent
{
public:
    SEAD_RTTI_OVERRIDE(MessageEvent, FlowEvent);
    MessageEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear); // 002BE9D4
    ~MessageEvent(); // 002BEA00
    virtual void abort(); // 002BE97C v28
    virtual FlowPlayer* getFlowPlayer(); // 002BE8DC v40
    virtual s32 vf48() { return 0; } // never called: not in the game, v48
    virtual bool requestFlow(const sead::SafeString& startLabel, bool canInterrupt); // 002BE8E4 v4C

    MessageFlowPlayer mFlowPlayer; // 184
};
