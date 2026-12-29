#include "Gfx/GlassFilter.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/Boss/EnemyKnuckleMasterParts.hpp"
#include "Actor/Object/MapSagesPlace.hpp"
#include "Actor/Object/MassRock.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Camera/CameraMgr.hpp"
#include "Camera/MainCamera.hpp"
#include "Camera/PlayerCameraLookAroundRate.hpp"
#include "Collision/CollisionMgrAddCollider.hpp"
#include "Event/LMS_Color.hpp"
#include "Event/RoomChangeEvent.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ConstantColor.hpp"
#include "Gfx/ConstantColorHook.hpp"
#include "Gfx/CreateActorModel.hpp"
#include "Gfx/DirectProjection.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/NameTree.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/ExpHeap.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Library/CompareText.hpp"
#include "Math/FloatFunctions.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "Scene/SceneKind.hpp"
#include "Scene/SceneMgr.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Scene/TaskStage.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersDspInterface.hpp"
#include "System/TaskRoot.hpp"
#include "Types.hpp"

void func_0038793C();
extern s32 data_0069C6F0;
extern s32 data_0069C6F4;

void GlassFilter::load(const sead::SafeString& name, sead::Heap* heap)
{
    s32 argument[20];
    sead::Heap* previousHeap;
    sead::Heap* oldHeap = mHeap;
    mIsEnabled = false;
    if (oldHeap) {
        oldHeap->destroy();
        mResource = NULL;
        mModel = NULL;
        mAnimator = NULL;
        mHeap = NULL;
    }
    field<s32>(argument, 0x0) = 0;
    sead::ExpHeap* newHeap = sead::ExpHeap::tryCreate(0, sead::SafeString("Filter"), heap, 1, field<s32>(argument, 0x0));
    mHeap = newHeap;
    if (!newHeap) {
        previousHeap = (sead::Heap*)1;
    } else {
        previousHeap = sHeapMgr->setCurrentHeap(newHeap);
    }
    new (argument) sead::SafeString((const char*)data_006C57E0);
    field<s32>(argument, 0x8) = 0;
    field<s32>(argument, 0xC) = 0;
    field<s32>(argument, 0x10) = 32;
    field<s32>(argument, 0x14) = 0;
    field<s32>(argument, 0x1C) = 0;
    field<s32>(argument, 0x30) = (s32)"World";
    field<s32>(argument, 0x20) = 0;
    field<u8>(argument, 0x34) = 7;
    field<u8>(argument, 0x35) = 4;
    field<s32>(argument, 0x18) = 0;
    field<s32>(argument, 0x24) = 0;
    field<s32>(argument, 0x28) = 0;
    field<u8>(argument, 0x36) = 0;
    field<s32>(argument, 0x2C) = (s32)data_006F5988;
    field<u8>(argument, 0x37) = 0;
    field<u8>(argument, 0x38) = 0;
    field<s32>(argument, 0x3C) = (s32)data_006F5988;
    field<s32>(argument, 0x40) = (s32)name.mStringTop;
    field<s32>(argument, 0x44) = (s32)mHeap;
    field<s32>(argument, 0x48) = 0;
    field<u8>(argument, 0x4C) = 0;
    field<u8>(argument, 0x35) = 0xFF;
    field<u8>(argument, 0x37) = 1;
    field<u8>(argument, 0x38) = 1;
    ModelResource* modelResource = sModelResourceMgr->load((ModelLoadArg*)argument);
    mResource = modelResource;
    ModelResource* model = modelResource->mModels.at(0);
    new (argument) sead::SafeString((const char*)data_006C57E0);
    field<s32>(argument, 0x10) = (s32)model;
    field<s32>(argument, 0x14) = 0;
    field<s32>(argument, 0x18) = 0;
    new ((void*)((s32)argument + 8)) sead::SafeString((const char*)data_006C57E0);
    field<u8>(argument, 0x38) = 1;
    field<s32>(argument, 0x30) = 0;
    field<s32>(argument, 0x24) = 0;
    field<s32>(argument, 0x34) = 0;
    field<u8>(argument, 0x1D) = 1;
    field<u8>(argument, 0x39) = 0xF0;
    field<s32>(argument, 0x20) = 0;
    field<s32>(argument, 0x2C) = 0;
    field<s32>(argument, 0x28) = 0;
    field<u8>(argument, 0x1C) = 1;
    ActorModel* actorModel = createActorModel((ModelCreateArg*)argument);
    mModel = actorModel;
    s32 v7 = actorModel->mFlags | 1;
    actorModel->mFlags = v7;
    mModel->mFlags = v7 | 0x90000;
    attachMaterialHook(mModel, 0, (MaterialHook*)mColorHook);
    mModel->mTiltBackRate = 0.0f;
    mModel->setVisible(false);
    u32* constantColor = mModel->getConstantColor(0, 0);
    u32 constantColor3 = *constantColor;
    field<s32>(this, 0x10) = constantColor3;
    field<s32>(this, 0x14) = constantColor3;
    ConstantColorHook* colorHook = mColorHook;
    colorHook->mColors[0].mIsUsed = true;
    field<s32>(colorHook, 0x39) = constantColor3 & 0xFFFFFF | 0;
    bool v12 = name.isEqual("Environment/PEMorningFog.bch");
    mGrowsWithDepth = v12 ? 1 : 0;
    mIsScrolling = false;
    ModelResource* resource = mResource;
    s32 metaData = field<s32>((resource->mModels.at(0))->mListNode.mNext, 0x94);
    if (metaData != 0 && ((NameTree*)(metaData + 4))->find("$scroll", 7) != 0xFFFF) {
        mIsScrolling = true;
        s32 num = mModel->mMaterialStates->mNum;
        s32 i = 0;
        if (num > 0) {
            do {
                s32 stateIndex = i * 0x11;
                i++;
                s32 state = (s32)((u8*)mModel->mMaterialStates->mStates + stateIndex * 20);
                field<u16>(state, 0x0) |= 0x3000;
            } while (num > i);
        }
    }
    s32 ptrNum = mResource->mAnims.mPtrNum;
    if (ptrNum > 0) {
        Animator* newAnimator = new Animator(ptrNum, name, 1);
        s32 animIndex = 0;
        mAnimator = newAnimator;
        do {
            ModelResource* resource2 = mResource;
            mAnimator->setResource(animIndex, (u32)resource2->mAnims.mPtrNum > (u32)animIndex ? (AnimData*)resource2->mAnims.mPtrs[animIndex] : NULL);
            animIndex++;
        } while (animIndex < ptrNum);
        mAnimator->createBuffers(-1, -1, mModel);
    }
    mFrameNum = 0;
    mRate = 0.0f;
    mFrame = 0;
    mIsVisible = false;
    sead::Heap* ownHeap = mHeap;
    ownHeap->adjust();
    sead::Heap* restoredHeap = previousHeap;
    if ((u32)(s32)previousHeap != (u32)1) sHeapMgr->setCurrentHeap(restoredHeap);
}

// The model fills the view at the distance where both eyes see the same.
void placeBeforeCamera(ActorModel* model, f32 distanceRate)
{
    StereoRenderCamera* camera = sWorldRenderer->getCamera();
    f32 distance = camera->mStereoParam.mLevelDistance * distanceRate;
    sead::DirectProjection* projection = (s32)(camera->mFlags & 2) != 0 ? &camera->mDirectProjection : (sead::DirectProjection*)&camera->mPerspectiveProjection;
    f32 near = projection->mDirectMatrix.m[0][0];
    f32 angle = projection->mDirectMatrix.m[0][2] * 1.02f;
    if (near > distance) distance = near + 0.1f;
    f32 halfTangent = tanF(angle);
    s32 flags = model->mFlags | 0x40000000;
    f32 scale = projection->mDirectMatrix.m[1][2] * (halfTangent * distance * 10.0f);
    model->mScale.x = scale;
    model->mScale.y = scale;
    model->mScale.z = scale;
    model->mFlags = flags;
    model->mMatrix.m[0][0] = 1.0f;
    model->mMatrix.m[0][1] = 0.0f;
    model->mMatrix.m[0][2] = 0.0f;
    model->mMatrix.m[1][0] = 0.0f;
    model->mMatrix.m[1][1] = 1.0f;
    model->mMatrix.m[1][2] = 0.0f;
    model->mMatrix.m[2][0] = 0.0f;
    model->mMatrix.m[2][1] = 0.0f;
    model->mMatrix.m[2][2] = 1.0f;
    model->mMatrix.m[0][3] = 0.0f;
    model->mMatrix.m[1][3] = 0.0f;
    model->mMatrix.m[2][3] = -distance;
    multiplyMatrix(&model->mMatrix, &camera->mInverseViewMatrix, &model->mMatrix);
}

void GlassFilter::calc()
{
    sead::Vector3f position;
    sead::Vector3f moved;
    sead::Vector3f scale;
    s32 isBlending;
    ActorModel* model;
    s32 pass;
    s32 isRegistered;
    f32 changeRate = 0.0f;
    s32 frame = mFrame;
    s32 frameNum = mFrameNum;
    ConstantColor* color = &mColorHook->mColors[0];
    if ((u32)frame < (u32)frameNum) {
        s32 hasFrames = frameNum;
        s32 zeroFrames = 0;
        if (hasFrames != zeroFrames) {
            hasFrames = frame + 1;
            zeroFrames = 0;
        }
        mFrame = frame + 1;
        if (hasFrames != zeroFrames) {
            if ((u32)frameNum > (u32)(frame + 1)) {
                f32 rate = mRate;
                changeRate = rate / (1.0f - ((f32)(u32)(frame + 1) * rate - rate));
                if (!(changeRate > 1.0f)) goto L1F;
            }
            changeRate = 1.0f;
        }
    L1F:;
        u8 red = color->mColor.r;
        color->mColor.r = toInt((f32)red + (f32)(mTargetColor[0] - red) * changeRate);
        u8 green = color->mColor.g;
        color->mColor.g = toInt((f32)green + (f32)(mTargetColor[1] - green) * changeRate);
        u8 blue = color->mColor.b;
        color->mColor.b = toInt((f32)blue + (f32)(mTargetColor[2] - blue) * changeRate);
        u8 alpha = color->mColor.a;
        color->mColor.a = toInt((f32)alpha + (f32)(mTargetColor[3] - alpha) * changeRate);
    }
    s32 isVisible = color->mColor.a == 0 || !mIsEnabled ? 0 : 1;
    mIsVisible = isVisible;
    mModel->setVisible(isVisible);
    if (sSceneMgr->mSceneKind == cSceneKind_MainGame) {
        pass = -1;
        model = mModel;
        isRegistered = mIsVisible ? 1 : 0;
    } else {
        model = mModel;
        pass = -1;
        isRegistered = 0;
    }
    model->setRegistered(isRegistered, pass);
    if (mIsVisible) {
        f32 depthScale = 1.0f;
        if (mGrowsWithDepth) {
            StereoRenderCamera* camera = sWorldRenderer->getCamera();
            f32 halfTangent = tanF(((s32)(camera->mFlags & 2) != 0 ? &camera->mDirectProjection : (sead::DirectProjection*)&camera->mPerspectiveProjection)->mDirectMatrix.m[0][2]);
            f32 wantedScale = -0.70000005f * (halfTangent * camera->mStereoParam.mLevelDistance - 5.5f) / 3.1000004f + 1.7f;
            if (wantedScale < 1.0f) wantedScale = 1.0f;
            depthScale = wantedScale;
        }
        placeBeforeCamera(mModel, !mIsScrolling ? 1.0f : 1.5f);
        ActorModel* scaledModel = mModel;
        scale.setMul(scaledModel->mScale, depthScale);
        f32 scaleX = scale.x;
        f32 scaleY = scale.y;
        f32 scaleZ = scale.z;
        scaledModel->mFlags |= 0x40000000;
        scaledModel->mScale.x = scaleX;
        scaledModel->mScale.y = scaleY;
        scaledModel->mScale.z = scaleZ;
        ActorModel* movedModel = mModel;
        position.x = movedModel->mMatrix.m[0][3];
        position.y = movedModel->mMatrix.m[1][3];
        position.z = movedModel->mMatrix.m[2][3];
        moved.setSub(position, mLastPosition);
        mModel->updateMatrix();
        mLastPosition = position;
        if (mIsScrolling) {
            CameraMgr* sCameraMgr2 = sCameraMgr;
            if (sCameraMgr2) {
                s32 blendSign = sCameraMgr2->mCamera->mBlendFrames >> 0x1F;
                isBlending = blendSign + 1;
                if (blendSign + 1 == 0) goto LE7;
                EventMgr* sEventMgr2 = sEventMgr;
                if (!sEventMgr2) goto LE7;
                RoomChangeEvent* roomChangeEvent = sead::DynamicCast<RoomChangeEvent>(sEventMgr2->mCurrent);
                if (!roomChangeEvent) goto LE7;
            }
            isBlending = 0;
        LE7:;
            f32 moveRate = 1.0f / (depthScale * 0.5f);
            f32 moveX = moved.x * moveRate;
            if (moveX < -1.0f) {
                moveX = -1.0f;
            } else if (moveX > 1.0f) {
                moveX = 1.0f;
            }
            f32 scrollX = moveX * (isBlending != 0 ? sGlassBlendScrollRate.x : sGlassScrollRate.x);
            f32 moveZ = moved.z * moveRate;
            if (moveZ < -1.0f) {
                moveZ = -1.0f;
            } else if (moveZ > 1.0f) {
                moveZ = 1.0f;
            }
            f32 scrollZ = moveZ * (isBlending != 0 ? sGlassBlendScrollRate.y : sGlassScrollRate.y);
            s32 i = 0;
            H3dMaterialState* state = mModel->mMaterialStates->mStates;
            do {
                s32 row = i * 3;
                s32 translation = (s32)((u8*)state + row * 8 + 0xE8);
                f32 u = scrollX + field<f32>(translation, 0x10) + (i == 0 ? sGlassLayer0Drift.x : sGlassLayer1Drift.x);
                if (u > 5.0f) {
                    u -= 5.0f;
                } else if (u < -5.0f) {
                    u += 5.0f;
                }
                f32 v = scrollZ + field<f32>(translation, 0x14) + (i == 0 ? sGlassLayer0Drift.y : sGlassLayer1Drift.y);
                if (v > 5.0f) {
                    v -= 5.0f;
                } else if (v < -5.0f) {
                    v += 5.0f;
                }
                s32 newTranslation = (s32)((u8*)state + row * 8 + 0xF8);
                i++;
                field<f32>(newTranslation, 0x0) = u;
                field<f32>(newTranslation, 0x4) = v;
                state->mFlags |= 0x3000;
            } while (i < 2);
        }
        Animator* animator = mAnimator;
        if (animator) {
            animator->update();
            mAnimator->mTracks->mResource->markAnimatedMaterials(mModel);
            mAnimator->apply(mModel, 0);
        }
    }
}

GlassFilter::GlassFilter()
{
    mModel = NULL;
    mResource = NULL;
    void* hookMemory = operator new(0x58);
    void* hook = hookMemory;
    if (hook) {
        __aeabi_memclr(hookMemory, 0x58);
        new (hook) sead::IDisposer();
        field<s32>(hook, 0x10) = 0;
        field<s32>(hook, 0x14) = 0;
        field<s32>(hook, 0x18) = (s32)hook;
        field<s32>(hook, 0x1C) = 0;
        field<s32>(hook, 0x20) = 0;
        field<u8>(hook, 0x38) = 0;
        field<s32>(hook, 0x0) = (s32)data_006E83AC;
        s32 function = data_0069C6F0;
        s32 adjust = data_0069C6F4;
        if ((s32)((u8*)hook + 0x24) != 0) {
            field<s32>(hook, 0x28) = (s32)hook;
            field<s32>(hook, 0x2C) = function;
            field<s32>(hook, 0x30) = adjust;
            field<s32>(hook, 0x24) = (s32)data_006F7B6C;
        }
        field<s32>(hook, 0x20) = (s32)((u8*)hook + 0x24);
        field<s32>(hook, 0x0) = (s32)data_006E62C8;
        __aeabi_vec_ctor_nocookie_nodtor((u8*)hook + 0x39, (void*)&func_0038793C, 5, 6);
        hookMemory = hook;
    }
    mColorHook = (ConstantColorHook*)hookMemory;
    mAnimator = NULL;
    field<s32>(this, 0x10) = -1;
    field<s32>(this, 0x14) = -1;
    mFrame = 0;
    mFrameNum = 0;
    mRate = 1.0f;
    mHeap = NULL;
    mLastPosition = *&sead::Vector3f::zero;
    mIsEnabled = false;
    mIsVisible = false;
    mIsScrolling = false;
    mGrowsWithDepth = false;
}

H3dMaterialStates::H3dMaterialStates()
{
    mStates = NULL;
    mNum = 0;
}
