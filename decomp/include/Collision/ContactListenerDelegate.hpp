#pragma once

#include "Types.hpp"

class ContactInfo;

// A delegate to an actor's second base, which has only the contact callback.
// 0x10 bytes, as far as is known
class ContactListenerDelegate
{
public:
    virtual bool invoke(ContactInfo* contact); // 00686F70 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual bool invokeUnused(void* arg); // 00686FCC v0C

    void* mListener; // 4
    s32 mFunction[2]; // 8
};
