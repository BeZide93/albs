#include "Menu/PauseMenuMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

PauseMenuMgrDisposer::~PauseMenuMgrDisposer()
{
    if (this == sPauseMenuMgrDisposer) {
        sPauseMenuMgrDisposer = NULL;
        sPauseMenuMgr = NULL;
    }
}
