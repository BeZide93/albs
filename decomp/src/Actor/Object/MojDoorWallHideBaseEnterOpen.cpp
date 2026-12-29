#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MassTileIce.hpp"
#include "Actor/Object/MojDoorWallHideBase.hpp"
#include "Collision/CollisionBody.hpp"
#include "Raw.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void MojDoorWallHideBase::enterOpen()
{
    mIsOpened = true;
    mCollisionBody->mIsEnabled = false;
    playAnim(0);
    s32 v3 = toUInt(getAnimEndFrame());
    mTimer.mDuration = v3;
    if (v3 == 0) {
        mTimer.mRate = 0.0f;
    } else {
        mTimer.mRate = 1.0f / (f32)(u32)v3;
    }
    mTimer.mTime = 0;
    playSE(sead::SafeString("SE_DoorWallHide_OPEN"), NULL);
}
