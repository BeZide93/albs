#include "Scene/SceneEnvMgrDisposer.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Raw.hpp"
#include "System/Startup.hpp"
#include "Types.hpp"

void func_00300C6C();

SceneEnvMgrDisposer::~SceneEnvMgrDisposer()
{
    if (this == sSceneEnvMgrDisposer) {
        sSceneEnvMgrDisposer = NULL;
        SceneEnvMgr* sSceneEnvMgr2 = sSceneEnvMgr;
        __aeabi_vec_dtor((void*)sSceneEnvMgr2->mSwitchedEnvBuffer, (void*)&func_00300C6C, 0x620, 0xA);
        __aeabi_vec_dtor((void*)sSceneEnvMgr2->mAreaEnvBuffer, (void*)&func_00300C6C, 0x620, 0xA);
        sSceneEnvMgr = NULL;
    }
}
