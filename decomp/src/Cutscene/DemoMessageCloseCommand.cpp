#include "Cutscene/DemoMessageCloseCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Layout/InOutWidget.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"

void DemoMessageCloseCommand::execute(DemoMgr* demoMgr)
{
    sMenuMgr->closeMessage();
}
