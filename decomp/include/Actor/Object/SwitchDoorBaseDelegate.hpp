#pragma once

#include "Types.hpp"

class ContactInfo;

// 0x10 bytes, as far as is known
class SwitchDoorBaseDelegate
{
public:
    virtual bool invoke(ContactInfo* contact); // 006852B0 v00

    void* mOwner; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
