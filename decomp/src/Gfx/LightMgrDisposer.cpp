#include "Gfx/LightMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Types.hpp"

LightMgrDisposer::~LightMgrDisposer()
{
    if (this == sLightMgrDisposer) {
        sLightMgrDisposer = NULL;
        LightMgr* sLightMgr2 = sLightMgr;
        sLightMgr2->mCommonTransition.~LightTransition();
        (((LightTransition*)(LightTransition*)((u8*)sLightMgr2 + 0xEFC)))->LightTransition::~LightTransition();
        sLightMgr = NULL;
    }
}
