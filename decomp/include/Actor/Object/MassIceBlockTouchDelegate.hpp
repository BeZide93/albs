#pragma once

#include "Types.hpp"

class MassIceBlockUnit;

// 0x10 bytes, as far as is known
class MassIceBlockTouchDelegate
{
public:
    MassIceBlockTouchDelegate() {}
    MassIceBlockTouchDelegate(MassIceBlockUnit* owner, void (MassIceBlockUnit::*function)(s32*, bool)) : mOwner(owner) { (void (MassIceBlockUnit::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C304 v00

    MassIceBlockUnit* mOwner; // 4
    s32 mFunction[2]; // 8
};
