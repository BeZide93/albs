#include "Camera/CameraLimitAreaMgrDisposer.hpp"

#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

CameraLimitAreaMgrDisposer::~CameraLimitAreaMgrDisposer()
{
    if (this == sCameraLimitAreaMgrDisposer) {
        sCameraLimitAreaMgrDisposer = NULL;
        sCameraLimitAreaMgr = NULL;
    }
}
