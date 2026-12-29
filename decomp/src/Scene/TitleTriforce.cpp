#include "Scene/TitleTriforceParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/EventPlayerHost.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/EventPlayerArg.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Effect/ActionSlotELink.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/TitleTriforce.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

extern s32 data_0070FA90;
extern sead::Vector3f sTitleFilterScale;
extern sead::Vector3f* data_007946BC;
extern sead::Vector3f* data_007946C0;

void TitleTriforce::executeSleep()
{

}

void TitleTriforce::load(ModelResource* resource)
{
    s32 request[39];
    s32 eventPlayerArg[9];
    ModelData* modelData = resource->findModel("TriForceOmoteUra");
    new ((void*)((s32)request + 0x60)) sead::SafeString((const char*)data_006C57E0);
    field<s32>(request, 0x70) = (s32)modelData;
    field<s32>(request, 0x74) = 0;
    field<s32>(request, 0x78) = 0;
    new ((void*)((s32)request + 0x68)) sead::SafeString((const char*)data_006C57E0);
    field<u8>(request, 0x98) = 1;
    field<u8>(request, 0x7C) = 0;
    field<s32>(request, 0x90) = 0;
    field<s32>(request, 0x94) = 0;
    field<s32>(request, 0x84) = 0;
    field<s32>(request, 0x80) = 0;
    field<s32>(request, 0x8C) = 0;
    field<s32>(request, 0x88) = 0;
    field<u8>(request, 0x99) = 0xC4;
    field<u8>(request, 0x7D) = 1;
    ActorModel* actorModel = createActorModel((ModelCreateArg*)((s32)request + 0x60));
    mModel = actorModel;
    s32 v3 = actorModel->mFlags | 0x90000;
    actorModel->mFlags = v3;
    mModel->mFlags = v3 | 1;
    LightSlot* slots = sLightMgr->mCommonTransition.mSlots[0];
    if (slots) slots = (LightSlot*)slots->mIndex;
    mModel->setLightSet((u16)(s32)slots, false, false);
    void* animator_ = operator new(0xA8);
    if (!animator_) {
        mAnimator = (Animator*)animator_;
    } else {
        new (animator_) Animator(1, "TriForce_Skl", 1);
        mAnimator = (Animator*)animator_;
    }
    mAnimator->loadResource_00169688(0, "TriForceIn", resource);
    mAnimator->createBuffers(-1, -1, mModel);
    field<s32>(request, 0x0) = 0;
    field<s32>(request, 0x4) = 3;
    field<s32>(request, 0x8) = (s32)request + 0xC;
    field<s32>(request, 0x54) = 0xA;
    field<u8>(request, 0x58) = 0;
    field<s32>(request, 0xC) = 0;
    field<s32>(request, 0x0) = 1;
    field<f32>(request, 0x10) = 0.0f;
    field<f32>(request, 0x14) = 1.0f;
    field<f32>(request, 0x18) = -1.0f;
    field<f32>(request, 0x1C) = 1.0f;
    field<s8>(request, 0x20) = -1;
    mAnimator->play((AnimRequest*)request);
    mAnimator->mTracks->mSpeed = 0.0f;
    mMaterialAnimator = new Animator(2, "TriForce_Mat", 1);
    mMaterialAnimator->loadResource(0, "TriForceIn", resource);
    mMaterialAnimator->loadResource(1, "TriForceFlash", resource);
    mMaterialAnimator->createBuffers(-1, -1, mModel);
    field<s32>(request, 0x0) = 0;
    field<s32>(request, 0x4) = 3;
    field<s32>(request, 0x8) = (s32)request + 0xC;
    field<s32>(request, 0x54) = 0xA;
    field<u8>(request, 0x58) = 0;
    field<s32>(request, 0xC) = 0;
    field<s32>(request, 0x0) = 1;
    field<f32>(request, 0x18) = -1.0f;
    field<f32>(request, 0x1C) = 1.0f;
    field<f32>(request, 0x10) = 0.0f;
    field<f32>(request, 0x14) = 1.0f;
    field<s8>(request, 0x20) = -1;
    mMaterialAnimator->play((AnimRequest*)request);
    mMaterialAnimator->mTracks->mSpeed = 0.0f;
    field<s32>(request, 0x8) = 0;
    field<s32>(request, 0xC) = 0;
    field<s32>(request, 0x10) = 32;
    field<s32>(request, 0x14) = 0;
    field<s32>(request, 0x18) = 0;
    field<s32>(request, 0x1C) = 0;
    field<s32>(request, 0x20) = 0;
    field<s32>(request, 0x24) = 0;
    field<s32>(request, 0x28) = 0;
    new (request) sead::SafeString((const char*)data_006C57E0);
    field<s32>(request, 0x30) = (s32)"World";
    field<u8>(request, 0x34) = 7;
    field<u8>(request, 0x36) = 0;
    field<s32>(request, 0x2C) = (s32)data_006F5988;
    field<u8>(request, 0x37) = 0;
    new ((void*)((s32)request + 0x3C)) sead::SafeString("Environment/BlackFilter.bch");
    field<s32>(request, 0x44) = 0;
    field<s32>(request, 0x48) = 0;
    field<u8>(request, 0x35) = 0xFF;
    field<u8>(request, 0x4C) = 1;
    field<u8>(request, 0x38) = 1;
    ModelResource* p3 = sModelResourceMgr->load((ModelLoadArg*)request);
    s32 modelNum = p3->mModels.mPtrNum;
    if (modelNum != 0) p3 = *p3->mModels.ptrs();
    new ((void*)((s32)request + 0x60)) sead::SafeString((const char*)data_006C57E0);
    if (modelNum == 0) p3 = NULL;
    field<s32>(request, 0x70) = (s32)p3;
    field<s32>(request, 0x74) = 0;
    field<s32>(request, 0x78) = 0;
    new ((void*)((s32)request + 0x68)) sead::SafeString((const char*)data_006C57E0);
    field<u8>(request, 0x98) = 1;
    field<u8>(request, 0x7C) = 0;
    field<s32>(request, 0x90) = 0;
    field<s32>(request, 0x94) = 0;
    field<s32>(request, 0x84) = 0;
    field<s32>(request, 0x80) = 0;
    field<s32>(request, 0x8C) = 0;
    field<s32>(request, 0x88) = 0;
    field<u8>(request, 0x99) = 0xC4;
    field<u8>(request, 0x7D) = 1;
    ActorModel* actorModel2 = createActorModel((ModelCreateArg*)((s32)request + 0x60));
    mFilterModel = actorModel2;
    s32 v23 = actorModel2->mFlags | 0x90000;
    actorModel2->mFlags = v23;
    mFilterModel->mFlags = v23 | 1;
    mFilterModel->setRegistered(true, -1);
    ActorModel* filterModel = mFilterModel;
    filterModel->setPriority(0x21);
    mFilterModel->setMaterialFlag400(1, 0);
    mStateMachine.change(cState_Sleep);
    updateModels();
    setUpCamera();
    mEventPlayer.mModel = mModel;
    mEventPlayer.mAnimator = mAnimator;
    mEventPlayer.unk34 = 1;
    mEventPlayer.mStateMachine = (StateMachineBase*)&mStateMachine;
    mEventPlayer.mStateNum = 4;
    new (eventPlayerArg) EventPlayerArg("ObjTitleTriforce", this);
    field<s32>(eventPlayerArg, 0x8) = (s32)((u8*)mModel + 0xB0);
    field<s32>(eventPlayerArg, 0x10) = (s32)&mModel->mScale;
    createEventPlayerFromArg((EventPlayerArg*)eventPlayerArg, NULL);
}

void TitleTriforce::executeFadeOut()
{
    if ((s32)mStateMachine.mTimer < 0xA) return;
    mStateMachine.change(cState_Sleep);
}

void TitleTriforce::executePlaying()
{
    mIsCameraStarting = false;
    mIsLogoStarting = false;
    f32* trackFrame = &mAnimator->mTracks->mFrame;
    f32 frame = *trackFrame;
    f32 prevFrame = trackFrame[1];
    f32 endFrame = trackFrame[3];
    if (!(prevFrame <= frame)) {
        if (!(endFrame <= prevFrame)) {
            if ((!(435.0f > prevFrame) || !(435.0f <= endFrame)) && !(435.0f <= frame)) return;
        } else if (!(435.0f <= frame)) {
            return;
        }
    } else if (!(prevFrame < 435.0f) || !(frame >= 435.0f)) {
        return;
    }
    mIsLogoStarting = true;
    return;
}

void TitleTriforce::enterWait()
{
    AnimRequest request;
    mModel->setRegistered(true, -1);
    request.mTrackNum = 0;
    request.mTrackNumMax = 3;
    request.mTracks = &request.mTrackBuffer[0];
    request.mTrackNum = 1;
    request.mTrackBuffer[0].mAnim = 1;
    request.mBlendFrames = 0xA;
    request.mKeepsPrevMoving = false;
    request.mTrackBuffer[0].mStartFrame = 0.0f;
    request.mTrackBuffer[0].mSpeed = 1.0f;
    request.mTrackBuffer[0].mEndFrame = -1.0f;
    request.mTrackBuffer[0].mWeight = 1.0f;
    request.mTrackBuffer[0].mLoops = -1;
    mMaterialAnimator->play(&request);
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
}

void TitleTriforce::setUpCamera()
{
    f32 x;
    mCamera.mAt = sTitleCameraAt;
    mCamera.mPosition = sTitleCameraPosition;
    mCamera.mUp.x = sead::Vector3f::ey.x;
    mCamera.mUp.y = flt((s32)data_007A9240);
    mCamera.mUp.z = flt((s32)data_007A9244);
    x = mCamera.mUp.normalize();
    mCamera.doUpdateMatrix(&mCamera.mMatrix);
    mProjection.set(0.2f, 5000.0f, sTitleCameraFovy, 1.6666666f);
    u8* rendererFlags = &sWorldRenderer->mFlags;
    *rendererFlags |= 1;
    StereoRenderCamera* cameras = sWorldRenderer->mCameras[1];
    StereoRenderCamera* stereoRenderCamera = sead::DynamicCast<StereoRenderCamera>(cameras);
    copyMatrix(&stereoRenderCamera->mLookAtCamera.mMatrix, &mCamera.mMatrix);
    stereoRenderCamera->mLookAtCamera.mPosition = mCamera.mPosition;
    stereoRenderCamera->mLookAtCamera.mAt = mCamera.mAt;
    stereoRenderCamera->mLookAtCamera.mUp = mCamera.mUp;
    stereoRenderCamera->mFlags &= ~1;
    stereoRenderCamera->mPerspectiveProjection.mIsDirty = mProjection.mIsDirty;
    stereoRenderCamera->mPerspectiveProjection.mIsDeviceDirty = mProjection.mIsDeviceDirty;
    copyMatrix(&stereoRenderCamera->mPerspectiveProjection.mMatrix, &mProjection.mMatrix);
    copyMatrix(&stereoRenderCamera->mPerspectiveProjection.mDeviceMatrix, &mProjection.mDeviceMatrix);
    stereoRenderCamera->mPerspectiveProjection.mDevicePosture = mProjection.mDevicePosture;
    stereoRenderCamera->mPerspectiveProjection.mDeviceZScale = mProjection.mDeviceZScale;
    stereoRenderCamera->mPerspectiveProjection.mDeviceZOffset = mProjection.mDeviceZOffset;
    stereoRenderCamera->mPerspectiveProjection.mNear = mProjection.mNear;
    stereoRenderCamera->mPerspectiveProjection.mFar = mProjection.mFar;
    stereoRenderCamera->mPerspectiveProjection.mAngle = mProjection.mAngle;
    stereoRenderCamera->mPerspectiveProjection.mFovySin = mProjection.mFovySin;
    stereoRenderCamera->mPerspectiveProjection.mFovyCos = mProjection.mFovyCos;
    stereoRenderCamera->mPerspectiveProjection.mFovyTan = mProjection.mFovyTan;
    stereoRenderCamera->mPerspectiveProjection.mAspect = mProjection.mAspect;
    stereoRenderCamera->mPerspectiveProjection.mOffset.x = mProjection.mOffset.x;
    stereoRenderCamera->mPerspectiveProjection.mOffset.y = mProjection.mOffset.y;
    stereoRenderCamera->mFlags &= ~2;
    stereoRenderCamera->mStereoParam.mLevelDistance = 1.6f;
    stereoRenderCamera->mStereoParam.mFactor = 0.5f;
    LightMgr* sLightMgr2 = sLightMgr;
    LightSlot* slots = sLightMgr2->mCommonTransition.mSlots[0];
    LightSlot* lightSlot = &sLightMgr2->mSlots[0];
    if (slots) slots = (LightSlot*)slots->mIndex;
    if ((u32)(s32)slots < (u32)0x33) lightSlot = &lightSlot[(s32)slots];
    lightSlot->mPosition = sTitleLightPosition;
}

void TitleTriforce::enterSleep()
{
    mModel->setRegistered(false, -1);
    mFilterAlpha = 0.0f;
}

void TitleTriforce::updateModels()
{
    f32 x;
    mMaterialAnimator->update();
    mMaterialAnimator->apply(mModel, 0);
    mAnimator->update();
    mAnimator->apply(mModel, 0);
    mModel->updateMatrix();
    StereoRenderCamera* cameras = sWorldRenderer->mCameras[1];
    StereoRenderCamera* stereoRenderCamera = sead::DynamicCast<StereoRenderCamera>(cameras);
    ActorModel* filterModel = mFilterModel;
    filterModel->mFlags |= 0x40000000;
    filterModel->mMatrix.m[0][0] = 1.0f;
    filterModel->mMatrix.m[0][1] = 0.0f;
    filterModel->mMatrix.m[0][2] = 0.0f;
    filterModel->mMatrix.m[1][0] = 0.0f;
    filterModel->mMatrix.m[1][1] = 1.0f;
    filterModel->mMatrix.m[1][2] = 0.0f;
    filterModel->mMatrix.m[2][0] = 0.0f;
    filterModel->mMatrix.m[2][1] = 0.0f;
    filterModel->mMatrix.m[2][2] = 1.0f;
    filterModel->mMatrix.m[0][3] = 0.0f;
    filterModel->mMatrix.m[1][3] = 0.0f;
    filterModel->mMatrix.m[2][3] = -1.6f;
    multiplyMatrix(&filterModel->mMatrix, &stereoRenderCamera->mInverseViewMatrix, &filterModel->mMatrix);
    if ((data_0070FA90 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070FA90) != 0) {
        sTitleFilterScale.x = 4000.0f;
        (f32&)data_007946BC = 4000.0f;
        (f32&)data_007946C0 = 1.0f;
    }
    ActorModel* filterModel2 = mFilterModel;
    filterModel2->mFlags |= 0x40000000;
    filterModel2->mScale.x = sTitleFilterScale.x;
    filterModel2->mScale.y = flt((s32)data_007946BC);
    filterModel2->mScale.z = flt((s32)data_007946C0);
    mFilterModel->updateMatrix();
    mFilterModel->setGlowFlag(true);
    f32 alpha = mFilterAlpha * 255.0f;
    s32 alphaInt = toInt(alpha);
    if ((f32)alphaInt != alpha && !(0.0f <= alpha)) alphaInt--;
    mFilterModel->setMaterialAlpha(0, 0, (u8)alphaInt);
}

void TitleTriforce::enterFadeOut()
{
    mFilterAlpha = 0.0f;
}

void TitleTriforce::enterPlaying()
{
    mModel->setRegistered(true, -1);
    mAnimator->mTracks->mSpeed = 1.0f;
    mMaterialAnimator->mTracks->mSpeed = 1.0f;
    mFilterAlpha = 1.0f;
    mFrame = 0;
}

void TitleTriforce::startWait(s32 isSkipped)
{
    if (isSkipped != 0) {
        mFilterAlpha = 0.0f;
        AnimTrack* tracks = mAnimator->mTracks;
        f32 endFrame = tracks->mEndFrame;
        if (tracks->mFrame != endFrame) {
            tracks->mFrame = endFrame;
            tracks->mIsFrameSet = true;
        }
        mAnimator->mTracks->mSpeed = 0.0f;
        xlink::UserInstanceELink* effectUser = mEventPlayer.mEffects;
        if (effectUser) effectUser->killAll();
    }
    s8 state = mStateMachine.mState;
    if (state != 2) {
        if (state != -1) {
            StateMachine<TitleTriforce>::Exit* exit = mStateMachine.mExit;
            if (field<s32>(exit, state * 8) == 0) {
                s32 exitAdjust = field<s32>(exit, state * 8 + 0x4);
                if ((exitAdjust & 1) == 0 || exitAdjust == 0) goto L30;
            }
            (mStateMachine.mOwner->*exit[state])(2);
        }
    L30:;
        EventPlayer* events = mStateMachine.mEvents;
        s32 state2 = (u8)mStateMachine.mState;
        mStateMachine.mState = 2;
        mStateMachine.mTimer = 0;
        mStateMachine.mPrevState = state2;
        if (events) {
            const char* stateName = ((u32)field<s32>(this, 0x50) > 2 ? (sead::SafeString*)(field<s32>(this, 0x54) + 0x48) : (sead::SafeString*)field<s32>(this, 0x54))->cstr();
            mStateMachine.mEvents->start(stateName);
        }
        s8 state3 = mStateMachine.mState;
        StateMachine<TitleTriforce>::Enter* enter = mStateMachine.mEnter;
        if (field<s32>(enter, state3 * 8) == 0) {
            s32 enterAdjust = field<s32>(enter, state3 * 8 + 0x4);
            if ((enterAdjust & 1) == 0 || enterAdjust == 0) return;
        }
        (mStateMachine.mOwner->*enter[state3])();
    }
}

void TitleTriforce::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    if (mStateMachine.mState >= 1) {
        s32 frame = mFrame;
        mIsCameraStarting = false;
        mFrame = frame + 1;
        if (frame - 0xFF == 0x9F) {
            mIsCameraStarting = true;
        } else if ((u32)(frame + 1) >= 0x1A0 && mFilterAlpha > 0.0f) {
            f32 filterAlpha = 1.0f - ((f32)(u32)(frame + 1) - 415.0f) * 0.033333335f;
            if (filterAlpha < 0.0f) filterAlpha = 0.0f;
            mFilterAlpha = filterAlpha;
        }
    }
    updateModels();
}

void TitleTriforce::executeWait()
{

}

TitleTriforce::TitleTriforce()
{
    f32 x;
    unk44 = 0;
    mStateMachine.mOwner = NULL;
    mModel = NULL;
    mAnimator = NULL;
    mMaterialAnimator = NULL;
    mFilterAlpha = 1.0f;
    nn::math::MTX34Copy(&mCamera.mMatrix, &sIdentityMatrix);
    mCamera.mPosition.x = 0.0f;
    mCamera.mPosition.y = 0.0f;
    mCamera.mPosition.z = 10.0f;
    mCamera.mAt.x = 0.0f;
    mCamera.mAt.y = 0.0f;
    mCamera.mAt.z = 0.0f;
    mCamera.mUp.x = 0.0f;
    mCamera.mUp.y = 1.0f;
    mCamera.mUp.z = 0.0f;
    mIsCameraStarting = false;
    mIsLogoStarting = false;
    mStateMachine.initialize(this, 4);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", &TitleTriforce::enterSleep, &TitleTriforce::executeSleep, NULL);
    mStateMachine.registerState(cState_Playing, "cState_Playing", &TitleTriforce::enterPlaying, &TitleTriforce::executePlaying, NULL);
    mStateMachine.registerState(cState_Wait, "cState_Wait", &TitleTriforce::enterWait, &TitleTriforce::executeWait, NULL);
    mStateMachine.registerState(cState_FadeOut, "cState_FadeOut", &TitleTriforce::enterFadeOut, &TitleTriforce::executeFadeOut, NULL);
}

void EventPlayerHost::createEventPlayerFromArg(EventPlayerArg* arg, Actor* actor)
{
    if (field<s32>(this, 0x24) != 0) return;
    if (!arg->mMatrix) arg->mMatrix = (sead::Matrix34f*)getMatrix();
    if (!arg->mScale) arg->mScale = getScale();
    if (!actor) {
        ((EventPlayer*)((u8*)this + 0x4))->initialize(arg, NULL);
        return;
    }
    ((EventPlayer*)((u8*)this + 0x4))->initialize(arg, actor->mSoundSourceFactory);
}
