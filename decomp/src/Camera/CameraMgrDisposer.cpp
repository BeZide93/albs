#include "Camera/CameraMgrDisposer.hpp"

#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Types.hpp"

CameraMgrDisposer::~CameraMgrDisposer()
{
    if (this == sCameraMgrDisposer) {
        sCameraMgrDisposer = NULL;
        sCameraMgr = NULL;
    }
}
