#pragma once

#include "Types.hpp"

class AreaEventTalk_;

// 0x10 bytes, as far as is known
class AreaEventTalkEventDelegate
{
public:
    AreaEventTalkEventDelegate() {}
    AreaEventTalkEventDelegate(AreaEventTalk_* owner, bool (AreaEventTalk_::*function)(s32)) : mOwner(owner) { (bool (AreaEventTalk_::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 event); // 00685E8C v00

    AreaEventTalk_* mOwner; // 4
    s32 mFunction[2]; // 8
};
