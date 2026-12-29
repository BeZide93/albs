#include "Gfx/ConstantColor.hpp"

#include "Raw.hpp"
#include "Types.hpp"

ConstantColor::ConstantColor()
{
    field<s32>(this, 0x0) = -1;
    mIsUsed = false;
}
