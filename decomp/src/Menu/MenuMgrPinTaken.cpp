#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MenuMgr::isAnyPinTaken()
{
    s32 i = 0;
    for (;;) {
        Pin** p = &mPins[safeIndex(i, 3)];
        if (*p) {
            Pin** p2 = &mPins[safeIndex(i, 3)];
            if ((u8)(*p2)->mStateMachine.mState != 0) break;
        }
        i++;
        if (i >= 3) return false;
    }
    return true;
}
