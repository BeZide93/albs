#include "Layout/FontMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Types.hpp"

FontMgrDisposer::~FontMgrDisposer()
{
    if (this == sFontMgrDisposer) {
        sFontMgrDisposer = NULL;
        sFontMgr = NULL;
    }
}
