#pragma once

#include "Types.hpp"

class ContactInfo;
class NpcBirdLift;

// 0x10 bytes, as far as is known
class NpcBirdLiftDelegate
{
public:
    NpcBirdLiftDelegate() {}
    NpcBirdLiftDelegate(NpcBirdLift* owner, bool (NpcBirdLift::*function)(ContactInfo*)) : mOwner(owner) { (bool (NpcBirdLift::*&)(ContactInfo*))mFunction = function; }
    virtual bool invoke(ContactInfo* contact); // 00682F1C v00

    NpcBirdLift* mOwner; // 4
    s32 mFunction[2]; // 8
};
