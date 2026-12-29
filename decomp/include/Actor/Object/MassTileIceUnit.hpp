#pragma once

#include "Types.hpp"

class MassTileIceUnit;

// 0x10 bytes, as far as is known
class MassTileIceTouchDelegate
{
public:
    MassTileIceTouchDelegate() {}
    MassTileIceTouchDelegate(MassTileIceUnit* owner, void (MassTileIceUnit::*function)(s32*, bool)) : mOwner(owner) { (void (MassTileIceUnit::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C2AC v00

    MassTileIceUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
