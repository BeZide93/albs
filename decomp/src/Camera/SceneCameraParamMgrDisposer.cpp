#include "Camera/SceneCameraParamMgrDisposer.hpp"

#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

SceneCameraParamMgrDisposer::~SceneCameraParamMgrDisposer()
{
    if (this == sSceneCameraParamMgrDisposer) {
        sSceneCameraParamMgrDisposer = NULL;
        sSceneCameraParamMgr = NULL;
    }
}
