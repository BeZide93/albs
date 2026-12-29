#pragma once

#include "Raw.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class ActorBase;
class EventCallback;
struct S_C_006EE328_1C;

// Something that takes over the game for a while (a talk, a door, a cutscene); the event manager runs one at a time.
// 0x30 bytes, as far as is known
class Event : public sead::IDisposer
{
public:
    Event(sead::SafeString* name, s8 priority, bool endsOnClear); // 00502768
    ~Event(); // 005027C4
    SEAD_RTTI_BASE(Event);
    virtual void start(); // 00502738 v10
    virtual void suspend(); // 00502734 v14
    virtual void resume(); // 00502760 v18
    virtual bool calc(); // 00502758 v1C
    virtual void end(); // 00502718 v20
    virtual void cancel(); // 00502754 v24
    virtual void abort(); // 00502764 v28
    virtual bool isActorActive(ActorBase* actor); // 0058B708 v2C

    bool mUsesCamera; // 10
    bool mEndsOnClear; // 11
    bool mCanInterrupt; // 12
    s8 mPriority; // 13
    EventCallback* mStartCallback; // 14
    EventCallback* mEndCallback; // 18
    S_C_006EE328_1C* mActorCallback; // 1C
    sead::ListNode mWaitingNode; // 20
    sead::ListNode mSuspendedNode; // 28
};
