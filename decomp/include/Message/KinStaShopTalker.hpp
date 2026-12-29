#pragma once

#include "Actor/ActorTalkerTypes.hpp"
#include "Types.hpp"

class Actor;

// Speaks for Mother Maiamai: hands the name of the chosen item to the text.
// 0x2c bytes, as far as is known
class KinStaShopTalker : public ActorTalker
{
public:
    KinStaShopTalker(Actor* actor) : ActorTalker(actor) {}
    virtual const char* getStringFile(); // 005602CC v34
    virtual const char* getStringLabel(); // 0042628C v38

    u8 mItemNameIndex; // 28
    u8 unk29[0x3];
};
