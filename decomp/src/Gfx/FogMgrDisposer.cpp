#include "Gfx/FogMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

FogMgrDisposer::~FogMgrDisposer()
{
    if (this == sFogMgrDisposer) {
        sFogMgrDisposer = NULL;
        sFogMgr = NULL;
    }
}
