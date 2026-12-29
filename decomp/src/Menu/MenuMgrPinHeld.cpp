#include "Menu/MenuMgr.hpp"
#include "Menu/Pin.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool MenuMgr::isPinHeld()
{
    s32 i = 0;
    for (;;) {
        Pin** p = &mPins[safeIndex(i, 3)];
        if (*p) {
            Pin** p2 = &mPins[safeIndex(i, 3)];
            if ((u8)(*p2)->mStateMachine.mState != 0) {
                Pin** p3 = &mPins[safeIndex(i, 3)];
                if ((u8)(*p3)->mStateMachine.mState != 4) {
                    Pin** p4 = &mPins[safeIndex(i, 3)];
                    if ((u8)(*p4)->mStateMachine.mState != 0xC) break;
                }
            }
        }
        i++;
        if (i >= 3) return false;
    }
    return true;
}
