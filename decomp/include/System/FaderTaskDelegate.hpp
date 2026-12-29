#pragma once

#include "Types.hpp"

namespace sead { class FaderTaskBase; }
namespace sead { class FaderTaskDelegate; }

// Calls a fader from its nodes in the tree of what runs in a frame.
// 0x10 bytes, as far as is known
class sead::FaderTaskDelegate
{
public:
    virtual void invoke(); // 0068AEE0 v00

    sead::FaderTaskBase* mOwner; // 4
    s32 mFunction[2]; // 8
};
