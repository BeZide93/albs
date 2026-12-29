#pragma once

#include "Types.hpp"

class AreaWarpHole;
class ContactInfo;

// 0x10 bytes, as far as is known
class AreaWarpHoleDelegate
{
public:
    AreaWarpHoleDelegate() : mOwner(NULL) { (bool (AreaWarpHole::*&)())mFunction = NULL; }
    AreaWarpHoleDelegate(AreaWarpHole* owner, bool (AreaWarpHole::*function)(ContactInfo*)) : mOwner(owner) { (bool (AreaWarpHole::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006832B4 v00

    AreaWarpHole* mOwner; // 4
    s32 mFunction[2]; // 8
};
