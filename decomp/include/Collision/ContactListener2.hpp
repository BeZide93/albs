#pragma once

#include "Types.hpp"

class ContactInfo;

// The second base of actors whose ContactListenerDelegate gets the contacts; by itself it accepts all.
// 0x4 bytes, as far as is known
class ContactListener
{
public:
    bool onContact(ContactInfo* contact); // 00433018

    u8 unk0[0x4];
};
