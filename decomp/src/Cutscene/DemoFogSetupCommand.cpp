#include "Cutscene/DemoFogSetupCommand.hpp"

#include "Cutscene/DemoMgr.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "Scene/TaskMainGame.hpp"

void DemoFogSetupCommand::execute(DemoMgr* demoMgr)
{
    if (*mName.mStringTop == 0) {
        Fog* lastLoaded = sFogMgr->mLastLoaded;
        if (lastLoaded) lastLoaded->mIsEnabled = false;
        return;
    }
    const char* name = mName.cstr();
    sFogMgr->load(0, name);
    Fog* lastLoaded2 = sFogMgr->mLastLoaded;
    if (lastLoaded2) lastLoaded2->mIsEnabled = true;
}
