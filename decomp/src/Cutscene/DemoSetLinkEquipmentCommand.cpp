#include "Cutscene/DemoSetLinkEquipmentCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Types.hpp"

void DemoSetLinkEquipmentCommand::execute(DemoMgr* demoMgr)
{
    demoMgr->mLink.setLook(mPart, (s8)mLook);
}
