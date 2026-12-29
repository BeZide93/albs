#include "Actor/Player/PlayerObjectPlace.hpp"

#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerModel.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateGroup.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Actor/Player/PlayerStateMgrBroomRide.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightFollower.hpp"
#include "Gfx/LightMgr.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void PlayerMgr::stopPullAnim()
{
    mPlayer->stopPullAnim();
}

// Stops the pull at a switch where the switch can go no further.
void PlayerObject::stopPullAnim()
{
    if (mStateMgr->getStateGroup() != cPlayerStateGroup_HookShot && mStateMgr->getStateGroup() != cPlayerStateGroup_PushPull) return;
    mModel->mUpperAnim.setSpeed(0.0f);
    mModel->mLowerAnim.setSpeed(0.0f);
}

void PlayerMgr::setPositionWithoutUpdate(sead::Vector3f* position, s32 angle)
{
    mPlayer->setPositionWithoutUpdate(position, angle);
}

// Like setPosition, without setting the mover and the model.
void PlayerObject::setPositionWithoutUpdate(sead::Vector3f* position, s32 angle)
{
    f32 x;
    mPrevPosition = *position;
    f32 y = position->y;
    f32 z = position->z;
    mPosition.x = position->x;
    mPosition.y = y;
    mPosition.z = z;
    mAngle = angle;
    LightMgr* sLightMgr2 = sLightMgr;
    for (s32 i = 0; sLightMgr2->mTransitions.mPtrNum > i; i++) {
        void* transition = (u32)sLightMgr2->mTransitions.mPtrNum > (u32)i ? sLightMgr2->mTransitions.mPtrs[i] : NULL;
        LightFollower* lightFollower = (LightFollower*)field<s32>(transition, 0x20);
        if (lightFollower) lightFollower->jumpTo(&mPosition);
        LightFollower* lightFollower2 = (LightFollower*)field<s32>(transition, 0x24);
        if (lightFollower2) lightFollower2->jumpTo(&mPosition);
    }
}
