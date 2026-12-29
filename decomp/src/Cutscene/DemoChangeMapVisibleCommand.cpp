#include "Cutscene/DemoChangeMapVisibleCommand.hpp"

#include "Cutscene/DemoMgr.hpp"

void DemoChangeMapVisibleCommand::execute(DemoMgr* demoMgr)
{
    DemoMgr::setMapVisible(demoMgr, mModelName, mIsVisible);
}
