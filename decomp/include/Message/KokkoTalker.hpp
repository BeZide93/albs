#pragma once

#include "Actor/TalkerTypes.hpp"
#include "Types.hpp"

class Actor;

// 0x28 bytes, as far as is known
class KokkoTalker : public Talker
{
public:
    KokkoTalker(Actor* actor) : Talker(actor), mNumber0(0), mNumber1(0), mNumber2(0) {}
    virtual s32 getNumber0(); // 005560FC v28
    virtual s32 getNumber1(); // 00556104 v2C
    virtual s32 getNumber2(); // 0055610C v30

    s32 mNumber0; // 1C
    s32 mNumber1; // 20
    s32 mNumber2; // 24
};
