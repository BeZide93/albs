#pragma once


class ContactInfo;

// 0x4 bytes, as far as is known
class PlayerMover_10
{
public:
    virtual bool onContact(ContactInfo* contact) = 0; // v00

};
