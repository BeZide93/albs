#pragma once

#include "Types.hpp"

class AreaPlayerStateCheck;
class ContactInfo;

// 0x10 bytes, as far as is known
class AreaPlayerStateCheckDelegate
{
public:
    AreaPlayerStateCheckDelegate() {}
    AreaPlayerStateCheckDelegate(AreaPlayerStateCheck* owner, bool (AreaPlayerStateCheck::*function)(ContactInfo*)) : mOwner(owner) { (bool (AreaPlayerStateCheck::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00685FFC v00

    AreaPlayerStateCheck* mOwner; // 4
    s32 mFunction[2]; // 8
};
