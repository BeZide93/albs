#include "Actor/Object/MapleBase.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MapleAnim.hpp"
#include "Actor/Object/MapleStep.hpp"
#include "Actor/Object/ObjEyeBall.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateMgr.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/SweepQuery.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Gfx/WorldRendererView.hpp"
#include "Layout/InOutWidget.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/MenuMgr.hpp"
#include "Menu/PinParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void func_0010BDF0();
extern f32 data_006A1EA4;
extern f32 data_006A1EA8;
extern f32 data_006A1EAC;
extern f32 data_006A1EB0;
extern s32 data_006A1EB4;
extern s32 data_006A1EB8;
extern f32 data_006A1EBC;
extern f32 data_006A1EC0;
extern f32 data_006A1EC4;
extern f32 data_006A1EC8;
extern f32 data_006A1ECC;
extern f32 data_006A1ED0;
extern f32 data_006A1ED4;
extern f32 data_006A1ED8;
extern u8 data_006A1EDC[];

// a1 is only what an unused register held; the point itself comes in float registers.
bool MapleBase::isLineBlocked(f32 x, f32 y, f32 z)
{
    s32 query[11];
    s32 start[3];
    s32 end[4];
    s32 z2 = bits(mPosition.z);
    copy<2>(start, &mPosition);
    field<s32>(start, 0x8) = z2;
    field<f32>(end, 0x0) = x;
    field<f32>(end, 0x4) = y;
    field<f32>(end, 0x8) = z;
    field<s32>(query, 0x0) = 0;
    field<s32>(query, 0x4) = 0;
    field<s32>(query, 0x8) = 0;
    field<s32>(query, 0xC) = 0;
    field<s16>(query, 0x10) = -1;
    field<s32>(query, 0x18) = 0;
    field<f32>(query, 0x24) = 0.0f;
    field<u8>(query, 0x28) = 0;
    field<s32>(query, 0x20) = (s32)start;
    field<s32>(query, 0x1C) = (s32)end;
    field<u8>(query, 0x29) = 1;
    field<s32>(query, 0x14) = 0x78;
    return sCollisionMgr->checkLine((SweepQuery*)query, 0x33);
}

void MapleBase::playAnim(MapleAnim anim, f32 speed)
{
    AnimRequest request;
    if (!mIsBroomOnly) {
        mModel->setVisible(true);
        mShadow->setVisible(true);
        request.mTrackNum = 0;
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = anim;
        request.mBlendFrames = 0xA;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&request);
        AnimTrack* tracks = mAnimator->mTracks;
        if (tracks->mFrame != 0.0f) {
            tracks->mFrame = 0.0f;
            tracks->mIsFrameSet = true;
        }
        mAnimator->mTracks->mSpeed = speed;
    }
}

void MapleBase::createBroom()
{
    AnimRequest request;
    mBroomModel = createModel(0, 1, 0, true, 0, 0);
    mBroomAnimator = new Animator(2, sEmptyString, 1);
    ModelResource* modelResources = mProfile->mModelResources[1];
    for (s32 i = 0; i < 2; i++) {
        mBroomAnimator->loadResource_00169688(i, sObjMapleBroomAnimNames[i], modelResources);
        mBroomAnimator->bind(i, mBroomModel);
    }
    mBroomAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mBroomAnimator->play(&request);
    AnimTrack* tracks = mBroomAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mBroomAnimator->mTracks->mSpeed = 1.0f;
}

void MapleBase::playTalkAnim()
{
    playAnim(cMapleAnim_FlyTalk, 1.0f);
}

void MapleBase::playBroomAnim(s32 anim, f32 speed)
{
    AnimRequest request;
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mKeepsPrevMoving = false;
    request.mBlendFrames = 0xA;
    request.mTrackBuffer[0].mAnim = anim;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mBroomAnimator->play(&request);
    AnimTrack* tracks = mBroomAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mBroomAnimator->mTracks->mSpeed = speed;
}

void MapleBase::updateModels(bool isBroomOnly)
{
    sead::Matrix34f offsetMatrix;
    f32 x;
    f32 modelOffsetY = mModelOffsetY;
    offsetMatrix.m[0][0] = 1.0f;
    offsetMatrix.m[0][1] = 0.0f;
    offsetMatrix.m[0][2] = 0.0f;
    offsetMatrix.m[1][0] = 0.0f;
    offsetMatrix.m[1][1] = 1.0f;
    offsetMatrix.m[1][2] = 0.0f;
    offsetMatrix.m[2][0] = 0.0f;
    offsetMatrix.m[2][1] = 0.0f;
    offsetMatrix.m[2][2] = 1.0f;
    offsetMatrix.m[0][3] = 0.0f;
    offsetMatrix.m[1][3] = modelOffsetY;
    offsetMatrix.m[2][3] = 0.0f;
    ActorModel* broomModel = mBroomModel;
    broomModel->mFlags |= 0x40000000;
    makeRotation(&broomModel->mMatrix, mAngleX, mAngle, 0);
    ActorModel* broomModel2 = mBroomModel;
    broomModel2->mFlags |= 0x40000000;
    broomModel2->mMatrix.m[0][3] = mPosition.x;
    broomModel2->mMatrix.m[1][3] = mPosition.y;
    broomModel2->mMatrix.m[2][3] = mPosition.z;
    ActorModel* broomModel3 = mBroomModel;
    broomModel3->mFlags |= 0x40000000;
    broomModel3->mScale.x = 1.0f;
    broomModel3->mScale.y = 1.0f;
    broomModel3->mScale.z = 1.0f;
    mBroomModel->updateMatrix();
    ActorModel* broomModel4 = mBroomModel;
    broomModel4->mFlags |= 0x40000000;
    multiplyMatrix(&broomModel4->mMatrix, &mBroomModel->mMatrix, &offsetMatrix);
    mBroomModel->updateMatrix();
    mShadow->setPosition(&mPosition);
    if (!isBroomOnly) {
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeRotation(&model->mMatrix, mAngleX, mAngle, 0);
        ActorModel* model2 = mModel;
        model2->mFlags |= 0x40000000;
        model2->mMatrix.m[0][3] = mPosition.x;
        model2->mMatrix.m[1][3] = mPosition.y;
        model2->mMatrix.m[2][3] = mPosition.z;
        ActorModel* model3 = mModel;
        model3->mFlags |= 0x40000000;
        model3->mScale.x = 1.0f;
        model3->mScale.y = 1.0f;
        model3->mScale.z = 1.0f;
        mModel->updateMatrix();
        ActorModel* model4 = mModel;
        model4->mFlags |= 0x40000000;
        multiplyMatrix(&model4->mMatrix, &mModel->mMatrix, &offsetMatrix);
        mModel->updateMatrix();
    }
}

void MapleBase::executeDeliveryFly()
{
    sead::Vector3f viewPosition;
    sead::Vector3f offset;
    sead::Vector3f lookAt;
    sead::Vector3f vector;
    f32 newOffsetY;
    MapleStep step = mStep;
    if (step == cMapleStep_Arrive) {
        s32 moveAngle = mMoveAngle;
        f32* p = &sSinCosTable[((u32)moveAngle >> 0x18) * 4];
        mPosition.x = mPosition.x + (*p + p[1] * ((f32)(u32)(moveAngle & 0xFFFFFF) * 5.9604645e-8f)) * 0.05f;
        f32 targetY = mTargetPosition.y;
        f32 currentY = mPosition.y;
        f32 newY = currentY + (targetY - currentY) * 0.05f;
        mPosition.y = newY;
        f32 heightDiff = newY - targetY;
        if (!(heightDiff > 0.0f)) heightDiff = -heightDiff;
        if (heightDiff <= 0.5f) {
            playAnim(cMapleAnim_Lower, 1.0f);
            playBroomAnim(1, 1.0f);
            mModelOffsetYGoal = 0.0f;
            mAngleXGoal = 0;
            mStep = cMapleStep_SetDown;
        }
    } else {
        if (step == cMapleStep_SetDown) {
            f32 modelOffsetYGoal = mModelOffsetYGoal;
            f32 goal = modelOffsetYGoal + -modelOffsetYGoal * 0.25f;
            mModelOffsetYGoal = goal;
            f32 modelOffsetY = mModelOffsetY;
            f32 change = (goal - modelOffsetY) * 0.1f;
            if (!(change > 0.0f)) change = -change;
            if (change < 0.01f) {
                change = 0.01f;
            } else if (change > 0.5f) {
                change = 0.5f;
            }
            if (!(modelOffsetY < goal)) {
                if (!(modelOffsetY > goal)) goto L7C;
                newOffsetY = modelOffsetY - change;
                if (!(newOffsetY <= goal) && !(newOffsetY > modelOffsetY)) goto L7B;
            } else {
                newOffsetY = modelOffsetY + change;
                if (!(goal <= newOffsetY) && !(modelOffsetY > newOffsetY)) goto L7B;
            }
            mModelOffsetY = goal;
            goto L7C;
        L7B:;
            mModelOffsetY = newOffsetY;
        L7C:;
            chaseRate(&mAngleXGoal, 0, sMapleTiltMinStep, sMapleTiltMaxStep, 0.5f);
            chaseRate(&mAngleX, mAngleXGoal, sMapleTiltMinStep, sMapleTiltMaxStep, 0.5f);
            Animator* broomAnimator = mBroomAnimator;
            AnimTrack* tracks = broomAnimator->mTracks;
            if (!tracks->mIsLoop) {
                f32 frame = tracks->mFrame;
                if (!(tracks->mSpeed >= 0.0f)) {
                    if (!(frame <= 0.0f)) goto L9B;
                } else if (frame != tracks->mEndFrame) {
                    goto L9B;
                }
                playAnim(cMapleAnim_FlyWait, 1.0f);
                playBroomAnim(0, 1.0f);
                mTargetPosition.x = mEntrancePosition.x + sMapleDeliveryOffset.x;
                mTargetPosition.y += sMapleDeliveryOffset.y;
                mSpeed = 0.2f;
                mVelocity.y = 0.2f;
                mStep = cMapleStep_Leave;
                goto LE7;
            }
        L9B:;
            f32* p2 = &broomAnimator->mTracks->mFrame;
            f32 broomFrame = *p2;
            f32 broomPrevFrame = p2[1];
            f32 broomEndFrame = p2[3];
            if (!(broomPrevFrame <= broomFrame)) {
                if (!(broomEndFrame <= broomPrevFrame)) {
                    if ((!(10.0f > broomPrevFrame) || !(10.0f <= broomEndFrame)) && !(10.0f <= broomFrame)) return;
                } else if (!(10.0f <= broomFrame)) {
                    return;
                }
            } else if (!(broomPrevFrame < 10.0f) || !(broomFrame >= 10.0f)) {
                return;
            }
            sPlayerMgr->startBroomLand();
            mModelOffsetYGoal = -12.0f;
            mAngleXGoal = sMapleSetDownTilt;
            return;
        }
        if (step != cMapleStep_Leave) {
            if (step != cMapleStep_End) return;
            goto L19;
        }
    LE7:;
        chaseRate(&mAngleXGoal, 0, sMapleTiltMinStep, sMapleTiltMaxStep, 0.1f);
        chaseRate(&mAngleX, mAngleXGoal, sMapleTiltMinStep, sMapleTiltMaxStep, 0.1f);
        offset.x = 0.0f;
        offset.y = 1.0f;
        offset.z = 0.0f;
        vector.setAdd(mPosition, offset);
        lookAt = vector;
        sPlayerMgr->requestLookAt(&lookAt, 2, 0.07f);
        viewPosition = mPosition;
        if (isSphereInView(sWorldRenderer, &viewPosition, 3.0f)) return;
        mTimer.mDuration = 0xA;
        mTimer.mRate = 0.1f;
        mTimer.mTime = 0;
        mStep = cMapleStep_End;
    L19:;
        u32 time = mTimer.mTime;
        if (time < mTimer.mDuration) {
            mTimer.mTime = (s32)time + 1;
        } else {
            mIsDead = true;
        }
    }
}

void MapleBase::executeRecoveryFlyUp()
{
    sead::Vector3f viewPosition;
    f32 x;
    f32 x5;
    f32 x6;
    s32 nextStep;
    f32 newY;
    chaseRate(&mHeadCallback.mAngle, 0, 0xB60B60, 0x38E38E3, 0.4f);
    MapleStep step = mStep;
    if (step == cMapleStep_FlyOff || step == cMapleStep_WaitForMenu) {
        u32 time = mWipeOutTimer.mTime;
        if (time < mWipeOutTimer.mDuration) {
            mWipeOutTimer.mTime = (s32)time + 1;
        } else if (!mHasAskedWipeOut) {
            mHasAskedWipeOut = true;
            mNeedsWipeOut = true;
        }
    }
    s32 riseFrames = (u16)(mRiseFrames + 1);
    mRiseFrames = riseFrames;
    if (step == cMapleStep_Rise) {
        f32 targetY = mTargetPosition.y;
        f32 currentY = mPosition.y;
        f32 change = (targetY - currentY) * 0.1f;
        if (!(change > 0.0f)) change = -change;
        if (change < 0.01f) {
            change = 0.01f;
        } else if (change > 0.5f) {
            change = 0.5f;
        }
        if (!(currentY < targetY)) {
            if (!(currentY > targetY)) goto L60;
            newY = currentY - change;
            if (!(newY <= targetY) && !(newY > currentY)) goto L5F;
        } else {
            newY = currentY + change;
            if (!(targetY <= newY) && !(currentY > newY)) goto L5F;
        }
        mPosition.y = targetY;
        goto L60;
    L5F:;
        mPosition.y = newY;
    L60:;
        if ((u32)riseFrames < 0x28) return;
        mVelocity.y = -0.1f;
        mStep = cMapleStep_FlyOff;
    } else if (step != cMapleStep_FlyOff) {
        if (step != cMapleStep_WaitForMenu || !sMenuMgr->isWipeClosed()) return;
        u16* menuFlags = &sMenuMgr->mFlags;
        *menuFlags |= 128;
        nextStep = 8;
        goto L35;
    }
    x5 = mVelocity.y + 0.0125f;
    if (x5 > 0.3f) x5 = 0.3f;
    mVelocity.y = x5;
    if (!mIsSideBlocked) {
        f32 speed = mSpeed;
        if (!(speed < 0.05f)) {
            if (!(speed > 0.05f)) goto L8C;
            x6 = speed - 0.1f;
            if (!(x6 <= 0.05f) && !(x6 > speed)) goto L8B;
        } else {
            x6 = speed + 0.1f;
            if (!(0.05f <= x6) && !(speed > x6)) goto L8B;
        }
        mSpeed = 0.05f;
        goto L8C;
    L8B:;
        mSpeed = x6;
    L8C:;
        chaseRate(&mAngleX, (s32)(s32)0xEAAAAAAB, 0, sMapleRiseTiltMaxStep, 0.5f);
    }
    viewPosition = mPosition;
    if (isSphereInView(sWorldRenderer, &viewPosition, 3.0f)) return;
    mHasAskedWipeOut = true;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    mSpeed = 0.0f;
    nextStep = 4;
    mNeedsWipeOut = true;
L35:;
    mStep = (MapleStep)nextStep;
}

void MapleBase::enterDeliveryFly()
{
    sead::Vector3f toEntrance;
    MapMgr* sMapMgr2 = sMapMgr;
    f32 z = sMapMgr2->mEntrance.mPosition.z;
    f32 x = sMapMgr2->mEntrance.mPosition.x;
    f32 y = sMapMgr2->mEntrance.mPosition.y;
    mEntrancePosition.z = z;
    mEntrancePosition.x = x;
    mEntrancePosition.y = y;
    f32 x2 = mEntrancePosition.x;
    f32 y2 = mEntrancePosition.y;
    mPosition.z = z;
    mPosition.x = x2;
    mPosition.y = y2;
    mTargetPosition = mEntrancePosition;
    mTargetPosition.y += sMaplePickUpOffset.y;
    mPosition.y += sMapleDeliveryOffset.y;
    mPosition.x += sMapleDeliveryOffset.x;
    mAngle = 0x40000000;
    toEntrance.setSub(mEntrancePosition, mPosition);
    mMoveAngle = angleOf(toEntrance);
    mStep = cMapleStep_Arrive;
    playAnim(cMapleAnim_Fly, 1.0f);
    playBroomAnim(0, 1.0f);
    sPlayerMgr->startBroomTransferIn(mId);
}

void MapleBase::executeRecoveryFlyDown()
{
    sead::Vector3f offset;
    sead::Vector3f lookAt;
    sead::Vector3f vector;
    f32 x;
    MapleStep step = mStep;
    if (step == cMapleStep_Come) {
        if (!chaseRate(&mPosition, mTargetPosition, 0.1f, 0.2f, 0.5f)) return;
        playAnim(cMapleAnim_FlyTalk, 1.0f);
        unk48C = 0;
        mTimer.mDuration = 0x32;
        mTimer.mRate = 0.02f;
        mTimer.mTime = 0;
        mStep = cMapleStep_Talk;
    } else if (step != cMapleStep_Talk) {
        return;
    }
    chaseRate(&mHeadCallback.mAngle, sMapleTalkHeadAngle, 0xB60B60, 0x38E38E3, 0.4f);
    offset.x = 0.0f;
    offset.y = 1.0f;
    offset.z = 0.0f;
    vector.setAdd(mPosition, offset);
    lookAt = vector;
    sPlayerMgr->requestLookAt(&lookAt, 3, 0.07f);
    sPlayerMgr->startBroomRide(mId);
    u32 time = mTimer.mTime;
    if (mTimer.mDuration > time) {
        mTimer.mTime = (s32)time + 1;
    } else if (mIsTalkDone) {
        playAnim(cMapleAnim_FlyWait, 1.0f);
        playBroomAnim(0, 1.0f);
        mStateMachine.change(cState_RecoveryFlyUp);
    }
}

// The state is called with no arguments; a1 is only what an unused register held.
void MapleBase::enterRecoveryFlyUp()
{
    f32 targetY = mTargetPosition.y;
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 cameraX = at->x;
    sead::Vector3f* at2 = sCameraMgr->getAt();
    f32 targetZ = mPosition.z;
    f32 targetX = at2->x < mPosition.x ? cameraX + 8.0f : cameraX - 8.0f;
    bool isBlocked = isLineBlocked(targetX, targetY, targetZ);
    if (isBlocked) {
        sead::Vector3f* at3 = sCameraMgr->getAt();
        f32 otherCameraX = at3->x;
        sead::Vector3f* at4 = sCameraMgr->getAt();
        targetX = at4->x < mPosition.x ? otherCameraX - 8.0f : otherCameraX + 8.0f;
        bool isOtherBlocked = isLineBlocked(targetX, targetY, targetZ);
        if (isOtherBlocked) mIsSideBlocked = true;
    }
    mTargetPosition.x = targetX;
    mTargetPosition.y = targetY;
    mTargetPosition.z = targetZ;
    mHasAskedWipeOut = false;
    mWipeOutTimer.mDuration = 0x23;
    mWipeOutTimer.mRate = 0.028571429f;
    mWipeOutTimer.mTime = 0;
    mRiseFrames = 0;
    mStep = cMapleStep_Rise;
}

void MapleBase::enterRecoveryFlyDown()
{
    Actor::getPlayerPosition();
    sead::Vector3f* playerPosition2 = Actor::getPlayerPosition();
    f32 x = playerPosition2->x;
    f32 y = playerPosition2->y;
    mPosition.z = playerPosition2->z;
    mPosition.x = x;
    mPosition.y = y;
    mPosition.y += 15.0f;
    sead::Vector3f* playerPosition3 = Actor::getPlayerPosition();
    f32 x2 = playerPosition3->x;
    f32 y2 = playerPosition3->y;
    mTargetPosition.z = playerPosition3->z;
    mTargetPosition.x = x2;
    mTargetPosition.y = y2;
    mTargetPosition.y += sMaplePickUpOffset.y;
    sead::Vector3f* at = sCameraMgr->getAt();
    f32 targetX = mTargetPosition.x;
    f32 offsetX = sMaplePickUpOffset.x;
    if (!(targetX > at->x)) {
        mTargetPosition.x = targetX + offsetX;
        mAngle = 0x40000000;
        if (isLineBlocked(targetX + offsetX, mTargetPosition.y, mTargetPosition.z)) {
            sead::Vector3f* playerPosition4 = Actor::getPlayerPosition();
            mTargetPosition.x = playerPosition4->x - sMaplePickUpOffset.x;
            mAngle = (s32)(s32)0xC0000000;
        }
    } else {
        mTargetPosition.x = targetX - offsetX;
        mAngle = (s32)(s32)0xC0000000;
        if (isLineBlocked(targetX - offsetX, mTargetPosition.y, mTargetPosition.z)) {
            sead::Vector3f* playerPosition5 = Actor::getPlayerPosition();
            mTargetPosition.x = playerPosition5->x + sMaplePickUpOffset.x;
            mAngle = 0x40000000;
        }
    }
    mPosition.x = mTargetPosition.x;
    mMoveAngle = mAngle;
    mStep = cMapleStep_Come;
    playAnim(cMapleAnim_Fly, 1.0f);
    playBroomAnim(0, 1.0f);
}

void MapleBase::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    f32 velocityY = mVelocity.y;
    setVelocity(mAngle, mSpeed);
    mVelocity.y = velocityY;
    mPosition.setAdd(mPosition, mVelocity);
    if (!mIsBroomOnly) {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
    }
    mBroomAnimator->update();
    mBroomAnimator->apply(mBroomModel, 0);
    updateModels(mIsBroomOnly);
    u16* menuFlags = &sMenuMgr->mFlags;
    *menuFlags |= 4;
}

MapleBase::MapleBase(ActorParam* param)
    : Actor(param)
{
    mStateMachine.mOwner = NULL;
    mStateMachine.mEnter = NULL;
    mStateMachine.mExecute = NULL;
    mStateMachine.mExit = NULL;
    mHeadCallback.mOwner = this;
    mHeadCallback.mAngle = 0;
    mBroomCallback.mOwner = this;
    mShadow = createShadow(0);
    mBroomPosition = mPosition;
    mTargetPosition = mPosition;
    mEntrancePosition = mPosition;
    mModelOffsetY = 0.0f;
    mModelOffsetYGoal = 0.0f;
    mSpeed = 0.0f;
    unk48C = 0;
    mAngleX = 0;
    mAngleXGoal = 0;
    mMoveAngle = 0;
    mTimer.mTime = 0;
    mTimer.mDuration = 0;
    mTimer.mRate = 1.0f;
    mWipeOutTimer.mTime = 0;
    mWipeOutTimer.mDuration = 0;
    mWipeOutTimer.mRate = 1.0f;
    mRiseFrames = 0;
    mHasAskedWipeOut = false;
    mNeedsWipeOut = false;
    mIsTalkDone = false;
    mIsBroomOnly = false;
    mIsSideBlocked = false;
    mIsBroomOnly = sEventMgr->isFlagOn(0x177);
    f32 kind = (f32)(u32)(u8)(u16)param->mArgs[0];
    if (kind < 0.0f) {
        kind = 0.0f;
    } else if (kind > 1.0f) {
        kind = 1.0f;
    }
    mKind = toUInt(kind);
    mModel = createModel(0, 0, 0, false, 0, 0);
    mAnimator = createAnimator(4, true);
    ModelResource* modelResources = mProfile->mModelResources[0];
    for (s32 i = 0; i < 4; i++) {
        mAnimator->loadResource_00169688(i, sObjMapleAnimNames[i], modelResources);
    }
    mAnimator->createBuffers(-1, -1, NULL);
    unk48C = 0;
    mShadow->setVisible(true);
    mCalcsOutOfRange = true;
    createBroom();
    if (mIsBroomOnly) mModel->setVisible(false);
    if (!mIsBroomOnly) {
        mAnimator->update();
        mAnimator->apply(mModel, 0);
    }
    mBroomAnimator->update();
    mBroomAnimator->apply(mBroomModel, 0);
    updateModels(mIsBroomOnly);
    mStateMachine.mStateNum = 4;
    mStateMachine.mOwner = this;
    void* p = operator new[](64);
    mStateMachine.mEnter = (StateMachine<MapleBase>::Enter*)p;
    mStateMachine.mExecute = (StateMachine<MapleBase>::Execute*)((u8*)p + mStateMachine.mStateNum * 8);
    s32 v26 = (s32)((u8*)p + -0x8);
    s32 j = 4;
    do {
        s32 v27 = v26 + 8;
        v26 += 16;
        j--;
        copy<2>((void*)v27, (void*)data_006A1EDC);
        copy<2>((void*)v26, (void*)data_006A1EDC);
    } while (j != 0);
    u8 stateNum = mStateMachine.mStateNum;
    void* p2 = operator new[](stateNum << 3);
    mStateMachine.mExit = (StateMachine<MapleBase>::Exit*)p2;
    if (stateNum > 0) {
        s32 v29 = (s32)((u8*)p2 + -0x8);
        if ((stateNum & 1) != 0) {
            s32 v30 = data_006A1EB8;
            field<s32>(v29, 0x8) = data_006A1EB4;
            v29 += 8;
            field<s32>(v29, 0x4) = v30;
        }
        s32 v31 = stateNum >> 1;
        if (v31 != 0) {
            do {
                s32 v32 = v29 + 8;
                v29 += 16;
                v31--;
                copy<2>((void*)v32, (void*)&data_006A1EB4);
                copy<2>((void*)v29, (void*)&data_006A1EB4);
            } while (v31 != 0);
        }
    }
    if (4 > 0) {
        void* p3 = operator new[](0x98, NULL, 4);
        if (p3) {
            field<s32>(p3, 0x4) = 4;
            field<s32>(p3, 0x0) = 0x24;
            __aeabi_vec_ctor_nocookie_nodtor((u8*)p3 + 0x8, (void*)&func_0010BDF0, 0x24, 4);
            p3 = (u8*)p3 + 0x8;
        }
        if (p3) {
            field<s32>(this, 0x420) = (s32)p3;
            field<s32>(this, 0x41C) = 4;
        }
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    ((u32)field<s32>(this, 0x41C) > 1 ? (sead::BufferedSafeString*)(field<s32>(this, 0x420) + 0x24) : (sead::BufferedSafeString*)field<s32>(this, 0x420))->copy("cState_RecoveryFlyDown");
    StateMachine<MapleBase>::Enter* enter = mStateMachine.mEnter;
    f32 x62 = data_006A1EA8;
    f32 x63 = data_006A1EAC;
    f32 x64 = data_006A1EB0;
    f32 x65 = (f32&)data_006A1EB4;
    f32 x66 = (f32&)data_006A1EB8;
    field<f32>(enter, 0x8) = data_006A1EA4;
    field<f32>(enter, 0xC) = x62;
    StateMachine<MapleBase>::Execute* execute = mStateMachine.mExecute;
    field<f32>(execute, 0x8) = x63;
    field<f32>(execute, 0xC) = x64;
    StateMachine<MapleBase>::Exit* exit = mStateMachine.mExit;
    field<f32>(exit, 0x8) = x65;
    field<f32>(exit, 0xC) = x66;
    ((u32)field<s32>(this, 0x41C) > 2 ? (sead::BufferedSafeString*)(field<s32>(this, 0x420) + 0x48) : (sead::BufferedSafeString*)field<s32>(this, 0x420))->copy("cState_RecoveryFlyUp");
    StateMachine<MapleBase>::Enter* enter2 = mStateMachine.mEnter;
    f32 x67 = (f32&)data_006A1EB4;
    f32 x68 = (f32&)data_006A1EB8;
    f32 x69 = data_006A1EC0;
    f32 x70 = data_006A1EC4;
    f32 x71 = data_006A1EC8;
    field<f32>(enter2, 0x10) = data_006A1EBC;
    field<f32>(enter2, 0x14) = x69;
    StateMachine<MapleBase>::Execute* execute2 = mStateMachine.mExecute;
    field<f32>(execute2, 0x10) = x70;
    field<f32>(execute2, 0x14) = x71;
    StateMachine<MapleBase>::Exit* exit2 = mStateMachine.mExit;
    field<f32>(exit2, 0x10) = x67;
    field<f32>(exit2, 0x14) = x68;
    ((u32)field<s32>(this, 0x41C) > 3 ? (sead::BufferedSafeString*)(field<s32>(this, 0x420) + 0x6C) : (sead::BufferedSafeString*)field<s32>(this, 0x420))->copy("cState_DeliveryFly");
    StateMachine<MapleBase>::Enter* enter3 = mStateMachine.mEnter;
    f32 x72 = (f32&)data_006A1EB4;
    f32 x73 = (f32&)data_006A1EB8;
    f32 x74 = data_006A1ED4;
    f32 x75 = data_006A1ED8;
    f32 x76 = data_006A1ED0;
    field<f32>(enter3, 0x18) = data_006A1ECC;
    field<f32>(enter3, 0x1C) = x76;
    StateMachine<MapleBase>::Execute* execute3 = mStateMachine.mExecute;
    field<f32>(execute3, 0x18) = x74;
    field<f32>(execute3, 0x1C) = x75;
    StateMachine<MapleBase>::Exit* exit3 = mStateMachine.mExit;
    field<f32>(exit3, 0x18) = x72;
    field<f32>(exit3, 0x1C) = x73;
    s32 headJoint = mModel->findJoint("Head");
    if (headJoint != 0xFFFF) {
        H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[headJoint];
        h3dBoneTransform->mFlags |= 16;
        mModel->mJointCallback = &mHeadCallback;
    }
    s32 waistJoint = mBroomModel->findJoint("Waist");
    if (waistJoint != 0xFFFF) {
        H3dBoneTransform* transforms = mBroomModel->mSkeletonState->mTransforms;
        transforms[waistJoint].mFlags |= 16;
        mBroomModel->mJointCallback = &mBroomCallback;
    }
    if (mKind == 1) {
        mStateMachine.change(cState_DeliveryFly);
    } else {
        mStateMachine.change(cState_RecoveryFlyDown);
    }
}

void PlayerMgr::startBroomRide(s32 mapleId)
{
    mStateMgr->startBroomRide(mapleId);
}

void PlayerMgr::startBroomTransferIn(s32 mapleId)
{
    mStateMgr->startBroomTransferIn(mapleId);
}

void PlayerMgr::startBroomLand()
{
    mStateMgr->startBroomLand();
}
