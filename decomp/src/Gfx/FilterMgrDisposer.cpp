#include "Gfx/FilterMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Types.hpp"

FilterMgrDisposer::~FilterMgrDisposer()
{
    if (this == sFilterMgrDisposer) {
        sFilterMgrDisposer = NULL;
        sFilterMgr = NULL;
    }
}
