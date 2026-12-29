#include "Actor/Object/ObjOmugaiShellFall.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Npc/NpcShadowLink.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjOmugaiShell.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjRock.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStatePreWall.hpp"
#include "Collision/CollisionShape.hpp"
#include "Collision/FloorKind.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/MapFieldParts.hpp"
#include "Gfx/Shadow.hpp"
#include "Math/Vector.hpp"
#include "Menu/MapMgr.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void ObjOmugaiShell::startFall()
{
    if ((u8)mStateMachine.mState != cState_Binding) return;
    mStateMachine.change(cState_FallSt);
}

void ObjOmugaiShell::executeFallEd()
{
    sead::Vector3f correction;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    correction = *&sead::Vector3f::zero;
    if (moveAndCollide(&correction, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 0.1f) != 0) {
        mPosition.setAdd(mPosition, correction);
        mStateMachine.change(cState_Wait);
    }
    if (touchesValley()) {
        mStateMachine.change(cState_Valley);
        return;
    }
    if (!isInWater()) {
        updateTransform();
        return;
    }
    mStateMachine.change(cState_Water);
}

void ObjOmugaiShell::executeFallMd()
{
    sead::Vector3f correction;
    s32 landEffect[2];
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    AnimTrack* track = mAnimator->mTracks;
    if (!track->mIsLoop) {
        f32 frame = track->mFrame;
        if (!(track->mSpeed >= 0.0f)) {
            if (!(frame <= 0.0f)) goto L25;
        } else if (frame != track->mEndFrame) {
            goto L25;
        }
        mStateMachine.change(cState_FallEd);
    }
L25:;
    correction = *&sead::Vector3f::zero;
    if (moveAndCollide(&correction, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 0.1f) != 0) {
        mPosition.setAdd(mPosition, correction);
        mVelocity.y = 0.0f;
    }
    if (isOnGround() && !mHasLanded) {
        mHasLanded = true;
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)landEffect), effects, "Land");
    }
    if (touchesValley()) {
        mStateMachine.change(cState_Valley);
        AnimRequest request2(3, 0, false);
        mAnimator->play(&request2);
        return;
    }
    if (isInWater()) {
        mStateMachine.change(cState_Water);
        AnimRequest request(3, 0, false);
        mAnimator->play(&request);
        return;
    }
    f32 tilt = mModel->mTiltBackRate + 0.1f;
    ActorModel* model = mModel;
    if (tilt > 1.0f) tilt = 1.0f;
    model->mTiltBackRate = tilt;
    updateTransform();
}

void ObjOmugaiShell::executeFallSt()
{
    sead::Vector3f correction;
    AnimTrack* track = mAnimator->mTracks;
    if (!track->mIsLoop) {
        if (!(track->mSpeed >= 0.0f)) {
            if (!(track->mFrame <= 0.0f)) goto L1C;
        } else if (track->mFrame != track->mEndFrame) {
            goto L1C;
        }
        mStateMachine.change(cState_FallMd);
    }
L1C:;
    correction = *&sead::Vector3f::zero;
    if (moveAndCollide(&correction, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 0.1f) != 0) mPosition.setAdd(mPosition, correction);
    updateTransform();
}

void ObjOmugaiShell::executeLifted()
{
    sPlayerMgr->getHandsPosition(&mPosition);
    mPosition.y += 0.3f;
    mAngle = *sPlayerMgr->mPlayerAngle;
    updateTransform();
    s32 currentRoom = sMapMgr->getCurrentRoom();
    if (currentRoom != mRoom) mIsGone = true;
}

void ObjOmugaiShell::executePurple()
{
    sead::Vector3f correction;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    correction = *&sead::Vector3f::zero;
    if (moveAndCollide(&correction, (sead::Vector3f*)&sead::Vector3f::zero, 0xDDF, 0.1f) != 0) {
        mPosition.setAdd(mPosition, correction);
        mStateMachine.change(cState_Wait);
    }
    if (touchesValley()) {
        mStateMachine.change(cState_Valley);
        return;
    }
    if (!isInWater()) {
        updateTransform();
        return;
    }
    mStateMachine.change(cState_Water);
}

void ObjOmugaiShell::executeThrown()
{
    s32 landEffect[2];
    sead::Vector3f correction;
    f32 x;
    mVelocity.y -= 0.0125f;
    mPosition.setAdd(mPosition, mVelocity);
    if ((s32)mStateMachine.mTimer >= 0xD) {
        if (!mHasCheckedValley) {
            mHasCheckedValley = true;
            if (getFloorKind(&mPosition, true, NULL, false) == cFloorKind_Valley) {
                mStateMachine.change(cState_Valley);
                return;
            }
        }
        f32 velocityZ = mVelocity.z * 0.9f;
        mVelocity.x *= 0.9f;
        mVelocity.z = velocityZ;
    }
    f32 radius = field<f32>(mShape, 0x58);
    correction.x = 0.0f;
    f32 halfRadius = radius * 0.5f;
    correction.y = halfRadius;
    correction.z = 0.0f;
    mHitNormal.x = 0.0f;
    mHitNormal.y = 0.0f;
    mHitNormal.z = 0.0f;
    if (moveAndCollide(&correction, 0xD9F, halfRadius) != 0) {
        mHitNormal.normalize();
        f32 normalX = mHitNormal.x;
        if (normalX != 0.0f || mHitNormal.y != 0.0f || mHitNormal.z != 0.0f) {
            f32 normalSpeed = normalX * mVelocity.x + mHitNormal.y * mVelocity.y + mHitNormal.z * mVelocity.z;
            if (0.0f > normalSpeed) mVelocity.setMulAdd(normalSpeed * -1.5f, mHitNormal, mVelocity);
        } else {
            mVelocity.x = 0.0f;
            mVelocity.y = 0.0f;
            mVelocity.z = 0.0f;
        }
        f32 velocityX = mVelocity.x;
        f32 velocityY = mVelocity.y;
        f32 nowVelocityZ = mVelocity.z;
        if (velocityX * velocityX + velocityY * velocityY + nowVelocityZ * nowVelocityZ < 0.0001f) mStateMachine.change(cState_Wait);
    }
    if (isOnGround() && !mHasLanded) {
        mHasLanded = true;
        xlink::UserInstanceELink* effects = mEventPlayer.mEffects;
        if (effects) xlink::UserInstanceELink::searchAndEmit(((xlink::HandleELink*)landEffect), effects, "Land");
    }
    if (!touchesValley()) {
        if (isInWater()) mStateMachine.change(cState_Water);
    } else {
        mStateMachine.change(cState_Valley);
    }
    if (isFallenOut()) mIsDead = true;
    updateTransform();
}

void ObjOmugaiShell::executeValley()
{
    mPosition.setAdd(mPosition, mVelocity);
    if (mFallMotion.updateFall()) mIsGone = true;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = mScale;
    updateTransform();
}

void ObjOmugaiShell::setDetached()
{
    f32 x;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mShadow->setVisible(true);
    bool isAtWall = isInFrontOfWall();
    mModel->mTiltBackRate = isAtWall ? 0.3f : 1.0f;
    mScale.z = 0.9f;
    mScale.y = 0.9f;
    mScale.x = 0.9f;
    ActorModel* model = mModel;
    model->mFlags |= 0x40000000;
    model->mScale = mScale;
}
