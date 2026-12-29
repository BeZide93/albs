#pragma once

#include "Event/TalkEventTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

// The talk of a TagItemEvent. When it starts, the tag waits for the item again.
// 0x2e8 bytes, as far as is known
class TagItemTalkEvent : public TalkEvent
{
public:
    SEAD_RTTI_OVERRIDE(TagItemTalkEvent, TalkEvent);
    ~TagItemTalkEvent(); // 00503364
    virtual void start(); // 00234A54 v10

    s32 mTagId; // 2E4
};
