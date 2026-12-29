#include "Actor/Npc/NpcMountaineer.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/BossEventCalc.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Npc/NpcMountaineerStateBase.hpp"
#include "Actor/Npc/NpcMoveKind.hpp"
#include "Actor/Npc/ThrownRockState.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Actor/Player/PlayerStateStageChange.hpp"
#include "Actor/TalkActorTypes.hpp"
#include "Camera/CameraBase.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/CameraRequest.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Event/Event.hpp"
#include "Event/LMS_Color.hpp"
#include "Field/Course.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/Shadow.hpp"
#include "Layout/InOutWidget.hpp"
#include "Library/CompareText.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Menu/FileSelectBtn.hpp"
#include "Menu/MainSystemBase.hpp"
#include "Menu/MenuMgr.hpp"
#include "Raw.hpp"
#include "Scene/StageMgr.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

bool NpcMountaineer::preCalc()
{
    bool isInStaffroll;
    if (!NpcMountaineerStateBase::preCalc()) {
        isInStaffroll = mIsInStaffroll;
        if (!isInStaffroll) return isInStaffroll;
    }
    isInStaffroll = true;
    return isInStaffroll;
}

void NpcMountaineer::executeSample()
{

}

void NpcMountaineer::updateNpc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    if (mIsInStaffroll == 1) mWalkSpeed = 0.01f;
    updateModel();
    updateExtraAnim();
}

// The rock lies between both hands, or one in each hand in the staff roll; once thrown it flies by itself.
void NpcMountaineer::updateRocks()
{
    s32 be0[48];
    sead::Vector3f* shadowScale;
    Shadow* rockShadow;
    f32 x;
    f32 y;
    f32 z;
    s32* args = (s32*)(u16)mArgs[1];
    if (!args) {
        args = &mSubModel2Joint;
        if (mIsInStaffroll == 1) {
            s32 leftHandJoint = mLeftHandJoint;
            sead::Matrix34f* leftHand = &mModel->mSkeletonState->mMatrices[leftHandJoint];
            field<s32>(be0, 0x38) = bits(leftHand->m[0][3]);
            field<s32>(be0, 0x3C) = bits(leftHand->m[1][3]);
            field<s32>(be0, 0x40) = bits(leftHand->m[2][3]);
            s32 angleX = mAngleX;
            if (angleX == 0) {
                makeMatrixY((sead::Matrix34f*)be0, mAngle, (sead::Vector3f*)((s32)be0 + 0x38));
            } else {
                makeMatrix((sead::Matrix34f*)be0, angleX, mAngle, (sead::Vector3f*)((s32)be0 + 0x38));
            }
            ActorModel* subModel = mSubModel;
            subModel->mFlags |= 0x40000000;
            subModel->mMatrix.m[0][0] = field<f32>(be0, 0x0);
            subModel->mMatrix.m[0][1] = field<f32>(be0, 0x4);
            subModel->mMatrix.m[0][2] = field<f32>(be0, 0x8);
            f32 leftOffsetX = sMountaineerLeftRockOffset.x;
            subModel->mMatrix.m[0][3] = field<f32>(be0, 0x4) * sMountaineerLeftRockOffset.y + field<f32>(be0, 0x8) * sMountaineerLeftRockOffset.z + (field<f32>(be0, 0xC) + field<f32>(be0, 0x0) * leftOffsetX);
            subModel->mMatrix.m[1][0] = field<f32>(be0, 0x10);
            subModel->mMatrix.m[1][1] = field<f32>(be0, 0x14);
            subModel->mMatrix.m[1][2] = field<f32>(be0, 0x18);
            subModel->mMatrix.m[1][3] = field<f32>(be0, 0x14) * sMountaineerLeftRockOffset.y + field<f32>(be0, 0x18) * sMountaineerLeftRockOffset.z + (field<f32>(be0, 0x1C) + field<f32>(be0, 0x10) * leftOffsetX);
            subModel->mMatrix.m[2][0] = field<f32>(be0, 0x20);
            subModel->mMatrix.m[2][1] = field<f32>(be0, 0x24);
            subModel->mMatrix.m[2][2] = field<f32>(be0, 0x28);
            subModel->mMatrix.m[2][3] = field<f32>(be0, 0x24) * sMountaineerLeftRockOffset.y + field<f32>(be0, 0x28) * sMountaineerLeftRockOffset.z + (field<f32>(be0, 0x2C) + field<f32>(be0, 0x20) * leftOffsetX);
            ActorModel* subModel2 = mSubModel;
            subModel2->mFlags |= 0x40000000;
            scaleMatrix(&subModel2->mMatrix, 0.96f, 0.96f, 0.96f);
            mSubModel->updateMatrix();
            Shadow* leftRockShadow = mLeftRockShadow;
            if (leftRockShadow) {
                leftRockShadow->setPosition((sead::Vector3f*)((s32)be0 + 0x38));
                mLeftRockShadow->setScale(&sMountaineerHandRockShadowScale);
            }
            s32 rightHandJoint = mRightHandJoint;
            sead::Matrix34f* rightHand = &mModel->mSkeletonState->mMatrices[rightHandJoint];
            field<s32>(be0, 0x38) = bits(rightHand->m[0][3]);
            field<s32>(be0, 0x3C) = bits(rightHand->m[1][3]);
            field<s32>(be0, 0x40) = bits(rightHand->m[2][3]);
            s32 angleX2 = mAngleX;
            if (angleX2 == 0) {
                makeMatrixY((sead::Matrix34f*)be0, mAngle, (sead::Vector3f*)((s32)be0 + 0x38));
            } else {
                makeMatrix((sead::Matrix34f*)be0, angleX2, mAngle, (sead::Vector3f*)((s32)be0 + 0x38));
            }
            ActorModel* subModel22 = mSubModel2;
            subModel22->mFlags |= 0x40000000;
            subModel22->mMatrix.m[0][0] = field<f32>(be0, 0x0);
            subModel22->mMatrix.m[0][1] = field<f32>(be0, 0x4);
            subModel22->mMatrix.m[0][2] = field<f32>(be0, 0x8);
            f32 rightOffsetX = sMountaineerRightRockOffset.x;
            subModel22->mMatrix.m[0][3] = field<f32>(be0, 0x4) * sMountaineerRightRockOffset.y + field<f32>(be0, 0x8) * sMountaineerRightRockOffset.z + (field<f32>(be0, 0xC) + field<f32>(be0, 0x0) * rightOffsetX);
            subModel22->mMatrix.m[1][0] = field<f32>(be0, 0x10);
            subModel22->mMatrix.m[1][1] = field<f32>(be0, 0x14);
            subModel22->mMatrix.m[1][2] = field<f32>(be0, 0x18);
            subModel22->mMatrix.m[1][3] = field<f32>(be0, 0x14) * sMountaineerRightRockOffset.y + field<f32>(be0, 0x18) * sMountaineerRightRockOffset.z + (field<f32>(be0, 0x1C) + field<f32>(be0, 0x10) * rightOffsetX);
            subModel22->mMatrix.m[2][0] = field<f32>(be0, 0x20);
            subModel22->mMatrix.m[2][1] = field<f32>(be0, 0x24);
            subModel22->mMatrix.m[2][2] = field<f32>(be0, 0x28);
            subModel22->mMatrix.m[2][3] = field<f32>(be0, 0x24) * sMountaineerRightRockOffset.y + field<f32>(be0, 0x28) * sMountaineerRightRockOffset.z + (field<f32>(be0, 0x2C) + field<f32>(be0, 0x20) * rightOffsetX);
            ActorModel* subModel23 = mSubModel2;
            subModel23->mFlags |= 0x40000000;
            scaleMatrix(&subModel23->mMatrix, 0.96f, 0.96f, 0.96f);
            mSubModel2->updateMatrix();
            args = (s32*)mRightRockShadow;
            if (!args) return;
            ((Shadow*)args)->setPosition((sead::Vector3f*)((s32)be0 + 0x38));
            shadowScale = &sMountaineerHandRockShadowScale;
            rockShadow = mRightRockShadow;
        } else {
            if (mSubModel->mIsVisible != 1) return;
            if (field<u8>(args, 0xEF) == 1) {
                mRockPosition.setAdd(mRockPosition, mRockVelocity);
                mRockVelocity.y -= 0.031f;
                y = mRockPosition.y;
                f32 rockY = 0.0f;
                if (!(rockY > y)) rockY = y;
                mRockPosition.y = rockY;
                s32 v20 = mAngleX;
                ActorModel* subModel3 = mSubModel;
                subModel3->mFlags |= 0x40000000;
                if (v20 == 0) {
                    makeMatrixY(&subModel3->mMatrix, mAngle, &mRockPosition);
                } else {
                    makeMatrix(&subModel3->mMatrix, mAngleX, mAngle, &mRockPosition);
                }
            } else {
                s32 leftHandJoint2 = mLeftHandJoint;
                nn::math::MTX34Copy((sead::Matrix34f*)((s32)be0 + 0x70), &mModel->mSkeletonState->mMatrices[leftHandJoint2]);
                field<s32>(be0, 0xB4) = field<s32>(be0, 0x7C);
                field<s32>(be0, 0xB8) = field<s32>(be0, 0x8C);
                field<s32>(be0, 0xBC) = field<s32>(be0, 0x9C);
                s32 rightHandJoint2 = mRightHandJoint;
                sead::Matrix34f* rightHand2 = &mModel->mSkeletonState->mMatrices[rightHandJoint2];
                field<s32>(be0, 0x60) = bits(rightHand2->m[0][3]);
                field<s32>(be0, 0x64) = bits(rightHand2->m[1][3]);
                field<s32>(be0, 0x68) = bits(rightHand2->m[2][3]);
                ((sead::Vector3f*)((s32)be0 + 0xA0))->setAdd(*(sead::Vector3f*)((s32)be0 + 0xB4), *(sead::Vector3f*)((s32)be0 + 0x60));
                ((sead::Vector3f*)((s32)be0 + 0xA0))->setMul(*(sead::Vector3f*)((s32)be0 + 0xA0), 0.5f);
                s32 angleX3 = mAngleX;
                if (angleX3 == 0) {
                    makeMatrixY((sead::Matrix34f*)((s32)be0 + 0x30), mAngle, (sead::Vector3f*)((s32)be0 + 0xA0));
                } else {
                    makeMatrix((sead::Matrix34f*)((s32)be0 + 0x30), angleX3, mAngle, (sead::Vector3f*)((s32)be0 + 0xA0));
                }
                f32 x79 = field<f32>(be0, 0x30);
                field<f32>(be0, 0x0) = x79;
                f32 x80 = field<f32>(be0, 0x34);
                field<f32>(be0, 0x4) = x80;
                f32 x81 = field<f32>(be0, 0x38);
                field<f32>(be0, 0x8) = x81;
                f32 y2 = sMountaineerRockOffset.y;
                z = sMountaineerRockOffset.z;
                f32 x82 = sMountaineerRockOffset.x;
                field<f32>(be0, 0xC) = x80 * y2 + x81 * z + (field<f32>(be0, 0x3C) + x79 * x82);
                f32 x83 = field<f32>(be0, 0x40);
                field<f32>(be0, 0x10) = x83;
                f32 x84 = field<f32>(be0, 0x44);
                field<f32>(be0, 0x14) = x84;
                f32 x85 = field<f32>(be0, 0x48);
                field<f32>(be0, 0x18) = x85;
                field<f32>(be0, 0x1C) = x84 * y2 + x85 * z + (field<f32>(be0, 0x4C) + x83 * x82);
                f32 x86 = field<f32>(be0, 0x50);
                field<f32>(be0, 0x20) = x86;
                f32 x87 = field<f32>(be0, 0x54);
                field<f32>(be0, 0x24) = x87;
                f32 x88 = field<f32>(be0, 0x58);
                field<f32>(be0, 0x28) = x88;
                field<f32>(be0, 0x2C) = x87 * y2 + x88 * z + (field<f32>(be0, 0x5C) + x86 * x82);
                makeRotation((sead::Matrix34f*)((s32)be0 + 0x30), sMountaineerRockAngleX, sMountaineerRockAngleY, sMountaineerRockAngleZ);
                ActorModel* subModel4 = mSubModel;
                subModel4->mFlags |= 0x40000000;
                multiplyMatrix(&subModel4->mMatrix, (sead::Matrix34f*)be0, (sead::Matrix34f*)((s32)be0 + 0x30));
            }
            ActorModel* subModel5 = mSubModel;
            subModel5->mFlags |= 0x40000000;
            scaleMatrix(&subModel5->mMatrix, 0.96f, 0.96f, 0.96f);
            mSubModel->updateMatrix();
            args = (s32*)mLeftRockShadow;
            if (!args) return;
            ActorModel* subModel6 = mSubModel;
            subModel6->mFlags |= 0x40000000;
            field<s32>(be0, 0x0) = bits(subModel6->mMatrix.m[0][3]);
            field<s32>(be0, 0x4) = bits(subModel6->mMatrix.m[1][3]);
            field<s32>(be0, 0x8) = bits(subModel6->mMatrix.m[2][3]);
            mLeftRockShadow->setPosition((sead::Vector3f*)be0);
            shadowScale = &sMountaineerRockShadowScale;
            rockShadow = mLeftRockShadow;
        }
        rockShadow->setScale(shadowScale);
    }
}

bool NpcMountaineer::updateTalkAction(s32 action)
{
    if (mKind == 0xA) return updateSageTalkAction(action);
    u8 prevAction = mAction;
    if (prevAction != action) {
        if ((u8)action == 0) {
            ActorModel* subModel = mSubModel;
            mIsSubModelHidden = false;
            if (subModel) subModel->setVisible(true);
        } else if ((u8)action == 1) {
            playAnim(4, -1);
        } else if ((u8)action == 2) {
            playAnim(8, -1);
            mIsRockThrown = false;
        }
        mAction = action;
        mActionFrames = 0;
        mActionStep = 0;
    }
    return updateAction();
}

// Goes on with the talk action: 0 takes the rock, 1 turns and lifts it, 2 throws it.
bool NpcMountaineer::updateAction()
{
    sead::Vector3f limit;
    f32 x;
    mActionFrames++;
    u8 action = mAction;
    if (action != 0) {
        if (action == 1) {
            if (chase(&mAngle, sMountaineerThrowAngle, sMountaineerTurnSpeed)) {
                playAnim(5, -1);
                return true;
            }
        } else if (action == 2) {
            if (mActionStep == 0) {
                if (isAnimEnd()) {
                    playAnim(9, -1);
                    mActionStep++;
                }
                f32* frames = &mAnimator->mTracks->mFrame;
                f32 frame = *frames;
                f32 prevFrame = frames[1];
                f32 endFrame = frames[3];
                if (!(prevFrame <= frame)) {
                    if (!(endFrame <= prevFrame)) {
                        if ((!(66.0f > prevFrame) || !(66.0f <= endFrame)) && !(66.0f <= frame)) goto L89;
                    } else if (!(66.0f <= frame)) {
                        goto L89;
                    }
                } else if (!(prevFrame < 66.0f) || !(frame >= 66.0f)) {
                    goto L89;
                }
                mIsRockThrown = true;
                mRockState = cThrownRockState_None;
                advanceRockState();
                mCameraParam.mFovy = sCameraParams[47].mFovy;
                mCameraParam.mAngleX = sCameraParams[47].mAngleX;
                mCameraParam.mAngleY = sCameraParams[47].mAngleY;
                mCameraParam.mDistance = sCameraParams[47].mDistance;
                mCameraParam.mStereoParam = sCameraParams[47].mStereoParam;
                mCameraParam.mAtOffset = sCameraParams[47].mAtOffset;
                mCameraParam.mStartFrames = sCameraParams[47].mStartFrames;
                mCameraParam.mEndFrames = sCameraParams[47].mEndFrames;
                limit.x = -1.0f;
                limit.y = 0.0f;
                limit.z = -1.0f;
                sCameraMgr->mCamera->moveTo((CameraRequest*)&mCameraRequestId, &mRockPosition, &mCameraParam, 0xA, 0, &limit);
            }
        L89:;
            if (mIsRockThrown) {
                sCameraMgr->mCamera->updateMove((CameraRequest*)&mCameraRequestId, &mRockPosition, &mCameraParam);
                s32 rockFrames = mRockFrames + 1;
                mRockFrames = rockFrames;
                ThrownRockState rockState = mRockState;
                if (rockState == cThrownRockState_Fly) {
                    if (!(mRockPosition.y <= 0.0f)) return false;
                } else {
                    if (rockState != cThrownRockState_Hide) {
                        if (rockState != cThrownRockState_Break || (u32)rockFrames <= 0x3C) return false;
                        sCameraMgr->mCamera->CameraBase::release((CameraRequest*)&mCameraRequestId, 0x1E, 0);
                        return true;
                    }
                    if (rockFrames == 0) return false;
                }
                advanceRockState();
            }
        }
        return false;
    }
    return true;
}

bool NpcMountaineer::playAnimByName(const sead::SafeString& name)
{
    AnimRequest request;
    AnimRequest textureRequest;
    bool isPlaying = NpcBase::playAnimByName(name);
    if (isPlaying) {
        if ((u16)mArgs[1] == 0) {
            s32 i = 0;
            s32 v3 = i;
            for (;;) {
                bool isSame = mAnimTable[i].mName.isEqual(name);
                if (isSame) break;
                i++;
                if (i >= 0xB) {
                    Animator* extraAnimator2 = mExtraAnimator;
                    for (s32 k = 0; extraAnimator2->mTrackNum > k; k++) {
                        AnimTrack* animTrack2 = (u32)extraAnimator2->mTrackNum > (u32)k ? &extraAnimator2->mTracks[k] : extraAnimator2->mTracks;
                        if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                            f32 endFrame2 = animTrack2->mEndFrame;
                            animTrack2->mPrevFrame = endFrame2;
                            animTrack2->mFrame = endFrame2;
                        } else {
                            animTrack2->mPrevFrame = 0.0f;
                            animTrack2->mFrame = 0.0f;
                        }
                        animTrack2->mSpeed = 1.0f;
                        animTrack2->mLoopNum = v3;
                        animTrack2->mIsFrameSet = true;
                        animTrack2->mIsNew = true;
                    }
                    updateExtraAnim();
                    Animator* extraAnimator3 = mExtraAnimator;
                    request.mTrackNum = v3;
                    request.mTrackNumMax = 3;
                    request.mTracks = &request.mTrackBuffer[0];
                    request.mBlendFrames = 0xA;
                    request.mKeepsPrevMoving = false;
                    request.mTrackBuffer[0].mAnim = -1;
                    request.mTrackNum = 1;
                    request.mTrackBuffer[0].mStartFrame = 0.0f;
                    request.mTrackBuffer[0].mSpeed = 1.0f;
                    request.mTrackBuffer[0].mEndFrame = -1.0f;
                    request.mTrackBuffer[0].mWeight = 1.0f;
                    request.mTrackBuffer[0].mLoops = -1;
                    extraAnimator3->setRequest(&request);
                    return true;
                }
            }
            s8 textureAnim = mAnimTable[i].mTextureAnim;
            textureRequest.mTracks = &textureRequest.mTrackBuffer[0];
            textureRequest.mTrackNumMax = 3;
            textureRequest.mBlendFrames = v3;
            textureRequest.mKeepsPrevMoving = v3;
            textureRequest.mTrackBuffer[0].mAnim = textureAnim;
            textureRequest.mTrackNum = 1;
            textureRequest.mTrackBuffer[0].mStartFrame = 0.0f;
            textureRequest.mTrackBuffer[0].mSpeed = 1.0f;
            textureRequest.mTrackBuffer[0].mEndFrame = -1.0f;
            textureRequest.mTrackBuffer[0].mWeight = 1.0f;
            textureRequest.mTrackBuffer[0].mLoops = -1;
            mExtraAnimator->play(&textureRequest);
            Animator* extraAnimator = mExtraAnimator;
            s32 j = 0;
            if (extraAnimator->mTrackNum > 0) {
                do {
                    AnimTrack* animTrack = (u32)extraAnimator->mTrackNum > (u32)j ? &extraAnimator->mTracks[j] : extraAnimator->mTracks;
                    if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                        f32 endFrame = animTrack->mEndFrame;
                        animTrack->mPrevFrame = endFrame;
                        animTrack->mFrame = endFrame;
                    } else {
                        animTrack->mPrevFrame = 0.0f;
                        animTrack->mFrame = 0.0f;
                    }
                    j++;
                    animTrack->mSpeed = 1.0f;
                    animTrack->mLoopNum = v3;
                    animTrack->mIsFrameSet = true;
                    animTrack->mIsNew = true;
                } while (extraAnimator->mTrackNum > j);
            }
            mExtraAnimator->apply(mModel, 0);
            isPlaying = true;
            return isPlaying;
        }
        return true;
    }
    return isPlaying;
}

void NpcMountaineer::enterSample()
{

}

void NpcMountaineer::playAnim(u8 anim, s32 blendFrames)
{
    AnimRequest request;
    NpcBase::playAnim(anim, blendFrames);
    if ((u16)mArgs[1] == 0) {
        s8 textureAnim = mAnimTable[anim].mTextureAnim;
        if (textureAnim < 0) {
            Animator* extraAnimator = mExtraAnimator;
            for (s32 i = 0; extraAnimator->mTrackNum > i; i++) {
                AnimTrack* track = extraAnimator->mTracks;
                if ((u32)extraAnimator->mTrackNum > (u32)i) track = &track[i];
                f32* frame = &track->mFrame;
                if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                    f32 endFrame = frame[3];
                    frame[1] = endFrame;
                    *frame = endFrame;
                } else {
                    frame[1] = 0.0f;
                    *frame = 0.0f;
                }
                frame[2] = 1.0f;
                frame[4] = 0.0f;
                track->mIsFrameSet = true;
                track->mIsNew = true;
            }
            updateExtraAnim();
            Animator* extraAnimator2 = mExtraAnimator;
            request.mTrackNumMax = 3;
            request.mTracks = &request.mTrackBuffer[0];
            request.mBlendFrames = 0xA;
            request.mKeepsPrevMoving = false;
            request.mTrackNum = 1;
            request.mTrackBuffer[0].mAnim = -1;
            request.mTrackBuffer[0].mStartFrame = 0.0f;
            request.mTrackBuffer[0].mSpeed = 1.0f;
            request.mTrackBuffer[0].mEndFrame = -1.0f;
            request.mTrackBuffer[0].mWeight = 1.0f;
            request.mTrackBuffer[0].mLoops = -1;
            extraAnimator2->setRequest(&request);
            return;
        }
        request.mTrackNumMax = 3;
        request.mTracks = &request.mTrackBuffer[0];
        request.mBlendFrames = 0;
        request.mKeepsPrevMoving = false;
        request.mTrackBuffer[0].mAnim = textureAnim;
        request.mTrackNum = 1;
        request.mTrackBuffer[0].mEndFrame = -1.0f;
        request.mTrackBuffer[0].mWeight = 1.0f;
        request.mTrackBuffer[0].mStartFrame = 0.0f;
        request.mTrackBuffer[0].mSpeed = 1.0f;
        request.mTrackBuffer[0].mLoops = -1;
        mExtraAnimator->play(&request);
        Animator* extraAnimator3 = mExtraAnimator;
        s32 j = 0;
        if (extraAnimator3->mTrackNum > 0) {
            do {
                AnimTrack* track2 = extraAnimator3->mTracks;
                if ((u32)extraAnimator3->mTrackNum > (u32)j) track2 = &track2[j];
                f32* frame2 = &track2->mFrame;
                if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                    f32 endFrame2 = frame2[3];
                    frame2[1] = endFrame2;
                    *frame2 = endFrame2;
                } else {
                    frame2[1] = 0.0f;
                    *frame2 = 0.0f;
                }
                j++;
                frame2[2] = 1.0f;
                frame2[4] = 0.0f;
                track2->mIsFrameSet = true;
                track2->mIsNew = true;
            } while (extraAnimator3->mTrackNum > j);
        }
    }
}

void NpcMountaineer::onEventCalc(Event* event)
{
    if (mKind == 0xA) {
        startRequestedTalk();
        return;
    }
    TalkActor::onEventCalc(event);
}

void NpcMountaineer::advanceRockState()
{
    f32 x;
    ThrownRockState rockState = mRockState;
    if ((u32)rockState < 3) {
        mRockState = (ThrownRockState)(rockState + 1);
    } else {
        mRockState = cThrownRockState_Fly;
    }
    ThrownRockState newState = mRockState;
    mRockFrames = 0;
    if (newState == cThrownRockState_Fly) {
        ActorModel* subModel = mSubModel;
        subModel->mFlags |= 0x40000000;
        mRockPosition.x = subModel->mMatrix.m[0][3];
        mRockPosition.y = subModel->mMatrix.m[1][3];
        mRockPosition.z = subModel->mMatrix.m[2][3];
        makeVector(&mRockVelocity, sMountaineerRockFlyAngle, 0.2f);
        mRockVelocity.y = 0.15f;
        sSoundMgr->playSystemSound("SE_OBJ_PL_THROW", NULL);
        return;
    }
    if (newState != cThrownRockState_Hide) {
        if (newState == cThrownRockState_Break) {
            sSoundMgr->playSystemSound("SE_Rock_BREAK", NULL);
            sCameraMgr->mCamera->shake(0);
        }
        return;
    }
    ActorModel* subModel2 = mSubModel;
    mIsSubModelHidden = true;
    if (subModel2) subModel2->setVisible(false);
    Shadow* leftRockShadow = mLeftRockShadow;
    if (leftRockShadow) leftRockShadow->setVisible(false);
    mRockVelocity.x = 0.0f;
    mRockVelocity.y = 0.0f;
    mRockVelocity.z = 0.0f;
}

void NpcMountaineer::onSpeakStart()
{
    NpcMountaineerStateBase::onSpeakStart();
    mAction = 3;
    mActionFrames = 0;
}

NpcMountaineer::NpcMountaineer(ActorParam* param)
    : NpcMountaineerStateBase(param, 0, -1, &sNpcMountaineerModelInfo)
{
    s32 string[2];
    bool isInStaffroll;
    mLeftRockShadow = NULL;
    mRightRockShadow = NULL;
    mCameraRequestId = 0;
    mCameraParam.mAngleX = 0;
    mCameraParam.mAngleY = 0;
    mLeftHandJoint = 0xFFFF;
    mRightHandJoint = 0xFFFF;
    mActionFrames = 0;
    mRockFrames = 0;
    mAction = 3;
    mActionStep = 0;
    mIsRockThrown = false;
    mRockState = cThrownRockState_Fly;
    mIsInStaffroll = false;
    mKind = (u16)mArgs[3];
    createExtraAnimator(4, &sNpcMountaineerExtraAnimNames[0], 1, 0.0f);
    if ((u16)mArgs[1] == 0) createSubModel(0, NULL, &sNpcMountaineerLeftHandJointNames[0], 1, 0);
    ActorModel* subModel = mSubModel;
    mIsSubModelHidden = true;
    if (subModel) subModel->setVisible(false);
    mLeftHandJoint = mModel->findJoint("HandL");
    mRightHandJoint = mModel->findJoint("HandR");
    field<s32>(((sead::SafeString*)string), 0x0) = (s32)data_006F5988;
    initAnim(0xB, 4, (*(sead::SafeString*)string), &sNpcMountaineerAnimTable[0]);
    setParam(&sNpcMountaineerParam);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &NpcMountaineer::enterWait, &NpcMountaineer::executeWait, NULL);
    mStateMachine.registerState(cState_Walk, "cState_Walk", &NpcMountaineer::enterWalk, &NpcMountaineer::executeWalk, NULL);
    mStateMachine.registerState(cState_Event, "cState_Event", &NpcMountaineer::enterEvent, &NpcMountaineer::executeEvent, NULL);
    mStateMachine.registerState(cState_EventEnd, "cState_EventEnd", &NpcMountaineer::enterEventEnd, &NpcMountaineer::executeEventEnd, &NpcMountaineer::exitEventEnd);
    mStateMachine.registerState(cState_Hide, "cState_Hide", &NpcMountaineer::enterHide, &NpcMountaineer::executeHide, &NpcMountaineer::exitHide);
    mStateMachine.registerState(cState_Sample, "cState_Sample", &NpcMountaineer::enterSample, &NpcMountaineer::executeSample, NULL);
    if (!sEventMgr->isFlagOn(0x37E)) {
        isInStaffroll = sEventMgr->isFlagOn(0x2DA);
        if (!isInStaffroll) goto L14C;
    }
    isInStaffroll = true;
L14C:;
    s32 args = (u16)mArgs[1];
    mIsInStaffroll = isInStaffroll;
    if (args != 0) mIsInStaffroll = false;
    if (!mIsInStaffroll && mKind == 0xA) {
        initSage();
        changeState(0, 0);
        mFirstState = 0;
    } else {
        changeState(mFirstState, 0);
        if ((u16)mArgs[1] == 0) {
            if ((u16)mArgs[0] != 0) {
                Course course = sStageMgr->mLocation.mCourse;
                if ((u32)(course - 2) <= 3 || (u32)(course - 0x16) <= 1) goto L175;
            }
            if (mIsInStaffroll != 1) goto L19F;
        L175:;
            ActorModel* subModel2 = mSubModel;
            mIsSubModelHidden = false;
            if (subModel2) subModel2->setVisible(true);
            sMenuMgr->mFlags |= 9;
            sMenuMgr->closeMainGameScene();
            sMenuMgr->showMainSystemBase();
            Shadow* leftShadow = new Shadow(this, 0);
            mLeftRockShadow = leftShadow;
            (leftShadow)->setVisible(true);
            if (mIsInStaffroll == 1) {
                createSubModel2(sNpcMountaineerRightHandJointNames[0], 1);
                Shadow* rightShadow = new Shadow(this, 0);
                mRightRockShadow = rightShadow;
                (rightShadow)->setVisible(true);
                playAnim(0xA, 0);
                mWalkSpeed = 0.01f;
            } else {
                playAnim(5, 0);
            }
        }
    }
L19F:;
    if (mKind == 0xA) setShapeRadius(mInteractShape, 2.0f);
    updateModel();
    updateExtraAnim();
    updateRocks();
}

NpcMountaineer::~NpcMountaineer()
{

}

void NpcMountaineer::postCalc(s32 result)
{
    updateRocks();
    NpcBase::postCalc(result);
}

void NpcBase::createSubModel2(const sead::SafeString& jointName, s32 modelIndex)
{
    ActorModel* subModel = createModel(0, modelIndex, 0, false, 0, 0);
    mSubModel2 = subModel;
    if ((s32)&jointName != 0) {
        if (subModel) subModel->mTiltBackRate = 0.0f;
        mSubModel2Joint = mModel->findJoint(jointName);
    }
}

// Without the animation in which it moves in.
void MenuMgr::showMainSystemBase()
{
    MainSystemBase* mainSystemBase = mMainSystemBase;
    if (!mainSystemBase) return;
    mainSystemBase->requestIn();
    mMainSystemBase->skipIn();
}

bool NpcMountaineer::updateWait(bool looksAtPlayer)
{
    if (looksAtPlayer) makePlayerLook();
    if (mMoveKind == cNpcMoveKind_Stand) {
        u8 idleAnim = mIdleAnim;
        if (idleAnim != 0xFF) {
            if (mAnim != idleAnim) {
                if (!isInView(Actor::getPlayerPosition(), (s32)(s32)0x80000000, mAngle, 3.0f, 5.5f)) {
                    u16 idleAnimTimer = mIdleAnimTimer;
                    if (idleAnimTimer != 0) {
                        mIdleAnimTimer = idleAnimTimer - 1;
                    } else {
                        if (mAnimator->mTracks->mIsLoop) mIdleAnimTimer = sPadMgr->mRandom.getU32(2);
                        playAnim(mIdleAnim, -1);
                    }
                }
            } else {
                Animator* animator = mAnimator;
                if (!animator->mTracks->mIsLoop) {
                    if (!isAnimEnd()) return true;
                } else if (animator->mTracks->mLoopNum <= mIdleAnimTimer) {
                    return true;
                }
                mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
                playAnim(mWaitAnim, -1);
            }
        }
    } else if (!isPlayerInFront()) {
        u16 waitDelay = mWaitDelay;
        if (waitDelay != 0) {
            mWaitDelay = waitDelay - 1;
        } else {
            if (!mWaitsBeforeWalk) {
                mWalkWaitTimer = 0;
            } else {
                u16 walkWaitTimer = mWalkWaitTimer;
                if (walkWaitTimer != 0) {
                    s32 timeLeft = (walkWaitTimer - 1) * 0x10000;
                    mWalkWaitTimer = (u32)timeLeft >> 16;
                    if ((s32)((u32)timeLeft >> 16) != 0) return true;
                }
            }
            if (!mRail) return true;
            changeState(1, 0);
        }
        return false;
    }
    return true;
}

void NpcMountaineer::enterWait()
{
    s32 walkWaitTime;
    mSpeed = 0.0f;
    playAnim(mWaitAnim, -1);
    if (mWaitDelay != 0) {
        walkWaitTime = 0;
    } else {
        walkWaitTime = (s32)sPadMgr->mRandom.getU32(0x96) + 0x96;
    }
    mWalkWaitTimer = walkWaitTime;
    if (mIdleAnim != 0xFF) mIdleAnimTimer = (s32)sPadMgr->mRandom.getU32(0x12C) + 0x64;
    onEnterWait();
}

void NpcMountaineer::executeWait()
{
    updateWait(true);
}
