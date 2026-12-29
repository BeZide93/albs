#include "Resource/GameResourceMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Resource/GameResourceMgrArchive.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

GameResourceMgrDisposer::~GameResourceMgrDisposer()
{
    if (this == sGameResourceMgrDisposer) {
        sGameResourceMgrDisposer = NULL;
        sGameResourceMgr->~GameResourceMgr();
        sGameResourceMgr = NULL;
    }
}
