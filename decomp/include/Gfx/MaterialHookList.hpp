#pragma once

#include "System/Container.hpp"
#include "Types.hpp"

// The hooks of one drawable, called each time its material is applied.
// 0x14 bytes
class MaterialHookList
{
public:
    virtual void vf00();
    MaterialHookList(); // 003714B4

    sead::ListImpl mHooks; // 4
    bool mIsEnabled; // 10
    u8 unk11[0x3];
};
