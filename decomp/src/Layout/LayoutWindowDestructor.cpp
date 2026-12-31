#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/LayoutMgr.hpp"
#include "Layout/LayoutWindow.hpp"
#include "Layout/WindowFocusMgrWindows.hpp"
#include "Menu/FileSelectBParts.hpp"

LayoutWindow::~LayoutWindow()
{
    removeFocusWindow(sWindowFocusMgr, this);
    sLayoutMgr->removeWindow(this);
}
