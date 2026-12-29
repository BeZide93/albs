#pragma once

#include "Types.hpp"

class EnemyBlackShueyes;

// Is made without a function and never gets one.
// 0x10 bytes, as far as is known
class EnemyBlackShueyesEmptyDelegate
{
public:
    EnemyBlackShueyesEmptyDelegate() {}
    EnemyBlackShueyesEmptyDelegate(EnemyBlackShueyes* owner, void (EnemyBlackShueyes::*function)()) : mOwner(owner) { (void (EnemyBlackShueyes::*&)())mFunction = function; }
    virtual void invoke(); // 0068AAD0 v00

    EnemyBlackShueyes* mOwner; // 4
    s32 mFunction[2]; // 8
};
