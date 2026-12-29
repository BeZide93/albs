#pragma once

#include "Types.hpp"

class Kokko;

// 0x10 bytes, as far as is known
class KokkoActionDelegate
{
public:
    KokkoActionDelegate() {}
    KokkoActionDelegate(Kokko* owner, bool (Kokko::*function)(s32)) : mOwner(owner) { (bool (Kokko::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 action); // 00683C68 v00

    Kokko* mOwner; // 4
    s32 mFunction[2]; // 8
};
