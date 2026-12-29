#include "Library/GxLowVram.hpp"

#include "Library/OsLightEvent.hpp"
#include "Types.hpp"

u32 nn::gxlow::getVramStartAddress(s32 area)
{
    s32 addressA;
    s32 addressB;
    if (area == 0x20000) {
        if (nn::gxlow::isVramShared()) {
            addressA = 0x1F180000;
        } else {
            addressA = 0x1F000000;
        }
        return addressA;
    }
    if (area != 0x30000) {
        addressB = 0;
    } else if (nn::gxlow::isVramShared()) {
        addressB = 0x1F380000;
    } else {
        addressB = 0x1F300000;
    }
    return addressB;
}
