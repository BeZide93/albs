#pragma once

#include "Types.hpp"

namespace sead { class MethodTreeNodeDelegate; }

// What a MethodTreeNode has as long as no function is bound to it.
// 0x10 bytes, as far as is known
class sead::MethodTreeNodeDelegate
{
public:
    virtual void invoke(); // 0068AF80 v00

    void* mOwner; // 4
    s32 mFunction[2]; // 8
};
