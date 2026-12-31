#pragma once

#include "System/Container.hpp"

// The action slots that a kind of actor's events have, up to five.
// 0x20 bytes, as far as is known
class ActionSlotNames : public sead::PtrArrayImpl
{
public:
    const char* mBuffer[5]; // C
};
