#include "Layout/WindowFocusMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Menu/FileSelectBParts.hpp"
#include "Types.hpp"

WindowFocusMgrDisposer::~WindowFocusMgrDisposer()
{
    if (this == sWindowFocusMgrDisposer) {
        sWindowFocusMgrDisposer = NULL;
        sWindowFocusMgr = NULL;
    }
}
