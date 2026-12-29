#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Types.hpp"

void CameraMgr::shake(s32 kind)
{
    mCamera->shake(kind);
}
