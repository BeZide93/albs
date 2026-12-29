#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerMgrCameraInfo.hpp"

void PlayerCameraTarget::getCameraInfo(PlayerCameraInfo* outInfo)
{
    outInfo->mKind = mKind;
    outInfo->mPosition = &mPosition;
}
