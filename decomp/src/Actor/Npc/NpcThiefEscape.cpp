#include "Actor/Actor.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyBlackShueyesAppear.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkState.hpp"
#include "Actor/Npc/NpcFortuneBase.hpp"
#include "Actor/Npc/NpcThief.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/RailMoverCurve.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

// Shows up again once his place has been out of the camera's view for long enough.
void NpcThief::executeEscapeHide()
{
    s32 newFrames;
    bool isFar = isFarFromCamera(&mPosition, true);
    u16 hideFrames = mHideFrames;
    if (!isFar) {
        s32 frames = (u16)(hideFrames + 1);
        mHideFrames = frames;
        if ((u32)frames >= 0x28) {
            if ((u32)frames > 0xF0) mHideFrames = 0xF0;
            return;
        }
        newFrames = 0x28;
    } else {
        if (hideFrames == 0) {
            mViewDistanceSq = mBaseViewDistanceSq;
            show(true);
            changeState(5, 0);
            return;
        }
        newFrames = hideFrames - 1;
    }
    mHideFrames = newFrames;
}

void NpcThief::executeEscapeWait()
{
    if (!mIsChaseOn) {
        if (!isFlagOn(0)) return;
        mIsChaseOn = true;
        if (isFlagOn(1)) goto L3D;
    } else {
        u8 anim = mAnim;
        if (anim != 4) {
            if (anim == 2 && mAngle != 0 && chaseRate(&mAngle, 0, 0x16C16C1 >> 1, 0x16C16C1, 0.2f)) playAnim(6, -1);
            if (sPlayerMgr->isPlayerScaled()) return;
            if (isPlayerInView((s32)(s32)0x80000000, 2.0f, 5.5f)) goto L3D;
            if (!isPlayerInView((s32)(s32)0x80000000, 5.0f, 5.5f)) return;
            playAnim(4, -1);
            mAnimator->mTracks->mSpeed = 2.0f;
            return;
        }
        turnToPlayer(0.2f, 11930464.0f, 23860928.0f);
        if (!isAnimEnd()) return;
    }
    changeState(6, 0);
    return;
L3D:;
    changeState(8, 0);
}

void NpcThief::enterEscape()
{
    mHideFrames = 0;
    mSpeed = 0.2f;
    playAnim(5, -1);
    mAnimator->mTracks->mSpeed = 2.0f;
}

void NpcThief::enterGoRail()
{
    sead::Vector3f railDirection;
    sead::Vector3f fromPlayer;
    sead::Vector3f direction;
    sead::Vector3f toRail;
    f32 x;
    void* escapeRail;
    playAnim(5, -1);
    mAnimator->mTracks->mSpeed = 2.0f;
    fromPlayer.setSub(mPosition, *Actor::getPlayerPosition());
    f32 x9 = fromPlayer.x;
    f32 y = fromPlayer.y;
    direction.x = x9;
    direction.y = y;
    direction.z = 0.0f;
    if (x9 == 0.0f) direction.x = 1.0f;
    s32 side = angleOf(direction);
    s16* rails = &mEscapeRails[0];
    if (direction.y < -2.0f) {
        mRunSpeed = 0.21f;
    } else {
        mRunSpeed = 0.17f;
        rails = side > 0 ? &rails[1] : &rails[2];
    }
    s32 angle = mAngle;
    s16 railIndex = *rails;
    MapMgr* sMapMgr2 = sMapMgr;
    if (sMapMgr2) {
        bool hasRails = sMapMgr2->hasRails();
        if ((hasRails ^ 1) == 0) {
            sead::PtrArrayImpl* allRails = sMapMgr2->getRails();
            if ((u32)allRails->mPtrNum > (u32)railIndex) {
                escapeRail = allRails->mPtrs[railIndex];
                goto L43;
            }
        }
        escapeRail = NULL;
    L43:;
        mEscapeRail = (Rail*)escapeRail;
        if (escapeRail) {
            mEscapeRailPoint = 0;
            mRailWalker.mIsGoingBack = 0;
            Rail* rail = mRail;
            RailPoint** p3 = rail->mPoints.ptrs();
            if (p3 && rail->mPoints.mPtrNum != 0) {
                RailPoint* firstPoint = *p3;
                if (firstPoint) {
                    toRail.setSub(firstPoint->mPosition, mPosition);
                    railDirection = toRail;
                    angle = angleOf(railDirection);
                }
            }
        }
    }
    startRail((u8)railIndex, 0);
    initRailWalker(false, false, false, mAnim == mRunAnim ? mRunSpeed : mWalkSpeed, false, angle, &mPosition);
}

// True if the position is out of the square around the point the camera looks at.
bool NpcThief::isFarFromCamera(sead::Vector3f* position, bool isNearer)
{
    s32 camera = (s32)sCameraMgr->mCamera;
    if (camera != 0) {
        f32 diffX = position->x - field<f32>(camera, 0x1B0);
        f32 diffZ = position->z - field<f32>(camera, 0x1B8);
        if (!isNearer) {
            if (diffX >= -11.0f && diffX <= 11.0f && diffZ >= -11.0f && diffZ <= 11.0f) return false;
        } else if (diffX >= -10.0f && diffX <= 10.0f && diffZ >= -10.0f && diffZ <= 10.0f) {
            return false;
        }
        camera = 1;
        return camera;
    }
    return camera;
}

void NpcThief::executeEscapeSurprise()
{
    requestTalk();
    turnToPlayer(0.2f, 11930464.0f, 23860928.0f);
}

void NpcThief::enterEscapeHide()
{
    mViewDistanceSq = -1.0f;
    hide();
    playAnim(0, -1);
    mSpeed = 0.0f;
    mAngle = 0;
    mPrevPosition = mStartPosition;
    mPosition = mStartPosition;
    mHideFrames = 0xF0;
}

void NpcThief::enterEscapeWait()
{
    mSpeed = 0.0f;
    if (mAngle == 0) {
        playAnim(0, -1);
        return;
    }
    playAnim(2, -1);
}

void NpcThief::exitEscapeSurprise(s32 next)
{
    mNpcFlags |= 8;
    if (next == 2) mFirstState = 0;
}

void NpcThief::enterEscapeSurprise()
{
    playAnim(0, -1);
    mSpeed = 0.0f;
    requestTalk();
}
