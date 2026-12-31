#include "Library/VramArea.hpp"

#include "Library/OsLightEvent.hpp"
#include "Types.hpp"

// The area is 20000 for the first half and 30000 for the second.
s32 nn::gxlow::getVramEndAddress(s32 area)
{
    s32 v2;
    if (area == 0x20000) {
        nn::gxlow::isVramShared();
        return 0x1F2FFFFF;
    }
    if (area != 0x30000) {
        v2 = 0;
    } else {
        nn::gxlow::isVramShared();
        v2 = 0x1F5FFFFF;
    }
    return v2;
}
