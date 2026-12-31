#pragma once

#include "Types.hpp"

class ContactInfo;
class PlayerCamera;

// 0x10 bytes, as far as is known
class PlayerCameraDelegate
{
public:
    virtual bool invoke(ContactInfo* contact); // 00685C08 v00

    PlayerCamera* mObject; // 4
    s32 mFunction; // 8
    s32 mAdjust; // C
};
