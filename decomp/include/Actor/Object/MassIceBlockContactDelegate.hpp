#pragma once

#include "Types.hpp"

class ContactInfo;
class MassIceBlock;

// 0x10 bytes, as far as is known
class MassIceBlockContactDelegate
{
public:
    MassIceBlockContactDelegate() {}
    MassIceBlockContactDelegate(MassIceBlock* owner, bool (MassIceBlock::*function)(ContactInfo*)) : mOwner(owner) { (bool (MassIceBlock::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006837BC v00

    MassIceBlock* mOwner; // 4
    s32 mFunction[2]; // 8
};
