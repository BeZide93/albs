#include "Gfx/CullingMgrDisposer.hpp"

#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_002335B8();

CullingMgrDisposer::~CullingMgrDisposer()
{
    if (this == sCullingMgrDisposer) {
        sCullingMgrDisposer = NULL;
        CullingMgr* sCullingMgr2 = sCullingMgr;
        sCullingMgr2->mIndexLock.~CriticalSection();
        sCullingMgr2->mEntryLock.~CriticalSection();
        __aeabi_vec_dtor((void*)sCullingMgr2->mBuffers, (void*)&func_002335B8, 0x5C1C, 2);
        sCullingMgr = NULL;
    }
}
