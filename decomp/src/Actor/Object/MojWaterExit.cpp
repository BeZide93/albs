#include "Actor/Object/MojWaterExit.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimRequestTrack.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MojRaft.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/DynamicMeshBuffer.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/Matrix34.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/Thread.hpp"
#include "Types.hpp"

void MojWaterExit::executeClose()
{
    if (mFlagNums[0] == 0 || (!mIsFlagInverted && isFlagOn(0)) || (mIsFlagInverted == 1 && !isFlagOn(0))) mStateMachine.change(cState_WaitToOpen);
}

void MojWaterExit::executeToOpen()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Open);
    }
}

void MojWaterExit::executeToClose()
{
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mStateMachine.change(cState_Close);
    }
}

void MojWaterExit::enterOpen()
{
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    AnimTrack* tracks2 = mAnimator->mTracks;
    f32 endFrame2 = tracks2->mEndFrame;
    if (tracks2->mFrame != endFrame2) {
        tracks2->mFrame = endFrame2;
        tracks2->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void MojWaterExit::enterClose()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    AnimTrack* tracks2 = mAnimator->mTracks;
    if (tracks2->mFrame != 0.0f) {
        tracks2->mFrame = 0.0f;
        tracks2->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void MojWaterExit::enterToOpen()
{
    AnimTrack* tracks = mAnimator->mTracks;
    if (tracks->mFrame != 0.0f) {
        tracks->mFrame = 0.0f;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = 1.0f;
}

void MojWaterExit::executeWaitToOpen()
{
    u32 duration = mWaitTimer.mDuration;
    u32 time = mWaitTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mWaitTimer.mTime = time;
    }
    if (time < duration) return;
    mStateMachine.change(cState_ToOpen);
}

void MojWaterExit::enterToClose()
{
    AnimTrack* tracks = mAnimator->mTracks;
    f32 endFrame = tracks->mEndFrame;
    if (tracks->mFrame != endFrame) {
        tracks->mFrame = endFrame;
        tracks->mIsFrameSet = true;
    }
    mAnimator->mTracks->mSpeed = -1.0f;
}

void MojWaterExit::executeWaitToClose()
{
    u32 duration = mWaitTimer.mDuration;
    u32 time = mWaitTimer.mTime;
    if (time < duration) {
        time = (s32)time + 1;
        mWaitTimer.mTime = time;
    }
    if (time < duration) return;
    mStateMachine.change(cState_ToClose);
}

void MojWaterExit::enterWaitToOpen()
{
    s16 waitFrames = mArgs[2];
    mWaitTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mWaitTimer.mTime = 0;
}

void MojWaterExit::enterWaitToClose()
{
    s16 waitFrames = mArgs[2];
    mWaitTimer.mDuration = waitFrames;
    if (waitFrames == 0) {
        mWaitTimer.mRate = 0.0f;
    } else {
        mWaitTimer.mRate = 1.0f / (f32)(u32)waitFrames;
    }
    mWaitTimer.mTime = 0;
}

void MojWaterExit::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
}

void MojWaterExit::executeOpen()
{
    if ((u16)mArgs[3] == 0 && mFlagNums[0] != 0 && (mIsFlagInverted || !isFlagOn(0)) && (mIsFlagInverted != 1 || isFlagOn(0))) mStateMachine.change(cState_WaitToClose);
}

MojWaterExit::MojWaterExit(ActorParam* param)
    : Actor(param), mCollisionBody(new CollisionBody())
{
    s32 b10f0;
    s32 bf0[2];
    s32 be8[2];
    AnimRequest animRequest;
    f32 x;
    s32 hasSameRotation;
    s32 v24;
    s32 v27;
    s32 v28;
    mJointCallback.mOwner = this;
    mJointCallback.mJointPosition.x = 0.0f;
    mJointCallback.mJointPosition.y = 0.0f;
    mJointCallback.mJointPosition.z = 0.0f;
    mJointCallback.mJoint = -1;
    mModel = NULL;
    mAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mWaitTimer.mDuration = 0xFFFF;
    mWaitTimer.mRate = 0.000015259022f;
    mWaitTimer.mTime = 0;
    s32 args = (u16)param->mArgs[1];
    if (args != 0) args = 1;
    mIsFlagInverted = args;
    mFlags |= 2;
    mVelocity.x = 0.0f;
    mVelocity.y = 0.0f;
    mVelocity.z = 0.0f;
    sead::FixedSafeString<20> string("WaterExit");
    s32 resource = findModelResource(string.cstr());
    field<s32>(bf0, 0x4) = 0;
    field<s32>(be8, 0x0) = 0;
    mModel = createModel(1, resource, 0, true, field<s32>(bf0, 0x4), field<s32>(be8, 0x0));
    Animator* p2 = new Animator(1, sEmptyString, 1);
    mAnimator = p2;
    (p2)->loadResource_00169688(0, sMojWaterExitAnimNames[0], mProfile->mModelResources[resource]);
    mAnimator->createBuffers(-1, -1, NULL);
    animRequest.mTracks = &animRequest.mTrackBuffer[0];
    animRequest.mTrackNumMax = 3;
    animRequest.mKeepsPrevMoving = false;
    animRequest.mTrackNum = 1;
    animRequest.mTrackBuffer[0].mAnim = 0;
    animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[0].mSpeed = 1.0f;
    animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
    animRequest.mTrackBuffer[0].mWeight = 1.0f;
    animRequest.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&animRequest);
    if (mCollisionBody) {
        if ((u16)param->mArgs[0] == 0) {
            animRequest.mTrackNumMax = (s32)animRequest.mTrackBuffer;
            animRequest.mTracks = (AnimRequestTrack*)64;
            field<u8>(&animRequest, 0x4B) = 0;
            animRequest.mTrackNum = (s32)data_006F6FE8;
            field<u8>(&animRequest, 0xC) = 0;
            ((sead::BufferedSafeString*)&animRequest)->formatV("Actor/WaterExit_body.kcl", args_at((s32)bf0 + 4));
            mCollisionBody->loadModel(*(sead::SafeString*)&animRequest);
        } else {
            field<s32>(bf0, 0x4) = (s32)"Actor/WaterExit_head.kcl";
            animRequest.mTrackNumMax = (s32)animRequest.mTrackBuffer;
            animRequest.mTracks = (AnimRequestTrack*)64;
            field<u8>(&animRequest, 0x4B) = 0;
            animRequest.mTrackNum = (s32)data_006F6FE8;
            const char* p3 = (const char*)field<s32>(bf0, 0x4);
            field<u8>(&animRequest, 0xC) = 0;
            ((sead::BufferedSafeString*)&animRequest)->formatV(p3, args_at(be8));
            mCollisionBody->loadModel(*(sead::SafeString*)&animRequest);
        }
        makeRotationXYZ((sead::Matrix33f*)&animRequest, param->mAngleX, param->mAngleY, param->mAngleZ);
        CollisionModel* model = mCollisionBody->mModel;
        f32 x49 = flt(animRequest.mTrackNum) - model->mRotation.m[0][0];
        if (-1.1920929e-7f <= x49 && x49 <= 1.1920929e-7f) {
            f32 x50 = flt(animRequest.mTrackNumMax) - model->mRotation.m[0][1];
            if (-1.1920929e-7f <= x50 && x50 <= 1.1920929e-7f) {
                f32 x51 = flt((s32)animRequest.mTracks) - model->mRotation.m[0][2];
                if (-1.1920929e-7f <= x51 && x51 <= 1.1920929e-7f) {
                    f32 x52 = flt(animRequest.mTrackBuffer[0].mAnim) - model->mRotation.m[1][0];
                    if (-1.1920929e-7f <= x52 && x52 <= 1.1920929e-7f) {
                        f32 x53 = animRequest.mTrackBuffer[0].mStartFrame - model->mRotation.m[1][1];
                        if (-1.1920929e-7f <= x53 && x53 <= 1.1920929e-7f) {
                            f32 x54 = animRequest.mTrackBuffer[0].mSpeed - model->mRotation.m[1][2];
                            if (-1.1920929e-7f <= x54 && x54 <= 1.1920929e-7f) {
                                f32 x55 = animRequest.mTrackBuffer[0].mEndFrame - model->mRotation.m[2][0];
                                if (-1.1920929e-7f <= x55 && x55 <= 1.1920929e-7f) {
                                    f32 x56 = animRequest.mTrackBuffer[0].mWeight - model->mRotation.m[2][1];
                                    if (-1.1920929e-7f <= x56 && x56 <= 1.1920929e-7f) {
                                        f32 x57 = field<f32>(&animRequest, 0x20) - model->mRotation.m[2][2];
                                        if (-1.1920929e-7f <= x57 && x57 <= 1.1920929e-7f) {
                                            hasSameRotation = 1;
                                            goto L135;
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        hasSameRotation = 0;
    L135:;
        if ((hasSameRotation ^ 1) != 0) {
            s32 v23 = model->mFlags | 8;
            model->mFlags = v23;
            if (animRequest.mTrackNum == 0x3F800000 && flt(animRequest.mTrackNumMax) == 0.0f && flt((s32)animRequest.mTracks) == 0.0f && flt(animRequest.mTrackBuffer[0].mAnim) == 0.0f && bits(animRequest.mTrackBuffer[0].mStartFrame) == 0x3F800000 && animRequest.mTrackBuffer[0].mSpeed == 0.0f && animRequest.mTrackBuffer[0].mEndFrame == 0.0f && animRequest.mTrackBuffer[0].mWeight == 0.0f && field<s32>(&animRequest, 0x20) == 0x3F800000) {
                model->mRotation.m[0][0] = 1.0f;
                model->mRotation.m[0][1] = 0.0f;
                model->mRotation.m[0][2] = 0.0f;
                v24 = v23 & ~4;
                model->mRotation.m[1][0] = 0.0f;
                model->mRotation.m[1][1] = 1.0f;
                model->mRotation.m[1][2] = 0.0f;
                model->mRotation.m[2][0] = 0.0f;
                model->mRotation.m[2][1] = 0.0f;
                model->mRotation.m[2][2] = 1.0f;
            } else {
                copyMatrix(&model->mRotation, (sead::Matrix33f*)&animRequest);
                v24 = model->mFlags | 4;
            }
            model->mFlags = v24;
        }
        mCollisionBody->mModel->setPosition(&mPosition);
        CollisionModel* model2 = mCollisionBody->mModel;
        f32 x62 = param->mScale.x - model2->mScale.x;
        if (-1.1920929e-7f <= x62 && x62 <= 1.1920929e-7f) {
            f32 x63 = param->mScale.y - model2->mScale.y;
            if (-1.1920929e-7f <= x63 && x63 <= 1.1920929e-7f) {
                f32 x64 = param->mScale.z - model2->mScale.z;
                if (-1.1920929e-7f <= x64 && x64 <= 1.1920929e-7f) {
                    v27 = 1;
                    goto L17F;
                }
            }
        }
        v27 = 0;
    L17F:;
        if ((v27 ^ 1) != 0) {
            model2->mFlags |= 8;
            f32 x65 = param->mScale.x;
            f32 x66 = x65 - sead::Vector3f::ones.x;
            if (-1.1920929e-7f <= x66 && x66 <= 1.1920929e-7f) {
                f32 x67 = param->mScale.y - flt((s32)data_007A9258);
                if (-1.1920929e-7f <= x67 && x67 <= 1.1920929e-7f) {
                    f32 x68 = param->mScale.z - flt((s32)data_007A925C);
                    if (-1.1920929e-7f <= x68 && x68 <= 1.1920929e-7f) {
                        model2->mScale.x = sead::Vector3f::ones.x;
                        model2->mScale.y = flt((s32)data_007A9258);
                        model2->mScale.z = flt((s32)data_007A925C);
                        v28 = model2->mFlags & ~2;
                        goto L1CD;
                    }
                }
            }
            model2->mScale.x = x65;
            model2->mScale.y = param->mScale.y;
            model2->mScale.z = param->mScale.z;
            v28 = model2->mFlags | 2;
        L1CD:;
            model2->mFlags = v28;
        }
        b10f0 = mId;
        mCollisionBody->setOwner(&b10f0);
        mCollisionBody->mRoom = -1;
        mCollisionBody->update();
        sCollisionMgr->addStaticBody(mCollisionBody, 2);
    }
    if (mModel) {
        s32 v35 = mModel->findJoint("WaterExit_1");
        if (v35 != 0xFFFF) {
            mJointCallback.mJoint = v35;
            H3dBoneTransform* h3dBoneTransform = &mModel->mSkeletonState->mTransforms[v35];
            h3dBoneTransform->mFlags |= 16;
            mModel->mJointCallback = &mJointCallback;
        }
        if ((u16)param->mArgs[0] != 0) {
            s32 v37 = mModel->findMesh("body");
            mModel->setMeshVisible(false, v37);
        }
    }
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 6;
    mStateMachine.initialize(this, 6);
    mStateMachine.registerState(cState_Close, "cState_Close", &MojWaterExit::enterClose, &MojWaterExit::executeClose, NULL);
    mStateMachine.registerState(cState_WaitToOpen, "cState_WaitToOpen", &MojWaterExit::enterWaitToOpen, &MojWaterExit::executeWaitToOpen, NULL);
    mStateMachine.registerState(cState_ToOpen, "cState_ToOpen", &MojWaterExit::enterToOpen, &MojWaterExit::executeToOpen, NULL);
    mStateMachine.registerState(cState_Open, "cState_Open", &MojWaterExit::enterOpen, &MojWaterExit::executeOpen, NULL);
    mStateMachine.registerState(cState_WaitToClose, "cState_WaitToClose", &MojWaterExit::enterWaitToClose, &MojWaterExit::executeWaitToClose, NULL);
    mStateMachine.registerState(cState_ToClose, "cState_ToClose", &MojWaterExit::enterToClose, &MojWaterExit::executeToClose, NULL);
    if ((u16)param->mArgs[3] == 0 && mFlagNums[0] != 0 && !isFlagOn(0)) {
        mStateMachine.change(cState_Close);
    } else {
        mStateMachine.change(cState_Open);
    }
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    makeRotation(&model3->mMatrix, 0, mAngle, 0);
    ActorModel* model4 = mModel;
    model4->mFlags |= 0x40000000;
    model4->mMatrix.m[0][3] = mPosition.x;
    model4->mMatrix.m[1][3] = mPosition.y;
    model4->mMatrix.m[2][3] = mPosition.z;
    mModel->updateMatrix();
}

MojWaterExit::~MojWaterExit()
{

}

s32 MojWaterExit::findModelResource(const sead::SafeString& name)
{
    return mProfile->findModelResource(name);
}
