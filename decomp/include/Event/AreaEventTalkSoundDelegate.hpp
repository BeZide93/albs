#pragma once

#include "Types.hpp"

class AreaEventTalk;

// 0x10 bytes, as far as is known
class AreaEventTalkSoundDelegate
{
public:
    AreaEventTalkSoundDelegate() {}
    AreaEventTalkSoundDelegate(AreaEventTalk* owner, s32 (AreaEventTalk::*function)()) : mOwner(owner) { (s32 (AreaEventTalk::*&)())mFunction = function; }
    virtual s32 invoke(void* arg); // 00683E90 v00

    AreaEventTalk* mOwner; // 4
    s32 mFunction[2]; // 8
};
