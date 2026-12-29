#pragma once

#include "Event/ActorEventTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// Event that stops the game for a number of frames, or until it is told to end.
// 0xb0 bytes
class WaitEvent : public ActorEvent
{
public:
    SEAD_RTTI_OVERRIDE(WaitEvent, ActorEvent);
    WaitEvent(s32 actorId, s8 priority); // 002FCDA0
    ~WaitEvent(); // 002FCDDC
    virtual void start(); // 002FCD28 v10
    virtual bool calc(); // 002FCD54 v1C
    virtual void end(); // 002FCCB8 v20
    bool request(u16 frames); // 002FCC74
    bool requestEnd(); // 002FCC34

    u8 unk4C[0x60];
    u16 mFrames; // AC
    bool mIsEndRequested; // AE
    u8 unkAF[0x1];
};
