#pragma once

#include "Types.hpp"

class ObjIceFloating;

// 0x10 bytes, as far as is known
class ObjIceFloatingTouchDelegate
{
public:
    ObjIceFloatingTouchDelegate() {}
    ObjIceFloatingTouchDelegate(ObjIceFloating* owner, void (ObjIceFloating::*function)(s32*, bool)) : mOwner(owner) { (void (ObjIceFloating::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068BF3C v00

    ObjIceFloating* mOwner; // 4
    s32 mFunction[2]; // 8
};
