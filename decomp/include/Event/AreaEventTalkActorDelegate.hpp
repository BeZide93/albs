#pragma once

#include "Types.hpp"

class ActorBase;
class AreaEventTalk;

// 0x10 bytes, as far as is known
class AreaEventTalkActorDelegate
{
public:
    AreaEventTalkActorDelegate() {}
    AreaEventTalkActorDelegate(AreaEventTalk* owner, bool (AreaEventTalk::*function)(ActorBase*)) : mOwner(owner) { (bool (AreaEventTalk::*&)(ActorBase*))mFunction = function; }
    virtual bool invoke(ActorBase* actor); // 00683E34 v00

    AreaEventTalk* mOwner; // 4
    s32 mFunction[2]; // 8
};
