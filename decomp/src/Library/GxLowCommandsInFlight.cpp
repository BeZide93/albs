#include "Library/GxLowCommandsInFlight.hpp"

#include "Types.hpp"

extern s32 sMaxCommandsInFlight;

s32 nn::gxlow::CTR::getMaxCommandsInFlight()
{
    return sMaxCommandsInFlight;
}
