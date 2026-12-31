#pragma once

#include "Gfx/MaterialHookDelegate.hpp"
#include "Types.hpp"

class MaterialHookArg;

// Adds commands of its own when a material is drawn.
// 0x34 bytes, as far as is known
class MaterialHook
{
public:
    virtual ~MaterialHook() {} // v00
    virtual void apply(MaterialHookArg* arg); // 003A4004 v08

    u8 unk4[0x20];
    MaterialHookDelegate mDelegate; // 24
};
