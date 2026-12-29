#include "Actor/Object/AreaDisableWallIn.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

void AreaDisableWallIn::onPlayerInside()
{
    if (sPlayerMgr->isPlayerScaled()) return;
    sPlayerMgr->disableWallIn();
}

void AreaDisableWallIn::calc()
{
    if (!isFlagOn(0)) {
        sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
        f32 playerX = playerPosition->x;
        f32 playerZ = playerPosition->z;
        f32 playerY = playerPosition->y + 0.1f;
        if (mBox.mMin.x <= playerX && playerX <= mBox.mMax.x && mBox.mMin.y <= playerY && playerY <= mBox.mMax.y && mBox.mMin.z <= playerZ && playerZ <= mBox.mMax.z) onPlayerInside();
    }
}

void PlayerMgr::disableWallIn()
{
    mPlayer->mIsWallInDisabledByArea = true;
}
