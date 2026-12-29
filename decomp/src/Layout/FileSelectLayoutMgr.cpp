#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/FileSelectLayoutMgr.hpp"

FileSelectLayoutMgr::~FileSelectLayoutMgr()
{
    sLayoutArchiveMgr->unload(0xA);
}
