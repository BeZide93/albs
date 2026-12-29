#pragma once

#include "Types.hpp"

class SellKimo;

// Is called when B is pressed while a kind of monster part is being chosen.
// 0x10 bytes, as far as is known
class KimoSelectorCancelDelegate
{
public:
    KimoSelectorCancelDelegate() {}
    KimoSelectorCancelDelegate(SellKimo* owner, void (SellKimo::*function)()) : mOwner(owner) { (void (SellKimo::*&)())mFunction = function; }
    virtual void invoke(); // 0068ADF0 v00

    SellKimo* mOwner; // 4
    s32 mFunction[2]; // 8
};
