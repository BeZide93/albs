#include "Menu/AnalogTimer.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

void MenuMgr::enableMapTouch()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->enableMapTouch();
}

void MenuMgr::closeAnalogTimer()
{
    AnalogTimer* analogTimer = mAnalogTimer;
    if (analogTimer) {
        s8 state = analogTimer->mState;
        if (state == 1 || (state == 3 && (u8)analogTimer->mNextState == 3)) analogTimer->requestOut();
    }
}
