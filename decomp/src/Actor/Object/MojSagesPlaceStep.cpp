#include "Actor/Object/MojSagesPlaceStep.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorBase.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/ActorProfile.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Enemy/ShadowLinkSwordParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Npc/NpcBase.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Object/ObjWinder.hpp"
#include "Actor/Player/PlayerMgrHookShotPull.hpp"
#include "Collision/CollisionBody.hpp"
#include "Collision/CollisionMgrVisit.hpp"
#include "Collision/CollisionTriangle.hpp"
#include "Event/AreaEventTalkStates.hpp"
#include "Event/LMS_Color.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Math/MakeMatrixY.hpp"
#include "Math/Matrix.hpp"
#include "Math/Matrix33.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Minigame/ShadowLinkResultEventParts.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticArrays2.hpp"
#include "System/StaticInitializersMassPot.hpp"
#include "System/StaticInitializersMojWarpSages.hpp"
#include "Types.hpp"

extern s32 sSageAngles[7];

void MojSagesPlaceStep::createAnimator(Animator** out, const sead::SafeString& name)
{
    AnimRequest request;
    Animator* animator = Actor::createAnimator(1, false);
    *out = animator;
    animator->loadResource(0, name, mModelResource);
    (*out)->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mBlendFrames = 0;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    (*out)->play(&request);
    (*out)->mTracks->mSpeed = 0.0f;
    (*out)->apply(mModel, 0);
}

void MojSagesPlaceStep::executeAppear()
{
    for (s32 i = 0; i < 7; i++) {
        ActorMgr* actorMgr = sActorMgr;
        if (actorMgr) {
            Actor* actor = actorMgr->mTable.findById(mSageIds[safeIndex(i, 7)]);
            if (actor) {
                ActorModel* model = mModel;
                actor = sead::DynamicCast<NpcBase>(actor);
                s32 joint = model->findJoint(sMojSagesPlaceStepJointNames[i]);
                placeActorFacing(actor, &mPosition, &mModel->mSkeletonState->mMatrices[joint]);
            }
        }
    }
    AnimTrack* tracks = mAnimator->mTracks;
    if (!tracks->mIsLoop) {
        if (!(tracks->mSpeed >= 0.0f)) {
            if (!(tracks->mFrame <= 0.0f)) return;
        } else if (tracks->mFrame != tracks->mEndFrame) {
            return;
        }
        mTurnTimer = 0x3C;
        mStateMachine.change(cState_Wait);
    }
}

void MojSagesPlaceStep::postCalc(s32 result)
{
    updateDrawOrder();
    Actor::postCalc(result);
}

void MojSagesPlaceStep::enterWait()
{

}

f32 MojSagesPlaceStep::getAnimFrame()
{
    Animator* animator = mAnimator;
    return !animator ? 0.0f : animator->mTracks->mFrame;
}

bool MojSagesPlaceStep::isAppearEnd()
{
    return (u8)mStateMachine.mState != cState_Appear ? 1 : 0;
}

void MojSagesPlaceStep::enterAppear()
{
    mAnimator->mTracks->mSpeed = 1.0f;
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mEnergyAnimator->mTracks->mSpeed = 1.0f;
}

// The parts that are nearer to the camera than the player are drawn after the effects.
void MojSagesPlaceStep::updateDrawOrder()
{
    s32 vectors[6];
    s32 mesh;
    s32 isBehind;
    ActorModel* targetModel;
    sead::Vector3f* playerPosition = sPlayerMgr->mPlayerPosition;
    sead::Matrix34f* inverseViewMatrix = sWorldRenderer->getInverseViewMatrix();
    f32 cameraX = inverseViewMatrix->m[0][2];
    f32 cameraY = inverseViewMatrix->m[1][2];
    f32 cameraZ = inverseViewMatrix->m[2][2];
    ActorModel* model = mModel;
    model->mFlags |= 1;
    ActorModel* model2 = mModel;
    H3dSkeletonState* skeletonState = model2->mSkeletonState;
    s32 ptrNum = model2->mDrawables.mPtrNum;
    for (s32 i = 0; i < ptrNum; i++) {
        ActorModel* model3 = mModel;
        s32 meshData = field<s32>(model3->mDrawables.at(i), 0x90);
        if (field<u16>(meshData, 0x0) != mStairMaterial) {
            u16 joint = field<u16>(field<s32>(meshData, 0x10), 0x4);
            sead::Matrix34f* jointMatrix = &skeletonState->mMatrices[joint];
            f32 m4 = jointMatrix->m[1][3];
            f32 m5 = jointMatrix->m[2][3];
            field<f32>(vectors, 0x0) = jointMatrix->m[0][3];
            field<f32>(vectors, 0x4) = m4;
            field<f32>(vectors, 0x8) = m5;
            ((sead::Vector3f*)((s32)vectors + 0xC))->setSub(*(sead::Vector3f*)vectors, *playerPosition);
            s32 isNearer = !(cameraX * field<f32>(vectors, 0xC) + cameraY * field<f32>(vectors, 0x10) + cameraZ * field<f32>(vectors, 0x14) > 0.0f) ? 0 : 1;
            mModel->setRegistered(isNearer, i);
            targetModel = mModel;
            isBehind = isNearer ^ 1;
            mesh = i;
        } else {
            mesh = i;
            isBehind = 1;
            targetModel = model3;
        }
        func_004CF3AC(targetModel, isBehind, mesh);
    }
}

void MojSagesPlaceStep::calc()
{
    sead::Vector3f position;
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    if (mAnimator->mTracks->mSpeed > 0.0f) {
        position = mPosition;
        ActorModel* model = mModel;
        model->mFlags |= 0x40000000;
        makeMatrixY(&model->mMatrix, mAngle, &position);
        mModel->updateMatrix();
        mAnimator->update();
        mAnimator->apply(mModel, 0);
        mMaterialAnimator->update();
        mMaterialAnimator->apply(mModel, 0);
        Animator* animator = mAnimator;
        AnimTrack* tracks = animator->mTracks;
        if (!tracks->mIsLoop) {
            f32 frame = tracks->mFrame;
            if (!(tracks->mSpeed >= 0.0f)) {
                if (!(frame <= 0.0f)) goto L5D;
            } else if (frame != tracks->mEndFrame) {
                goto L5D;
            }
            animator->mTracks->mSpeed = 0.0f;
        }
    }
L5D:;
    mEnergyAnimator->update();
    mEnergyAnimator->apply(mModel, 0);
    for (s32 i = 0; 7 > i; i++) {
        Animator** p = &mSageAnimators[safeIndex(i, 7)];
        if ((*p)->mTracks->mSpeed > 0.0f) {
            mSageAnimators[safeIndex(i, 7)]->update();
            mSageAnimators[safeIndex(i, 7)]->apply(mModel, 0);
            f32* trackFrame = &mSageAnimators[safeIndex(i, 7)]->mTracks->mFrame;
            if (field<u8>(trackFrame, 0x14) == 0) {
                f32 currentFrame = *trackFrame;
                if (!(trackFrame[2] >= 0.0f)) {
                    if (!(currentFrame <= 0.0f)) goto L9F;
                } else if (currentFrame != trackFrame[3]) {
                    goto L9F;
                }
                mSageAnimators[safeIndex(i, 7)]->mTracks->mSpeed = 0.0f;
            }
        }
    L9F:;
    }
}

void MojSagesPlaceStep::executeWait()
{
    s32 sage;
    ActorBase* sageActor;
    if (!mHasPlacedSages) {
        mHasPlacedSages = true;
        ActorMgr* actorMgr = sActorMgr;
        if (!actorMgr) return;
        for (s32 i = 0; i < 7; i++) {
            s32 sageActorId = getSageActorId(i);
            ActorBase** found = actorMgr->findNextActor(sageActorId, actorMgr->mTable.mActors);
            if (actorMgr->mTable.mEnd != found) {
                for (;;) {
                    sageActor = *found;
                    if (sageActor) break;
                    found = actorMgr->findNextActor(sageActorId, &found[1]);
                    if (actorMgr->mTable.mEnd == found) goto L8B;
                }
                s32 joint = mModel->findJoint(sMojSagesPlaceStepJointNames[i]);
                placeActorFacing((Actor*)sageActor, &mPosition, &mModel->mSkeletonState->mMatrices[joint]);
                mSageIds[safeIndex(i, 7)] = sageActor->mId;
                bool isAppeared = ((ActorParam*)&sageActor->mParamProfile)->isAppearFlagOn();
                if (isAppeared && func_004BD1C8(sageActor) == 0) {
                    s32 actorId = ((Actor*)sageActor)->getActorId();
                    if (actorId == cActorId_NpcWoodGirl) {
                        sage = 0;
                    } else if (actorId == cActorId_NpcPriestGirl) {
                        sage = 1;
                    } else {
                        sage = actorId == cActorId_NpcSahasGirl ? 2 : (actorId == cActorId_NpcMaple ? 3 : (actorId == cActorId_NpcInpa ? 4 : (actorId == cActorId_NpcMountaineer ? 5 : 6)));
                    }
                    AnimTrack* tracks = mSageAnimators[safeIndex(sage, 7)]->mTracks;
                    f32 lastFrame = mSageAnimators[safeIndex(sage, 7)]->mTracks->mEndFrame - 1.0f;
                    if (tracks->mFrame != lastFrame) {
                        tracks->mFrame = lastFrame;
                        tracks->mIsFrameSet = true;
                    }
                    mSageAnimators[safeIndex(sage, 7)]->apply(mModel, 0);
                }
            }
        L8B:;
        }
    }
    u16 turnTimer = mTurnTimer;
    if (turnTimer != 0) {
        s32 newTimer = (turnTimer - 1) * 0x10000;
        mTurnTimer = (u32)newTimer >> 16;
        if ((s32)((u32)newTimer >> 16) == 0) {
            ActorMgr* actorMgr2 = sActorMgr;
            if (actorMgr2) {
                s32 j = 0;
                if (7 > 0) {
                    for (;;) {
                        Actor* actor = actorMgr2->mTable.findById(mSageIds[safeIndex(j, 7)]);
                        if (actor) {
                            s32 angle = sSageAngles[j];
                            actor = sead::DynamicCast<NpcBase>(actor);
                            actor->mAngle = angle;
                        }
                        do {
                            j++;
                            if (j >= 7) return;
                        } while (!actorMgr2);
                    }
                }
            }
        }
    }
}

MojSagesPlaceStep::MojSagesPlaceStep(ActorParam* param)
    : Actor(param)
{
    AnimRequest request;
    s32 createArg[15];
    sead::Matrix33f rotation;
    sead::Vector3f position;
    s32 ownerId;
    s32 isSame;
    s32 newFlags;
    sead::Heap* prevHeap;
    mModelHeap.mHeap = NULL;
    unk410.mHeap = NULL;
    mStateMachine.mOwner = NULL;
    mModelResource = NULL;
    mCollisionBody = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mEnergyAnimator = NULL;
    __aeabi_vec_ctor_nocookie_nodtor((void*)mSageIds, (void*)&constructActorHandle, 4, 7);
    mStairMaterial = 0;
    mTurnTimer = 0;
    mHasPlacedSages = false;
    mSageAnimators[0] = NULL;
    mSageAnimators[1] = NULL;
    mSageAnimators[2] = NULL;
    mSageAnimators[3] = NULL;
    mSageAnimators[4] = NULL;
    mSageAnimators[5] = NULL;
    mSageAnimators[6] = NULL;
    mModelHeap.create(false);
    unk410.create(false);
    sead::Heap* heap = mModelHeap.mHeap;
    if (!heap) {
        prevHeap = (sead::Heap*)1;
    } else {
        prevHeap = sHeapMgr->setCurrentHeap(heap);
    }
    ModelResource* modelResources = mProfile->mModelResources[0];
    mModelResource = modelResources;
    ModelResource* modelResource = modelResources->mModels.at(0);
    new (((ModelCreateArg*)createArg)) sead::SafeString((const char*)data_006C57E0);
    new (&((ModelCreateArg*)createArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)createArg)->mModelData = (ModelData*)modelResource;
    ((ModelCreateArg*)createArg)->mSource = NULL;
    ((ModelCreateArg*)createArg)->mSharesMaterials = true;
    ((ModelCreateArg*)createArg)->unk1D = 0;
    ((ModelCreateArg*)createArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)createArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)createArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)createArg)->unk2C = 0;
    ((ModelCreateArg*)createArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)createArg)->unk28 = 0;
    ((ModelCreateArg*)createArg)->unk39 = 0xC4;
    ((ModelCreateArg*)createArg)->mFlags = 1;
    ((ModelCreateArg*)createArg)->mModelKind = 1;
    ((ModelCreateArg*)createArg)->mMaterialHeap = unk410.mHeap;
    mModel = createModel(((ModelCreateArg*)createArg), true);
    sead::Heap* heap3 = prevHeap;
    if ((u32)(s32)prevHeap != (u32)1) sHeapMgr->setCurrentHeap(heap3);
    mStairMaterial = mModel->findMaterial("Mt_Stair");
    mAnimator = Actor::createAnimator(1, true);
    mAnimator->loadResource_00169688(0, "SagesPlaceStep", mModelResource);
    mAnimator->createBuffers(-1, -1, NULL);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mBlendFrames = 0;
    request.mKeepsPrevMoving = false;
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 0;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mAnimator->play(&request);
    mAnimator->mTracks->mSpeed = 0.0f;
    mAnimator->apply(mModel, 0);
    createAnimator(&mMaterialAnimator, "SagesPlaceStep");
    createAnimator(&mEnergyAnimator, "StepEnergyFlow");
    for (s32 i = 0; i < 7; i++) {
        createAnimator(&mSageAnimators[safeIndex(i, 7)], sMojSagesPlaceStepAnimNames[i]);
    }
    mModel->updateMatrix();
    mCollisionBody = new CollisionBody();
    bool v28 = isFlagOn(0);
    sead::FormatFixedSafeString<64> path(v28 ? "Actor/SagesPlaceStep_B.kcl" : "Actor/SagesPlaceStep_A.kcl");
    mCollisionBody->loadModel(path);
    makeRotationXYZ(&rotation, param->mAngleX, param->mAngleY, param->mAngleZ);
    CollisionModel* model = mCollisionBody->mModel;
    f32 x69 = rotation.m[0][0] - model->mRotation.m[0][0];
    if (-1.1920929e-7f <= x69 && x69 <= 1.1920929e-7f) {
        f32 x70 = rotation.m[0][1] - model->mRotation.m[0][1];
        if (-1.1920929e-7f <= x70 && x70 <= 1.1920929e-7f) {
            f32 x71 = rotation.m[0][2] - model->mRotation.m[0][2];
            if (-1.1920929e-7f <= x71 && x71 <= 1.1920929e-7f) {
                f32 x72 = rotation.m[1][0] - model->mRotation.m[1][0];
                if (-1.1920929e-7f <= x72 && x72 <= 1.1920929e-7f) {
                    f32 x73 = rotation.m[1][1] - model->mRotation.m[1][1];
                    if (-1.1920929e-7f <= x73 && x73 <= 1.1920929e-7f) {
                        f32 x74 = rotation.m[1][2] - model->mRotation.m[1][2];
                        if (-1.1920929e-7f <= x74 && x74 <= 1.1920929e-7f) {
                            f32 x75 = rotation.m[2][0] - model->mRotation.m[2][0];
                            if (-1.1920929e-7f <= x75 && x75 <= 1.1920929e-7f) {
                                f32 x76 = rotation.m[2][1] - model->mRotation.m[2][1];
                                if (-1.1920929e-7f <= x76 && x76 <= 1.1920929e-7f) {
                                    f32 x77 = rotation.m[2][2] - model->mRotation.m[2][2];
                                    if (-1.1920929e-7f <= x77 && x77 <= 1.1920929e-7f) {
                                        isSame = 1;
                                        goto L138;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    isSame = 0;
L138:;
    if ((isSame ^ 1) != 0) {
        s32 changedFlags = model->mFlags | 8;
        model->mFlags = changedFlags;
        if (bits(rotation.m[0][0]) == 0x3F800000 && rotation.m[0][1] == 0.0f && rotation.m[0][2] == 0.0f && rotation.m[1][0] == 0.0f && bits(rotation.m[1][1]) == 0x3F800000 && rotation.m[1][2] == 0.0f && rotation.m[2][0] == 0.0f && rotation.m[2][1] == 0.0f && bits(rotation.m[2][2]) == 0x3F800000) {
            model->mRotation.m[0][0] = 1.0f;
            model->mRotation.m[0][1] = 0.0f;
            model->mRotation.m[0][2] = 0.0f;
            newFlags = changedFlags & ~4;
            model->mRotation.m[1][0] = 0.0f;
            model->mRotation.m[1][1] = 1.0f;
            model->mRotation.m[1][2] = 0.0f;
            model->mRotation.m[2][0] = 0.0f;
            model->mRotation.m[2][1] = 0.0f;
            model->mRotation.m[2][2] = 1.0f;
        } else {
            copyMatrix(&model->mRotation, &rotation);
            newFlags = model->mFlags | 4;
        }
        model->mFlags = newFlags;
    }
    mCollisionBody->mModel->setPosition(&mPosition);
    ownerId = mId;
    mCollisionBody->setOwner(&ownerId);
    mCollisionBody->mRoom = (u16)mRoom;
    mCollisionBody->update();
    position = mPosition;
    ActorModel* model2 = mModel;
    model2->mFlags |= 0x40000000;
    makeMatrixY(&model2->mMatrix, mAngle, &position);
    mModel->updateMatrix();
    sCollisionMgr->addStaticBody(mCollisionBody, 2);
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 2;
    mStateMachine.initialize(this, 2);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &MojSagesPlaceStep::enterWait, &MojSagesPlaceStep::executeWait, NULL);
    mStateMachine.registerState(cState_Appear, "cState_Appear", &MojSagesPlaceStep::enterAppear, &MojSagesPlaceStep::executeAppear, NULL);
    mStateMachine.change(cState_Wait);
    mFlags |= 2;
}

MojSagesPlaceStep::~MojSagesPlaceStep()
{

}

s32 func_004BD1C8(ActorBase* a0)
{
    s32 v3;
    if (((ActorParam*)&a0->mParamProfile)->isAppearFlagOn() && !a0->isFlagOn(0)) {
        v3 = 1;
    } else {
        v3 = 0;
    }
    return v3;
}

s32 getSageActorId(s32 index)
{
    if ((u32)index >= 7) index = 0;
    return sSageActorIds[index];
}

void func_004CF3AC(ActorModel* a0, s32 a1, s32 a2)
{
    s32 ptrNum = a0->mDrawables.mPtrNum;
    if (a2 < 0) {
        s32 i = 0;
        if (ptrNum > 0) {
            do {
                Drawable* drawable = a0->mDrawables.at(i);
                i++;
                field<u8>(drawable, 0x9D) = a1;
            } while (a0->mDrawables.mPtrNum > i);
        }
        s32 j = 0;
        if (a0->mExtraDrawables.mPtrNum > 0) {
            do {
                void* extraDrawable = (u32)a0->mExtraDrawables.mPtrNum > (u32)j ? a0->mExtraDrawables.mPtrs[j] : NULL;
                j++;
                field<u8>(extraDrawable, 0x9D) = a1;
            } while (a0->mExtraDrawables.mPtrNum > j);
        }
    } else {
        field<u8>((u32)ptrNum > (u32)a2 ? a0->mDrawables.unsafeAt(a2) : NULL, 0x9D) = a1;
        s32 ptrNum2 = a0->mExtraDrawables.mPtrNum;
        if (ptrNum2 != 0) field<u8>((u32)ptrNum2 > (u32)a2 ? a0->mExtraDrawables.mPtrs[a2] : NULL, 0x9D) = a1;
    }
}
