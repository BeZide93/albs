#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Types.hpp"

class Actor;

// 0x2c bytes, as far as is known
class GiriGiriTalker : public ActorTalker
{
public:
    GiriGiriTalker(Actor* actor) : ActorTalker(actor) {}
    virtual s32 getNumber0(); // 0055FE88 v28
    virtual s32 getNumber1(); // 0055FE90 v2C
    virtual s32 getNumber2(); // 0055FEA0 v30

    s32 mRecord; // 28
};
