#pragma once


class ContactInfo;

// 0x4 bytes, as far as is known
class AreaGroundColor_40C
{
public:
    virtual void onContact(ContactInfo* contact) = 0; // v00

};
