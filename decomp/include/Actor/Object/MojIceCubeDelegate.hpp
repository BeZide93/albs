#pragma once

#include "Types.hpp"

class ContactInfo;
class MojIceCube;

// 0x10 bytes, as far as is known
class MojIceCubeDelegate
{
public:
    MojIceCubeDelegate() {}
    MojIceCubeDelegate(MojIceCube* owner, bool (MojIceCube::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojIceCube::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 006829B8 v00

    MojIceCube* mOwner; // 4
    s32 mFunction[2]; // 8
};
