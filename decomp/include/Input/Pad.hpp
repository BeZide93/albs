#pragma once

#include "Input/ControllerWrapper.hpp"

// The buttons of one kind of user, as PadMgr hands them out.
// 0x190 bytes, as far as is known
class Pad : public sead::ControllerWrapper
{
public:
    Pad(); // 0038F438
    ~Pad(); // 0049828C

};
