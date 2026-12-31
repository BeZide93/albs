#pragma once

#include "Types.hpp"

class PushPullActor;

// 0x10 bytes, as far as is known
class PushPullActorTouchDelegate
{
public:
    PushPullActorTouchDelegate() {}
    PushPullActorTouchDelegate(PushPullActor* owner, void (PushPullActor::*function)(s32*, bool)) : mOwner(owner) { (void (PushPullActor::*&)(s32*, bool))mFunction = function; }
    virtual void invoke(s32* actorId, bool isTouching); // 0068C14C v00

    PushPullActor* mOwner; // 4
    s32 mFunction[2]; // 8
};
