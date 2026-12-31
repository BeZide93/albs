#pragma once

#include "Actor/TalkActorTypes.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActionInfo;

// 0x788 bytes
class AreaSimpleTalk : public TalkActor
{
public:
    AreaSimpleTalk();
    SEAD_RTTI_OVERRIDE(AreaSimpleTalk, TalkActor);
    ~AreaSimpleTalk(); // 00261330
    virtual void calc(); // 002612FC v1C
    virtual s32 getAction(ActionInfo* info); // 00539D34 v4C
    virtual s32 startAction(ActionInfo* info); // 002612E8 v50
    virtual void onSpeakStart(); // 00261300 v64

};
