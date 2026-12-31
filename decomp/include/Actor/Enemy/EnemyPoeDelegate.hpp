#pragma once

#include "Types.hpp"

class EnemyPoe;

// 0x10 bytes, as far as is known
class EnemyPoeDelegate
{
public:
    EnemyPoeDelegate() {}
    EnemyPoeDelegate(EnemyPoe* owner, bool (EnemyPoe::*function)(s32)) : mOwner(owner) { (bool (EnemyPoe::*&)(s32))mFunction = function; }
    virtual bool invoke(s32 event); // 006835F0 v00

    EnemyPoe* mOwner; // 4
    s32 mFunction[2]; // 8
};
