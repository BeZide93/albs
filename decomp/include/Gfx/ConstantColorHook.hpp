#pragma once

#include "Gfx/ConstantColor.hpp"
#include "Types.hpp"

class MaterialHookArg;

// Replaces constant colors of a material.
// 0x58 bytes, as far as is known
class ConstantColorHook
{
public:
    virtual ~ConstantColorHook() {} // v00
    virtual void apply(MaterialHookArg* arg); // 0038789C v08

    u8 unk4[0x35];
    ConstantColor mColors[6]; // 39
    u8 unk57[0x1];
};
