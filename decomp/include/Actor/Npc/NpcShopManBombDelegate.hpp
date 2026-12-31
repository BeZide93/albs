#pragma once

#include "Types.hpp"

class Actor;
class NpcShopManBomb;

// 0x10 bytes, as far as is known
class NpcShopManBombDelegate
{
public:
    NpcShopManBombDelegate() {}
    NpcShopManBombDelegate(NpcShopManBomb* owner, bool (NpcShopManBomb::*function)(Actor*)) : mOwner(owner) { (bool (NpcShopManBomb::*&)(Actor*))mFunction = function; }
    virtual bool invoke(Actor* area); // 00684C94 v00

    NpcShopManBomb* mOwner; // 4
    s32 mFunction[2]; // 8
};
