#pragma once

#include "Types.hpp"

class TagSwitchPause;

// 0x10 bytes, as far as is known
class TagSwitchPauseDelegate
{
public:
    TagSwitchPauseDelegate() {}
    TagSwitchPauseDelegate(TagSwitchPause* owner, void (TagSwitchPause::*function)()) : mOwner(owner) { (void (TagSwitchPause::*&)())mFunction = function; }
    virtual void invoke(); // 0068AA30 v00

    TagSwitchPause* mOwner; // 4
    s32 mFunction[2]; // 8
};
