#include "Math/Vector.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinColor.hpp"
#include "Menu/PinMenuWindow.hpp"

void MenuMgr::openPinMenu(sead::Vector2f* position, PinColor color)
{
    PinMenuWindow* pinMenuWindow = mPinMenuWindow;
    if (!pinMenuWindow) return;
    pinMenuWindow->setPin(position, color);
    mPinMenuWindow->requestIn();
}
