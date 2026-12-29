#pragma once

#include "Types.hpp"

class MapBlock;

// 0x10 bytes, as far as is known
class MapBlockTouchDelegate
{
public:
    MapBlockTouchDelegate() {}
    MapBlockTouchDelegate(MapBlock* owner, void (MapBlock::*function)(s32*, bool)) : mOwner(owner) { (void (MapBlock::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C1FC v00

    MapBlock* mOwner; // 4
    s32 mFunction[2]; // 8
};
