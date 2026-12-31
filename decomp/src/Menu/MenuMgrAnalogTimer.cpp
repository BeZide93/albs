#include "Menu/AnalogTimer.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Types.hpp"

void MenuMgr::showAnalogTimerTimeUp()
{
    AnalogTimer* analogTimer = mAnalogTimer;
    if (!analogTimer || (u8)analogTimer->mState != 3 || (u8)analogTimer->mNextState != 3) return;
    analogTimer->showTimeUp();
}

void MenuMgr::endItemShortCut()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->endItemShortCut();
}
