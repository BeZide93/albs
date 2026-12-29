#pragma once

#include "Types.hpp"

class ContactInfo;
class MojGuruGuruBar;

// 0x10 bytes, as far as is known
class MojGuruGuruBarContactDelegate
{
public:
    MojGuruGuruBarContactDelegate() {}
    MojGuruGuruBarContactDelegate(MojGuruGuruBar* owner, bool (MojGuruGuruBar::*function)(ContactInfo*)) : mOwner(owner) { (bool (MojGuruGuruBar::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684B80 v00

    MojGuruGuruBar* mOwner; // 4
    s32 mFunction[2]; // 8
};
