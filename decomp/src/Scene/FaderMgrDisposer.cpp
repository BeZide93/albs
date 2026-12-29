#include "Scene/FaderMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

FaderMgrDisposer::~FaderMgrDisposer()
{
    if (this == sFaderMgrDisposer) {
        sFaderMgrDisposer = NULL;
        sFaderMgr = NULL;
    }
}
