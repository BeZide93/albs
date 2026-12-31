#pragma once

#include "Types.hpp"

class AreaEventTalk;

// 0x10 bytes, as far as is known
class AreaEventTalkEndDelegate
{
public:
    AreaEventTalkEndDelegate() {}
    AreaEventTalkEndDelegate(AreaEventTalk* owner, void (AreaEventTalk::*function)()) : mOwner(owner) { (void (AreaEventTalk::*&)())mFunction = function; }
    virtual void invoke(); // 0068A7B0 v00

    AreaEventTalk* mOwner; // 4
    s32 mFunction[2]; // 8
};
