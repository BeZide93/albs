#pragma once

#include "Types.hpp"

class ContactInfo;
class ObjOmugaiShell;

// 0x10 bytes, as far as is known
class ObjOmugaiShellDelegate
{
public:
    ObjOmugaiShellDelegate() {}
    ObjOmugaiShellDelegate(ObjOmugaiShell* owner, bool (ObjOmugaiShell::*function)(ContactInfo*)) : mOwner(owner) { (bool (ObjOmugaiShell::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00684E04 v00

    ObjOmugaiShell* mOwner; // 4
    s32 mFunction[2]; // 8
};
