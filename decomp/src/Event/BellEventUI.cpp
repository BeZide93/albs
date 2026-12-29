#include "Event/BellEvent.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"

void BellEvent::enterUI()
{
    sMenuMgr->openWarpMap();
}
