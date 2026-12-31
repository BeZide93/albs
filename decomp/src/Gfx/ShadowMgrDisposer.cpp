#include "Gfx/ShadowMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

ShadowMgrDisposer::~ShadowMgrDisposer()
{
    if (this == sShadowMgrDisposer) {
        sShadowMgrDisposer = NULL;
        sShadowMgr = NULL;
    }
}
