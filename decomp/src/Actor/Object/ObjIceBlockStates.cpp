#include "Actor/Object/ObjIceBlockStates.hpp"

#include "Actor/ActorCircleMgrAdd.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/ObjIceBlock.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/FloorKind.hpp"
#include "Field/MapFieldParts.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Scene/TaskMainGame.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

void ObjIceBlock::executeBreak()
{
    mIsDone = true;
}

void ObjIceBlock::executeSlide()
{
    sead::Vector3f correction;
    ActorCircleArg circleArg;
    sead::Vector3f pushDirection;
    sead::Vector3f center;
    f32 x;
    f32 y;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    u32 time = mSlideTimer.mTime;
    if (time < mSlideTimer.mDuration) {
        mSlideTimer.mTime = (s32)time + 1;
        f32 scaleRate = 1.0f;
        f32 x6 = 0.25f * (mPosition.y - mThrowerY - 0.0f) / 2.0f + scaleRate;
        if (x6 > 1.0f) scaleRate = x6;
        mScaleRate = x6;
        mScaleRate = scaleRate;
        if (!mHasCheckedFloor) {
            mHasCheckedFloor = true;
            if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) goto L6D;
        }
        center.x = 0.0f;
        center.y = 0.5f;
        center.z = 0.0f;
        correction = *&sead::Vector3f::zero;
        if (moveAndCollide(&correction, &center, 0xD9F, 0.5f) != 0) {
            pushDirection = correction;
            pushDirection.normalize();
            circleArg.mFrameNum = 1;
            circleArg.mDelay = 1;
            circleArg.mCenter = mPosition;
            circleArg.mRadius = 4.5f;
            sActorCircleMgr->add(this, &circleArg);
            if (touchesValley() && !isOnGround()) goto L6D;
            if (isInWater()) {
                mStateMachine.change(cState_WaterDrop);
                return;
            }
            if (touchesWater()) {
                mStateMachine.change(cState_Break);
                mBreakSound.setLowPassFilterFrequency(0, -0.3f);
                playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &mBreakSound);
                mBreakSound.setStartDelay(5);
                return;
            }
            if (isOnWall()) goto L93;
            y = correction.y;
            if (y != 0.0f) {
                f32 y2 = mPosition.y;
                mVelocity.y = 0.0f;
                mPosition.y = y2 + y;
            }
        }
        playSE2(sead::SafeString("SE_IceBlock_SLIDE"), NULL);
        return;
    L6D:;
        mStateMachine.change(cState_Fall);
        return;
    }
L93:;
    mStateMachine.change(cState_Break);
}

void ObjIceBlock::executeLifted()
{
    sPlayerMgr->getHandsPosition(&mPosition);
    PlayerMgr* sPlayerMgr2 = sPlayerMgr;
    mAngle = *sPlayerMgr2->mPlayerAngle;
    f32 y = sPlayerMgr2->mPlayerPosition->y;
    mThrowerY = y;
    f32 x = 1.0f;
    f32 x2 = 0.25f * (mPosition.y - y - 0.0f) / 2.0f + x;
    if (x2 > 1.0f) x = x2;
    mScaleRate = x2;
    mScaleRate = x;
    s32 currentRoom = sMapMgr->getCurrentRoom();
    if (currentRoom != mStartRoom) mIsDone = true;
}

void ObjIceBlock::executeThrown()
{
    ActorCircleArg circleArg;
    sead::Vector3f center;
    f32 x;
    u32 time = mThrowTimer.mTime;
    if (time < mThrowTimer.mDuration) mThrowTimer.mTime = (s32)time + 1;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    f32 scaleRate = 1.0f;
    f32 x6 = 0.25f * (mPosition.y - mThrowerY - 0.0f) / 2.0f + scaleRate;
    if (x6 > 1.0f) scaleRate = x6;
    mScaleRate = x6;
    mScaleRate = scaleRate;
    center.x = 0.0f;
    center.y = 0.5f;
    center.z = 0.0f;
    if (moveAndCollide(NULL, &center, 0xD9F, 0.5f) == 0) {
        u32 time2 = mSlideTimer.mTime;
        if (time2 < mSlideTimer.mDuration) {
            mSlideTimer.mTime = (s32)time2 + 1;
            return;
        }
    } else {
        circleArg.mFrameNum = 1;
        circleArg.mDelay = 1;
        circleArg.mCenter = mPosition;
        circleArg.mRadius = 4.5f;
        sActorCircleMgr->add(this, &circleArg);
        if (touchesValley() && !isOnGround()) {
            mStateMachine.change(cState_Fall);
            return;
        }
        if (isInWater()) {
            mStateMachine.change(cState_WaterDrop);
            return;
        }
        if (touchesWater()) {
            mStateMachine.change(cState_Break);
            mBreakSound.setLowPassFilterFrequency(0, -0.3f);
            playSE(sead::SafeString("SE_OBJ_FALL_WATER_FLAT"), &mBreakSound);
            mBreakSound.setStartDelay(5);
            return;
        }
        if (mVelocity.x != 0.0f || mVelocity.z != 0.0f) {
            playSE(sead::SafeString("SE_IceBlock_LAND"), NULL);
            mStateMachine.change(cState_Slide);
            return;
        }
    }
    mStateMachine.change(cState_Break);
}

void ObjIceBlock::enterMelt()
{
    playSE(sead::SafeString("SE_IceBlock_MELT"), NULL);
}
