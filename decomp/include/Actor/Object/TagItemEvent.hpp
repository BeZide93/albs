#pragma once

#include "Actor/Actor.hpp"
#include "Actor/Object/TagItemEventKind.hpp"
#include "Actor/Object/TagItemEventState.hpp"
#include "Actor/TalkerTypes.hpp"
#include "Event/TalkEventTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class Event;

// Starts a talk a moment after the player has used an item: the hammer, something with fire, or the tornado rod.
// 0x720 bytes
class TagItemEvent : public Actor
{
public:
    TagItemEvent();
    SEAD_RTTI_OVERRIDE(TagItemEvent, Actor);
    ~TagItemEvent(); // 001E309C
    virtual void init(); // 004ECE94 v14
    virtual void calc(); // 001E2F74 v1C
    virtual void onEventCalc(Event* event); // 001E2F24 v28

    Talker mTalker; // 40C
    u8 unk428[0xc];
    TalkEvent mTalkEvent; // 434
    u8 unk718[0x4];
    u16 mWaitFrames; // 71C
    TagItemEventKind mKind; // 71E
    TagItemEventState mState; // 71F
};
