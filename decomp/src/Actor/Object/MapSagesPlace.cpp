#include "Actor/Object/MapSagesPlace.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Npc/NpcFollower.hpp"
#include "Actor/Object/MapDungeonParts.hpp"
#include "Actor/Object/MapFixed.hpp"
#include "Actor/Object/MapLoruleCastle.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorMath.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

void MapSagesPlace::enterWait()
{

}

void MapSagesPlace::enterAppear()
{
    Animator* changeAnimator = mChangeAnimator;
    if (changeAnimator) {
        s32 i = 0;
        if (changeAnimator->mTrackNum > 0) {
            do {
                AnimTrack* tracks = changeAnimator->mTracks;
                if ((u32)changeAnimator->mTrackNum > (u32)i) tracks = &tracks[i];
                f32* track = &tracks->mFrame;
                if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                    f32 endFrame = track[3];
                    track[1] = endFrame;
                    *track = endFrame;
                } else {
                    track[1] = 0.0f;
                    *track = 0.0f;
                }
                i++;
                track[2] = 1.0f;
                track[4] = 0.0f;
                tracks->mIsFrameSet = true;
                tracks->mIsNew = true;
            } while (changeAnimator->mTrackNum > i);
        }
    }
}

void MapSagesPlace::appear()
{
    mStateMachine.change(cState_Appear);
}

void MapSagesPlace::executeHold()
{

}

void MapSagesPlace::executeWait()
{

}

MapSagesPlace::MapSagesPlace(ActorParam* param)
    : MapFixed(param, "MapActor")
{
    AnimRequest request;
    const char* animatorName;
    Animator* animator;
    mChangeAnimator = NULL;
    mStateMachine.mOwner = NULL;
    mAuroraMesh = 0;
    mModel->setCullingOff(true);
    ActorModel* model = mModel;
    model->setPriority(32);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 3;
    mStateMachine.initialize(this, 3);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MapSagesPlace::enterWait, &MapSagesPlace::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MapSagesPlace::enterAppear, &MapSagesPlace::executeAppear, NULL);
    mStateMachine.registerState(cState_Hold, "cState_Hold", &MapSagesPlace::enterHold, &MapSagesPlace::executeHold, NULL);
    ModelResource* modelResource = sModelResourceMgr->find("MapActor/SagesPlace.bch", -1);
    ActorProfile* profile = mProfile;
    void* p = operator new(0xA8);
    if (!p) {
        mChangeAnimator = (Animator*)p;
    } else {
        if (!profile) {
            animatorName = "animator";
        } else {
            animatorName = sEmptyString.cstr();
        }
        new (p) Animator(1, animatorName, 1);
        mChangeAnimator = (Animator*)p;
    }
    mChangeAnimator->loadResource(0, "VR_Change", modelResource);
    mChangeAnimator->createBuffers(-1, -1, mModel);
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNumMax = 3;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mChangeAnimator->play(&request);
    mAuroraMesh = mModel->findMesh("aurora");
    mFlags |= 2;
}

MapSagesPlace::~MapSagesPlace()
{

}

// Then the model counts as in view all the time, with all its parts.
void ActorModel::setCullingOff(bool isOff)
{
    u32 flags = mFlags;
    if (isOff != (s32)((flags & 0x1000) >> 0xC)) {
        if (!isOff) {
            mFlags = flags & ~0x1000;
        } else {
            mFlags = flags | 0x1000;
            if ((s32)((flags | 0x1000) & 0x2000000) != 0) {
                s32 cullingIndex = mCullingIndex;
                CullingMgr* sCullingMgr2 = sCullingMgr;
                for (s32 i = 0; i < 2; i++) {
                    CullingBuffer* cullingBuffer = &sCullingMgr2->mBuffers[i];
                    cullingBuffer->mParts.submit(this, cullingIndex);
                    cullingBuffer->mParts.findVisibleRuns(cullingIndex);
                }
            }
        }
    }
}

// The model, the collision and, if the model has one, the animation.
void MapFixed::createModel()
{
    s32 b1168;
    AnimRequest animRequest;
    sead::Matrix33f rotation;
    f32 x;
    CollisionModel* model5;
    f32 x56;
    s32 isSameRotation;
    s32 rotationFlags;
    CollisionModel* model6;
    f32 x69;
    s32 isSameScale;
    s32 scaleFlags;
    ModelResource* modelData;
    const char* animatorName;
    Animator* animator;
    s32 isEnabled;
    const char* p = mModelName->cstr();
    sead::FormatFixedSafeString<64> modelPath("%s/%s.bch", mFolder.cstr(), p);
    const char* p3 = mModelName->cstr();
    sead::FormatFixedSafeString<64> collisionPath("%s/%s.kcl", mFolder.cstr(), p3);
    ModelResource* modelResource = sModelResourceMgr->find(modelPath, -1);
    if (modelResource->mModels.mPtrNum == 1) {
        modelData = *modelResource->mModels.ptrs();
    } else {
        modelData = (ModelResource*)modelResource->findModel(*mModelName);
    }
    new (&animRequest.mTrackNumMax) sead::SafeString((const char*)data_006C57E0);
    animRequest.mTrackBuffer[0].mSpeed = flt((s32)modelData);
    new ((void*)animRequest.mTrackBuffer) sead::SafeString((const char*)data_006C57E0);
    field<u8>(&animRequest, 0x3C) = 1;
    animRequest.mTrackBuffer[0].mLoops = 0;
    animRequest.mTrackBuffer[0].mEndFrame = 0.0f;
    animRequest.mTrackBuffer[0].mWeight = 0.0f;
    field<u8>(&animRequest, 0x21) = 0;
    field<s32>(&animRequest, 0x38) = 0;
    animRequest.mTrackBuffer[1].mStartFrame = 0.0f;
    animRequest.mTrackBuffer[1].mWeight = 0.0f;
    animRequest.mTrackBuffer[1].mAnim = 0;
    animRequest.mTrackBuffer[1].mEndFrame = 0.0f;
    animRequest.mTrackBuffer[1].mSpeed = 0.0f;
    field<u8>(&animRequest, 0x3D) = 0xC4;
    s32 actorId = getActorId();
    if (actorId == cActorId_MapSurfaceFixed) {
        animRequest.mTrackBuffer[0].mLoops = 1;
    } else {
        s32 actorId2 = getActorId();
        if (actorId2 != cActorId_MapPartsFixed) {
            s32 actorId3 = getActorId();
            if (actorId3 != cActorId_MapSagesPlace) goto L5F;
        }
        field<u8>(&animRequest, 0x21) = 1;
    }
L5F:;
    if (modelResource->mAnims.mPtrNum > 0) animRequest.mTrackBuffer[0].mWeight = flt(bits(animRequest.mTrackBuffer[0].mWeight) | 1);
    mModelHeap.create(false);
    animRequest.mTrackBuffer[1].mAnim = (s32)mModelHeap.mHeap;
    ActorModel* actorModel = createActorModel((ModelCreateArg*)&animRequest.mTrackNumMax);
    mModel = actorModel;
    mEventPlayer.mModel = actorModel;
    switchSlitMeshes(actorModel);
    ActorModel* model = mModel;
    model->setPriority(0x24);
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x90000;
    if ((u16)mArgs[0] == 1) mEffects.switchMeshes(mModel, (u16)mArgs[1] == 1 ? 1 : 0);
    makeRotationXYZ(&rotation, mStartAngleX, mStartAngleY, mStartAngleZ);
    ActorModel* model3 = mModel;
    model3->mFlags |= 0x40000000;
    makeMatrix(&model3->mMatrix, &rotation, &mStartPosition);
    ActorModel* model4 = mModel;
    model4->mFlags |= 0x40000000;
    model4->mScale = mStartScale;
    mModel->updateMatrix();
    s32 v19 = mStartAngleX;
    s32 v20 = 0;
    if (v19 == v20) {
        v19 = mStartAngleY;
        v20 = 0;
    }
    if (v19 == v20 && mStartAngleZ == 0) {
        f32 x49 = mStartScale.x - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x49 && 1.1920929e-7f >= x49) {
            f32 x50 = mStartScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x50 && 1.1920929e-7f >= x50) {
                f32 x51 = mStartScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x51 && 1.1920929e-7f >= x51) {
                    mBody->loadKcl(collisionPath);
                    goto L1BB;
                }
            }
        }
    }
    mBody->loadModel(collisionPath);
    model5 = mBody->mModel;
    x56 = rotation.m[0][0] - model5->mRotation.m[0][0];
    if (-1.1920929e-7f <= x56 && x56 <= 1.1920929e-7f) {
        f32 x57 = rotation.m[0][1] - model5->mRotation.m[0][1];
        if (-1.1920929e-7f <= x57 && x57 <= 1.1920929e-7f) {
            f32 x58 = rotation.m[0][2] - model5->mRotation.m[0][2];
            if (-1.1920929e-7f <= x58 && x58 <= 1.1920929e-7f) {
                f32 x59 = rotation.m[1][0] - model5->mRotation.m[1][0];
                if (-1.1920929e-7f <= x59 && x59 <= 1.1920929e-7f) {
                    f32 x60 = rotation.m[1][1] - model5->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x60 && x60 <= 1.1920929e-7f) {
                        f32 x61 = rotation.m[1][2] - model5->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x61 && x61 <= 1.1920929e-7f) {
                            f32 x62 = rotation.m[2][0] - model5->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x62 && x62 <= 1.1920929e-7f) {
                                f32 x63 = rotation.m[2][1] - model5->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x63 && x63 <= 1.1920929e-7f) {
                                    f32 x64 = rotation.m[2][2] - model5->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x64 && x64 <= 1.1920929e-7f) {
                                        isSameRotation = 1;
                                        goto L13A;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSameRotation = 0;
L13A:;
    if ((isSameRotation ^ 1) != 0) {
        s32 v24 = model5->mFlags | 8;
        model5->mFlags = v24;
        if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
            model5->mRotation.m[0][0] = 1.0f;
            model5->mRotation.m[0][1] = 0.0f;
            model5->mRotation.m[0][2] = 0.0f;
            rotationFlags = v24 & ~4;
            model5->mRotation.m[1][0] = 0.0f;
            model5->mRotation.m[1][1] = 1.0f;
            model5->mRotation.m[1][2] = 0.0f;
            model5->mRotation.m[2][0] = 0.0f;
            model5->mRotation.m[2][1] = 0.0f;
            model5->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model5->mRotation, &rotation);
            rotationFlags = model5->mFlags | 4;
        }
        model5->mFlags = rotationFlags;
    }
    model6 = mBody->mModel;
    x69 = mStartScale.x - model6->mScale.x;
    if (-1.1920929e-7f <= x69 && x69 <= 1.1920929e-7f) {
        f32 x70 = mStartScale.y - model6->mScale.y;
        if (-1.1920929e-7f <= x70 && x70 <= 1.1920929e-7f) {
            f32 x71 = mStartScale.z - model6->mScale.z;
            if (-1.1920929e-7f <= x71 && x71 <= 1.1920929e-7f) {
                isSameScale = 1;
                goto L17F;
            }
        }
    }
    isSameScale = 0;
L17F:;
    if ((isSameScale ^ 1) != 0) {
        model6->mFlags |= 8;
        f32 x72 = mStartScale.x;
        f32 x73 = x72 - sead::Vector3f::ones.x;
        if (-1.1920929e-7f <= x73 && x73 <= 1.1920929e-7f) {
            f32 x74 = mStartScale.y - flt((s32)data_007A9258);
            if (-1.1920929e-7f <= x74 && x74 <= 1.1920929e-7f) {
                f32 x75 = mStartScale.z - flt((s32)data_007A925C);
                if (-1.1920929e-7f <= x75 && x75 <= 1.1920929e-7f) {
                    model6->mScale.x = sead::Vector3f::ones.x;
                    model6->mScale.y = flt((s32)data_007A9258);
                    model6->mScale.z = flt((s32)data_007A925C);
                    scaleFlags = model6->mFlags & ~2;
                    goto L1BA;
                }
            }
        }
        model6->mScale.x = x72;
        model6->mScale.y = mStartScale.y;
        model6->mScale.z = mStartScale.z;
        scaleFlags = model6->mFlags | 2;
    L1BA:;
        model6->mFlags = scaleFlags;
    }
L1BB:;
    mBody->mRoom = (u16)mRoom;
    b1168 = mId;
    mBody->setOwner(&b1168);
    mBody->setKclPosition(&mPosition);
    mBody->update();
    sCollisionMgr->addBody(mBody, 0);
    if (modelResource->mAnims.mPtrNum > 0) {
        void* p6 = operator new(0xA8);
        void* p7 = p6;
        if (p6) {
            if (!mProfile) {
                animatorName = "animator";
            } else {
                animatorName = sEmptyString.cstr();
            }
            new (p7) Animator(1, animatorName, 1);
            p6 = p7;
        }
        mAnimator = (Animator*)p6;
        ((Animator*)p6)->loadResource(0, *mModelName, modelResource);
        mAnimator->createBuffers(-1, -1, mModel);
        animRequest.mTrackNumMax = 3;
        animRequest.mTracks = &animRequest.mTrackBuffer[0];
        animRequest.mBlendFrames = 0xA;
        animRequest.mKeepsPrevMoving = false;
        animRequest.mTrackBuffer[0].mAnim = 0;
        animRequest.mTrackNum = 1;
        animRequest.mTrackBuffer[0].mStartFrame = 0.0f;
        animRequest.mTrackBuffer[0].mSpeed = 1.0f;
        animRequest.mTrackBuffer[0].mEndFrame = -1.0f;
        animRequest.mTrackBuffer[0].mWeight = 1.0f;
        animRequest.mTrackBuffer[0].mLoops = -1;
        mAnimator->play(&animRequest);
        Animator* animator7 = mAnimator;
        for (s32 i = 0; animator7->mTrackNum > i; i++) {
            AnimTrack* tracks = animator7->mTracks;
            if ((u32)animator7->mTrackNum > (u32)i) tracks = &tracks[i];
            f32* p9 = &tracks->mFrame;
            if (!(1.0f >= 0.0f) && 0.0f == 0.0f) {
                f32 p92 = p9[3];
                p9[1] = p92;
                *p9 = p92;
            } else {
                p9[1] = 0.0f;
                *p9 = 0.0f;
            }
            p9[2] = 1.0f;
            p9[4] = 0.0f;
            tracks->mIsFrameSet = true;
            tracks->mIsNew = true;
        }
        mAnimator->apply(mModel, 0);
        mModel->updateMatrix();
    }
    if (mFlagNums[0] != 0) {
        bool isOn = isFlagOn(0);
        CollisionBody* body = mBody;
        s32 v51 = isOn;
        if (v51 != 0 && isRoomActive()) {
            isEnabled = 1;
        } else {
            isEnabled = 0;
        }
        body->mIsEnabled = isEnabled;
        mModel->setVisible(v51);
        mModel->updateMatrix();
    }
}

void MapSagesPlace::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 v3 = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = v3;
    if (events) events->update(true, (f32)(u32)v3);
    MapFixed::calc();
}

MapFixed::MapFixed(ActorParam* param, const sead::SafeString& folder)
    : Actor(param)
{
    mEffects.mNum = 0;
    mEffects.mNumMax = 0xA;
    mEffects.unk8 = 0;
    if ((s32)((u8*)this + 0x418) != 0) mEffects.unk8 = (s32)((u8*)this + 0x418);
    __aeabi_vec_ctor_nocookie_nodtor((u8*)this + 0x418, (void*)&constructMapEffect, 0x1C, 0xA);
    mModel = NULL;
    mAnimator = NULL;
    mBody = new CollisionBody();
    mFolder.mStringTop = folder.mStringTop;
    mModelHeap.mHeap = NULL;
    mWaitsForTag = false;
    createModel();
    s32 linkCount = param->mLinkCount;
    if (linkCount != 0) linkCount = 1;
    mWaitsForTag = linkCount;
}
