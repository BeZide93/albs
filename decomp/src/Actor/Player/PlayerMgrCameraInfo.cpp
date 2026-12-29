#include "Actor/Player/PlayerMgrCameraInfo.hpp"

#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Player/PlayerCameraTarget.hpp"
#include "Actor/Player/PlayerInput.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerMover.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Actor/Player/PlayerStateMgrWarpHole.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Types.hpp"

void PlayerMgr::getCameraInfo(PlayerCameraInfo* outInfo)
{
    mPlayer->getCameraInfo(outInfo);
}

void PlayerObject::getCameraInfo(PlayerCameraInfo* outInfo)
{
    s32 angle;
    outInfo->mSpeed = mInput->mStickPower;
    s16 state = mStateMgr->mState;
    if (state == 0x35 || state == 0x37 || state == 0x33 || state == 0x2C) {
        angle = mAngle;
    } else {
        angle = mInput->getStickAngle(mAngle);
    }
    outInfo->mAngle = angle;
    outInfo->mRoom = mMover->mGround.mCodes;
    outInfo->mWallInfo = &mWallInfo;
    outInfo->mWallAngle = mMover->mWallAngle;
    outInfo->mFloorHeight = sMapMgr->getFloorHeight();
    sead::Vector3f* prevCarryMove = sPlayerMgr->getPrevCarryMove();
    outInfo->mCarryMove.x = prevCarryMove->x;
    outInfo->mCarryMove.y = prevCarryMove->y;
    outInfo->mCarryMove.z = prevCarryMove->z;
    outInfo->mIsPreWallIn = (u16)mStateMgr->mState == 0x67 ? 1 : 0;
    outInfo->mFlags = 0;
    if (mVelocity.x == 0.0f && mVelocity.z == 0.0f) outInfo->mFlags = 1;
    u16 flags = outInfo->mFlags;
    outInfo->mFlags = (mMover->mGround.mFlags & 8) != 0 ? flags | 2 : flags & ~2;
    mCameraTarget->getCameraInfo(outInfo);
}
