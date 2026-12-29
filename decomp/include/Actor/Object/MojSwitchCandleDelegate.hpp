#pragma once

#include "Types.hpp"

class ContactInfo;
class MojSwitchCandle;

// 0x10 bytes, as far as is known
class MojSwitchCandleDelegate
{
public:
    MojSwitchCandleDelegate() {}
    MojSwitchCandleDelegate(MojSwitchCandle* owner, bool (MojSwitchCandle::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojSwitchCandle::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685140 v00

    MojSwitchCandle* mOwner; // 4
    s32 mFunction[2]; // 8
};
