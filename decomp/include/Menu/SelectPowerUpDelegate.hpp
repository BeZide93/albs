#pragma once

#include "Types.hpp"

class SelectPowerUp;

// 0x10 bytes, as far as is known
class SelectPowerUpDelegate
{
public:
    SelectPowerUpDelegate() {}
    SelectPowerUpDelegate(SelectPowerUp* owner, void (SelectPowerUp::*function)()) : mOwner(owner) { (void (SelectPowerUp::*&)())mFunction = function; }
    virtual void invoke(); // 0068AE40 v00

    SelectPowerUp* mOwner; // 4
    s32 mFunction[2]; // 8
};
