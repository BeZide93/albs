#include "Menu/DigitalTimer.hpp"
#include "Menu/MenuMgr.hpp"

void MenuMgr::updateDigitalTimer()
{
    DigitalTimer* digitalTimer = mDigitalTimer;
    if (!digitalTimer) return;
    digitalTimer->updateText();
}
