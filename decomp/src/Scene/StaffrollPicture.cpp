#include "Scene/StaffrollPictureParts.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/EventPlayer.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Event/LMS_Color.hpp"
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
#include "Scene/StaffrollPicture.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskStaffroll.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StateMachine.hpp"
#include "System/StaticInitializersMessageProject.hpp"
#include "Types.hpp"

extern const char* sStaffrollPictureAnimNames[2];

void StaffrollPicture::setupCamera()
{
    f32 x;
    mCamera.mAt = sStaffrollPictureCameraAt;
    mCamera.mPosition = sStaffrollPictureCameraPosition;
    mCamera.mUp.x = sead::Vector3f::ey.x;
    mCamera.mUp.y = flt((s32)data_007A9240);
    mCamera.mUp.z = flt((s32)data_007A9244);
    x = mCamera.mUp.normalize();
    mCamera.doUpdateMatrix(&mCamera.mMatrix);
    mProjection.set(0.2f, 5000.0f, sStaffrollPictureFovy, 1.6666666f);
    u8* p = &sWorldRenderer->mFlags;
    *p |= 1;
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
    stereoRenderCamera->mStereoParam.mLevelDistance = 10.0f;
    stereoRenderCamera->mStereoParam.mFactor = 0.5f;
    LightMgr* sLightMgr2 = sLightMgr;
    LightSlot* slots = sLightMgr2->mCommonTransition.mSlots[0];
    LightSlot* lightSlot = &sLightMgr2->mSlots[0];
    if (slots) slots = (LightSlot*)slots->mIndex;
    if ((u32)(s32)slots < (u32)0x33) lightSlot = &lightSlot[(s32)slots];
    lightSlot->mPosition = sStaffrollPictureLightPosition;
}

void StaffrollPicture::executeFrontRoll()
{
    AnimTrack* tracks = mRollAnimator->mTracks;
    if (tracks->mIsLoop) return;
    if (!(tracks->mSpeed >= 0.0f)) {
        if (!(tracks->mFrame <= 0.0f)) return;
    } else if (tracks->mFrame != tracks->mEndFrame) {
        return;
    }
    mStateMachine.change(cState_BackWait);
}

void StaffrollPicture::executeFrontWait()
{
    mHasTurnedToBack = false;
}

void StaffrollPicture::setPictureFrame(f32 frame)
{
    AnimTrack* tracks = mChangeAnimator->mTracks;
    if (tracks->mFrame != frame) {
        tracks->mFrame = frame;
        tracks->mIsFrameSet = true;
    }
}

void StaffrollPicture::calc()
{
    (mStateMachine.mOwner->*mStateMachine.mExecute[mStateMachine.mState])();
    EventPlayer* events = mStateMachine.mEvents;
    s32 timer = (s32)mStateMachine.mTimer + 1;
    mStateMachine.mTimer = timer;
    if (events) events->update(true, (f32)(u32)timer);
    updateModels();
}

void StaffrollPicture::updateModels()
{
    f32 x;
    mRollAnimator->update();
    mRollAnimator->apply(mPictureModel, 0);
    ActorModel* pictureModel = mPictureModel;
    pictureModel->mFlags |= 0x40000000;
    pictureModel->mMatrix.m[0][3] = sStaffrollPicturePosition.x;
    pictureModel->mMatrix.m[1][3] = flt((s32)data_0078EF04);
    pictureModel->mMatrix.m[2][3] = data_0078EF08;
    ActorModel* pictureModel2 = mPictureModel;
    pictureModel2->mFlags |= 0x40000000;
    pictureModel2->mScale.x = 1.0f;
    pictureModel2->mScale.y = 1.0f;
    pictureModel2->mScale.z = 1.0f;
    mPictureModel->updateMatrix();
    ActorModel* pictureModel3 = mPictureModel;
    pictureModel3->setDrawAlpha(0, mAlpha);
    LightSlot* slots = sLightMgr->mCommonTransition.mSlots[0];
    if (slots) slots = (LightSlot*)slots->mIndex;
    mPictureModel->setLightSet((u16)(s32)slots, false, false);
    StereoRenderCamera* cameras = sWorldRenderer->mCameras[1];
    StereoRenderCamera* stereoRenderCamera = sead::DynamicCast<StereoRenderCamera>(cameras);
    ActorModel* stencilModel = mStencilModel;
    stencilModel->mFlags |= 0x40000000;
    stencilModel->mMatrix.m[0][0] = 1.0f;
    stencilModel->mMatrix.m[0][1] = 0.0f;
    stencilModel->mMatrix.m[0][2] = 0.0f;
    stencilModel->mMatrix.m[1][0] = 0.0f;
    stencilModel->mMatrix.m[1][1] = 1.0f;
    stencilModel->mMatrix.m[1][2] = 0.0f;
    stencilModel->mMatrix.m[2][0] = 0.0f;
    stencilModel->mMatrix.m[2][1] = 0.0f;
    stencilModel->mMatrix.m[2][2] = 1.0f;
    stencilModel->mMatrix.m[0][3] = 0.0f;
    stencilModel->mMatrix.m[1][3] = 0.0f;
    stencilModel->mMatrix.m[2][3] = -10.0f;
    multiplyMatrix(&stencilModel->mMatrix, &stereoRenderCamera->mInverseViewMatrix, &stencilModel->mMatrix);
    ActorModel* stencilModel2 = mStencilModel;
    stencilModel2->mFlags |= 0x40000000;
    stencilModel2->mScale.x = sStaffrollStencilScale.x;
    stencilModel2->mScale.y = flt((s32)data_0078EF10);
    stencilModel2->mScale.z = flt((s32)data_0078EF14);
    mStencilModel->updateMatrix();
}

void StaffrollPicture::enterBackRoll()
{
    mChangeAnimator->apply(mPictureModel, 0);
    if (!mIsLast) {
        AnimRequest request(0, 0xA, false);
        mRollAnimator->play(&request);
        mRollAnimator->mTracks->mSpeed = 1.0f;
    }
}

void StaffrollPicture::enterBackWait()
{
    mTimer.mDuration = 0x168;
    mTimer.mRate = 0.0027777778f;
    mTimer.mTime = 0;
}

void StaffrollPicture::enterFrontRoll()
{
    AnimRequest request(1, 0xA, false);
    mRollAnimator->play(&request);
    mRollAnimator->mTracks->mSpeed = 1.0f;
    u8* p = &sWorldRenderer->mListSkipFlags;
    *p &= ~1;
    u8* p2 = &sWorldRenderer->mFlags;
    *p2 &= ~2;
    sWorldRenderer->mIsWorldHidden = false;
    sEventMgr->setFlag(0x37E, true);
}

void StaffrollPicture::enterFrontWait()
{
    mTimer.mDuration = 0xF0;
    mTimer.mRate = 0.004166667f;
    mTimer.mTime = 0;
    mIsNextReady = false;
}

bool TaskStaffroll::turnPicture()
{
    return mPicture->turn();
}

bool StaffrollPicture::turn()
{
    if ((u8)mStateMachine.mState != cState_FrontWait || !mIsNextReady) return false;
    StateMachine<StaffrollPicture>::Exit* exit = mStateMachine.mExit;
    if (field<s32>(exit, 0x18) == 0) {
        s32 v = field<s32>(exit, 0x1C);
        if ((v & 1) == 0 || v == 0) goto L1D;
    }
    (mStateMachine.mOwner->*exit[3])(4);
L1D:;
    EventPlayer* events = mStateMachine.mEvents;
    s32 state = (u8)mStateMachine.mState;
    mStateMachine.mState = 4;
    mStateMachine.mTimer = 0;
    mStateMachine.mPrevState = state;
    if (events) {
        const char* stateName = ((u32)field<s32>(this, 0x18) > 4 ? (sead::SafeString*)(field<s32>(this, 0x1C) + 0x90) : (sead::SafeString*)field<s32>(this, 0x1C))->cstr();
        mStateMachine.mEvents->start(stateName);
    }
    s8 state2 = mStateMachine.mState;
    StateMachine<StaffrollPicture>::Enter* enter = mStateMachine.mEnter;
    if (field<s32>(enter, state2 * 8) == 0) {
        s32 v6 = field<s32>(enter, state2 * 8 + 0x4);
        if ((v6 & 1) == 0 || v6 == 0) return true;
    }
    (mStateMachine.mOwner->*enter[state2])();
    return true;
}

StaffrollPicture::StaffrollPicture()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    s32 b30a0[29];
    s32 b10a0[23];
    s32 loadArg[20];
    s32 stencilArg[15];
    f32 x;
    mStateMachine.mOwner = NULL;
    mPictureModel = NULL;
    mStencilModel = NULL;
    mChangeAnimator = NULL;
    mAlpha = 1.0f;
    mRollFrames = 1.0f;
    mTimer.mDuration = 0xFFFF;
    mTimer.mRate = 0.000015259022f;
    mTimer.mTime = 0;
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
    mHasTurnedToBack = false;
    mIsLast = false;
    new (loadArg) sead::SafeString((const char*)data_006C57E0);
    field<s32>(loadArg, 0x8) = 0;
    field<s32>(loadArg, 0xC) = 0;
    field<s32>(loadArg, 0x10) = 32;
    field<s32>(loadArg, 0x14) = 0;
    field<s32>(loadArg, 0x1C) = 0;
    field<s32>(loadArg, 0x30) = (s32)"World";
    field<s32>(loadArg, 0x20) = 0;
    field<s32>(loadArg, 0x24) = 0;
    field<u8>(loadArg, 0x34) = 7;
    field<s32>(loadArg, 0x18) = 0;
    field<s32>(loadArg, 0x28) = 0;
    field<s32>(loadArg, 0x2C) = (s32)data_006F5988;
    field<u8>(loadArg, 0x36) = 0;
    new ((void*)((s32)loadArg + 0x3C)) sead::SafeString("PlayerItem/PictureStaffRoll.bch");
    field<s32>(loadArg, 0x44) = 0;
    field<s32>(loadArg, 0x48) = 0;
    field<u8>(loadArg, 0x37) = 1;
    field<u8>(loadArg, 0x35) = 0xFF;
    field<u8>(loadArg, 0x4C) = 0;
    field<u8>(loadArg, 0x38) = 1;
    ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)loadArg);
    ModelData* modelData = modelResource->findModel("PictureStaffRoll");
    new (((ModelCreateArg*)stencilArg)) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)stencilArg)->mModelData = modelData;
    ((ModelCreateArg*)stencilArg)->mSource = NULL;
    new (&((ModelCreateArg*)stencilArg)->mName) sead::SafeString((const char*)data_006C57E0);
    ((ModelCreateArg*)stencilArg)->mSharesMaterials = true;
    ((ModelCreateArg*)stencilArg)->mSkeletonState = NULL;
    ((ModelCreateArg*)stencilArg)->mMaterialStates = NULL;
    ((ModelCreateArg*)stencilArg)->mCommandHeap = NULL;
    ((ModelCreateArg*)stencilArg)->unk2C = 0;
    ((ModelCreateArg*)stencilArg)->unk1D = 1;
    ((ModelCreateArg*)stencilArg)->mMaterialHeap = NULL;
    ((ModelCreateArg*)stencilArg)->unk28 = 0;
    ((ModelCreateArg*)stencilArg)->unk39 = 0xC4;
    ((ModelCreateArg*)stencilArg)->mModelKind = 1;
    ((ModelCreateArg*)stencilArg)->mFlags = 1;
    ActorModel* actorModel = createActorModel(((ModelCreateArg*)stencilArg));
    mPictureModel = actorModel;
    s32 v7 = actorModel->mFlags | 0x90000;
    actorModel->mFlags = v7;
    mPictureModel->mFlags = v7 | 1;
    LightSlot* slots = sLightMgr->mCommonTransition.mSlots[0];
    if (slots) slots = (LightSlot*)slots->mIndex;
    mPictureModel->setLightSet((u16)(s32)slots, false, false);
    mPictureModel->setVisible(true);
    mPictureModel->setRegistered(true, -1);
    void* changeAnimator = operator new(0xA8);
    if (!changeAnimator) {
        mChangeAnimator = (Animator*)changeAnimator;
    } else {
        new (changeAnimator) Animator(1, "PictureStaffRoll_Mat", 1);
        mChangeAnimator = (Animator*)changeAnimator;
    }
    mChangeAnimator->loadResource(0, "change", modelResource);
    mChangeAnimator->createBuffers(-1, -1, mPictureModel);
    new (b10a0) AnimRequest(0, 0xA, false);
    mChangeAnimator->play((AnimRequest*)b10a0);
    AnimTrack* tracks = mChangeAnimator->mTracks;
    if (tracks->mFrame != 6.0f) {
        tracks->mFrame = 6.0f;
        tracks->mIsFrameSet = true;
    }
    mChangeAnimator->mTracks->mSpeed = 0.0f;
    void* rollAnimator = operator new(0xA8);
    if (!rollAnimator) {
        mRollAnimator = (Animator*)rollAnimator;
    } else {
        new (rollAnimator) Animator(2, "PictureStaffRoll_Skl", 1);
        mRollAnimator = (Animator*)rollAnimator;
    }
    for (s32 i = 0; i < 2; i++) {
        mRollAnimator->loadResource_00169688(i, sStaffrollPictureAnimNames[i], modelResource);
    }
    mRollAnimator->createBuffers(-1, -1, mPictureModel);
    mRollFrames = (*mRollAnimator->mResources)->mAnimation->mFrameNum;
    new ((void*)((s32)b30a0 + 0x18)) AnimRequest(1, 0xA, false);
    mRollAnimator->play((AnimRequest*)((s32)b30a0 + 0x18));
    mRollAnimator->mTracks->mSpeed = 0.0f;
    ModelData* modelData2 = modelResource->findModel("stencil");
    new (b30a0) sead::SafeString((const char*)data_006C57E0);
    field<s32>(b30a0, 0x10) = (s32)modelData2;
    field<s32>(b30a0, 0x14) = 0;
    field<s32>(b30a0, 0x18) = 0;
    new ((void*)((s32)b30a0 + 8)) sead::SafeString((const char*)data_006C57E0);
    field<u8>(b30a0, 0x38) = 1;
    field<u8>(b30a0, 0x1C) = 0;
    field<s32>(b30a0, 0x30) = 0;
    field<s32>(b30a0, 0x34) = 0;
    field<s32>(b30a0, 0x24) = 0;
    field<s32>(b30a0, 0x20) = 0;
    field<s32>(b30a0, 0x2C) = 0;
    field<s32>(b30a0, 0x28) = 0;
    field<u8>(b30a0, 0x39) = 0xC4;
    field<u8>(b30a0, 0x1D) = 1;
    ActorModel* actorModel2 = createActorModel((ModelCreateArg*)b30a0);
    mStencilModel = actorModel2;
    s32 v28 = actorModel2->mFlags | 0x90000;
    actorModel2->mFlags = v28;
    mStencilModel->mFlags = v28 | 1;
    mStencilModel->setRegistered(true, -1);
    ActorModel* stencilModel = mStencilModel;
    stencilModel->setPriority(0xF1);
    updateModels();
    setupCamera();
    mStateMachine.initialize(this, 5);
    mStateMachine.registerState(cState_Sleep, "cState_Sleep", NULL, &StaffrollPicture::executeSleep, NULL);
    mStateMachine.registerState(cState_BackWait, "cState_BackWait", &StaffrollPicture::enterBackWait, &StaffrollPicture::executeBackWait, NULL);
    mStateMachine.registerState(cState_BackRoll, "cState_BackRoll", &StaffrollPicture::enterBackRoll, &StaffrollPicture::executeBackRoll, NULL);
    mStateMachine.registerState(cState_FrontWait, "cState_FrontWait", &StaffrollPicture::enterFrontWait, &StaffrollPicture::executeFrontWait, NULL);
    mStateMachine.registerState(cState_FrontRoll, "cState_FrontRoll", &StaffrollPicture::enterFrontRoll, &StaffrollPicture::executeFrontRoll, NULL);
    mStateMachine.change(cState_Sleep);
    u8* p4 = &sWorldRenderer->mListSkipFlags;
    *p4 |= 1;
    sWorldRenderer->mIsWorldHidden = true;
}

StaffrollPicture::~StaffrollPicture()
{
    sWorldRenderer->mIsWorldHidden = false;
}
