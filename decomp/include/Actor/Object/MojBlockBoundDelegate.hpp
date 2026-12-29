#pragma once

#include "Types.hpp"

class ContactInfo;
class MojBlockBound;

// 0x10 bytes, as far as is known
class MojBlockBoundDelegate
{
public:
    MojBlockBoundDelegate() {}
    MojBlockBoundDelegate(MojBlockBound* owner, bool (MojBlockBound::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojBlockBound::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 0068461C v00

    MojBlockBound* mOwner; // 4
    s32 mFunction[2]; // 8
};
