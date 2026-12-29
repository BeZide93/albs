#pragma once

#include "Types.hpp"

class AreaEventTalkEpilogue;

// 0x10 bytes, as far as is known
class AreaEventTalkEpilogueEventDelegate
{
public:
    AreaEventTalkEpilogueEventDelegate() {}
    AreaEventTalkEpilogueEventDelegate(AreaEventTalkEpilogue* owner, bool (AreaEventTalkEpilogue::*function)(s32)) : mOwner(owner) { (bool (AreaEventTalkEpilogue::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 event); // 00686224 v00

    AreaEventTalkEpilogue* mOwner; // 4
    s32 mFunction[2]; // 8
};
