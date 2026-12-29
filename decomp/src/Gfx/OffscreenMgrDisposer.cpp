#include "Gfx/OffscreenMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

OffscreenMgrDisposer::~OffscreenMgrDisposer()
{
    if (this == sOffscreenMgrDisposer) {
        sOffscreenMgrDisposer = NULL;
        sOffscreenMgr = NULL;
    }
}
