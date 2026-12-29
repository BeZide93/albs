#pragma once

#include "Actor/ActorBase.hpp"
#include "System/RuntimeTypeInfo.hpp"

class ActorParam;

// Once its flag 0 is on, the player restarts at entrance mArgs[0] of this stage. Goes away without doing so when flag 1 is on.
// 0x320 bytes
class TagOverwriteRestart : public ActorBase
{
public:
    TagOverwriteRestart(ActorParam* param) : ActorBase(param) {}
    SEAD_RTTI_OVERRIDE(TagOverwriteRestart, ActorBase);
    ~TagOverwriteRestart(); // 0037A9E4
    virtual void calc(); // 0037A970 v1C

};
