#pragma once

#include "Types.hpp"

class MojJumpStandBase;

// 0x10 bytes, as far as is known
class MojJumpStandTouchDelegate
{
public:
    MojJumpStandTouchDelegate() {}
    MojJumpStandTouchDelegate(MojJumpStandBase* owner, void (MojJumpStandBase::*function)(s32*, bool)) : mOwner(owner) { (void (MojJumpStandBase::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C0F4 v00

    MojJumpStandBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
