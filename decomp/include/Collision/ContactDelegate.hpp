#pragma once

#include "Types.hpp"

class ContactInfo;

// 0x10 bytes, as far as is known
class ContactDelegate
{
public:
    virtual bool invoke(ContactInfo* contact); // 00682C98 v00

    void* mOwner; // 4
    s32 mFunction[2]; // 8
};
