#pragma once

#include "Types.hpp"

class TagMiniGameTowerStart;

// 0x10 bytes, as far as is known
class TagMiniGameTowerStartDelegate
{
public:
    TagMiniGameTowerStartDelegate() {}
    TagMiniGameTowerStartDelegate(TagMiniGameTowerStart* owner, void (TagMiniGameTowerStart::*function)()) : mOwner(owner) { (void (TagMiniGameTowerStart::*&)())mFunction = function; }
    virtual void invoke(); // 0068AD00 v00

    TagMiniGameTowerStart* mOwner; // 4
    s32 mFunction[2]; // 8
};
