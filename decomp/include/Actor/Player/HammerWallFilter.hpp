#pragma once


class ContactInfo;

// Which walls Link's hammer stops at: all but those with code 17.
// 0x4 bytes, as far as is known
class HammerWallFilter
{
public:
    virtual bool accepts(ContactInfo* contact); // 003C0110 v00

};
