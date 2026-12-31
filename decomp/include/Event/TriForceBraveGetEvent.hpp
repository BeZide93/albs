#pragma once

#include "Event/MessageEvent.hpp"
#include "Event/TriForceBraveGetEventActionDelegate.hpp"
#include "Raw.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

// The player gets the Triforce of Courage.
// 0x2e0 bytes, as far as is known
class TriForceBraveGetEvent : public MessageEvent
{
public:
    TriForceBraveGetEvent(const sead::SafeString& name, s32 actorId, s8 priority, bool endsOnClear) : MessageEvent(name, actorId, priority, endsOnClear), mTriForceId(0) {}
    SEAD_RTTI_OVERRIDE(TriForceBraveGetEvent, MessageEvent);
    ~TriForceBraveGetEvent(); // 002FD108
    virtual void start(); // 002FD0BC v10
    virtual void end(); // 00230954 v20
    bool onFlowEvent(s32 kind); // 002FD074

    TriForceBraveGetEventActionDelegate mActionDelegate; // 2CC
    s32 mTriForceId; // 2DC
};
