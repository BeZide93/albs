#include "Actor/ActorModel.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModelTypes.hpp"
#include "Actor/Boss/MediumGanonSummonArray.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/ActorModelNode.hpp"
#include "Gfx/Billboard.hpp"
#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/DrawableListNode.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dPose.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/LightTransitionTable.hpp"
#include "Gfx/MaterialHook.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/PerspectiveProjection.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/StereoRenderCamera.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Heap/Heap.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/PtrArrayImpl.hpp"
#include "Math/Matrix.hpp"
#include "Math/SinCos.hpp"
#include "Math/Vector.hpp"
#include "Message/MessageWriterPage.hpp"
#include "Raw.hpp"
#include "Resource/H3dHeader.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Scene/TaskMainGame.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/StaticInitializersMojBarrier.hpp"
#include "Types.hpp"

void WorldRenderer::addBottomDrawable(Drawable* drawable)
{
    if (drawable->mNodes[1].mNode.mNext || drawable->mNodes[1].mNode.mPrev) return;
    mDrawableLock.lock();
    void* list = drawable->mNodes[1].mList;
    if (list) {
        drawable->mNodes[1].mList = NULL;
        drawable->mNodes[1].mNode.erase();
        field<s32>(list, 0x8)--;
    }
    drawable->mNodes[1].mList = &mBottomDrawables;
    mBottomDrawables.mStartEnd.insertFront(&drawable->mNodes[1].mNode);
    mBottomDrawables.mCount++;
    mDrawableLock.unlock();
}

void WorldRenderer::addDrawable(Drawable* drawable, bool isLocked)
{
    sead::CriticalSection* criticalSection = NULL;
    if (isLocked) {
        criticalSection = &mDrawableLock;
        mDrawableLock.lock();
    }
    mDrawables.pushBack(drawable);
    if (!criticalSection) return;
    criticalSection->unlock();
}

void WorldRenderer::addOffscreenDrawable(Drawable* drawable)
{
    mOffscreenDrawables.pushBack(drawable);
}

void WorldRenderer::removeBottomDrawable(Drawable* drawable)
{
    if (!drawable->mNodes[1].mNode.mNext && !drawable->mNodes[1].mNode.mPrev) return;
    mDrawableLock.lock();
    if (drawable->mNodes[1].mList) {
        drawable->mNodes[1].mList = NULL;
        drawable->mNodes[1].mNode.erase();
        mBottomDrawables.mCount--;
    }
    mDrawableLock.unlock();
}

void func_00130040(WorldRenderer* a0, Drawable* a1)
{
    if (a1->mNodes[3].mNode.mNext || a1->mNodes[3].mNode.mPrev) return;
    a0->mDrawableLock.lock();
    void* list = a1->mNodes[3].mList;
    if (list) {
        a1->mNodes[3].mList = NULL;
        a1->mNodes[3].mNode.erase();
        field<s32>(list, 0x8)--;
    }
    a1->mNodes[3].mList = &a0->mAfterEffectDrawables;
    a0->mAfterEffectDrawables.mStartEnd.insertFront(&a1->mNodes[3].mNode);
    a0->mAfterEffectDrawables.mCount++;
    a0->mDrawableLock.unlock();
}

VisibleModel* WorldRenderer::addVisibleModel(ActorModel* model)
{
    VisibleModel* entry;
    if (mModels.mPtrNum >= mModels.mPtrNumMax) {
        entry = NULL;
    } else {
        entry = mFreeModels;
        if (entry) {
            mFreeModels = (VisibleModel*)entry->mModel;
            entry->mModel = model;
            entry->mIsRemoved = false;
        }
        mModels.pushBack(entry);
    }
    return entry;
}

void WorldRenderer::resetActorLightSets()
{
    ActorModelNode* next = mActorModels.mNext;
    while (next != &mActorModels) {
        next->mModel->resetLightSet();
        next = next->mNext;
    }
}

void WorldRenderer::drawDrawables(u32** commands, s32 pass)
{
    s32 b2c[2];
    func_0048C428(mCurrentDrawables, (s32)&compareDrawables);
    s32 i = 0;
    for (;;) {
        sead::PtrArrayImpl* currentDrawables = mCurrentDrawables;
        s32 v3 = currentDrawables->mPtrNum;
        s32 v4 = i;
        if (v3 <= v4) break;
        void* p = (u32)v3 > (u32)v4 ? currentDrawables->mPtrs[i] : NULL;
        Drawable* lastDrawable = mRenderContext.mLastDrawable;
        if (lastDrawable && lastDrawable->mPriority > 0xF0 && field<u8>(p, 0x87) <= 0xF0) {
            mRenderContext.mShaderBinary = NULL;
            mRenderContext.mVertexProgram = -1;
            mRenderContext.mGeometryProgram = -1;
            u32* vertexResetCommands = mVertexResetCommands;
            s32 v5 = mVertexResetCommandNum << 2;
            if (vertexResetCommands) {
                u32* commands2 = *commands;
                u32* p2 = padCommands(commands2, ((s32)((u8*)commands2 + -(s32)commands[2]) & ~3) + 0x18);
                *commands = p2;
                u32* p3 = writeCommandCall(p2, (u32**)b2c, vertexResetCommands, v5);
                u32* commands3 = commands[3];
                *commands = p3;
                if (commands3) *commands3 = (u32)(s32)((u8*)p3 + -(s32)commands[2]) >> 3;
                u32* commands4 = *commands;
                s32 v8 = field<s32>(b2c, 0x0);
                u32* commands5 = commands[4];
                commands[2] = commands4;
                commands[3] = (u32*)v8;
                if (!commands5) commands[4] = (u32*)((s32)((u8*)commands4 + -(s32)commands[1]) & ~3);
            }
        }
        s32 v9 = vcall<s32>(p, 0x8, (u8)pass, (s32)commands);
        i++;
        if (v9 != 0) mRenderContext.mLastDrawable = (Drawable*)p;
    }
}

void func_001302A8(WorldRenderer* a0, Drawable* a1)
{
    if (!a1->mNodes[3].mNode.mNext && !a1->mNodes[3].mNode.mPrev) return;
    a0->mDrawableLock.lock();
    if (a1->mNodes[3].mList) {
        a1->mNodes[3].mList = NULL;
        a1->mNodes[3].mNode.erase();
        a0->mAfterEffectDrawables.mCount--;
    }
    a0->mDrawableLock.unlock();
}

void WorldRenderer::addBottomAfterLayoutDrawable(Drawable* drawable)
{
    if (drawable->mNodes[5].mNode.mNext || drawable->mNodes[5].mNode.mPrev) return;
    mDrawableLock.lock();
    void* list = drawable->mNodes[5].mList;
    if (list) {
        drawable->mNodes[5].mList = NULL;
        drawable->mNodes[5].mNode.erase();
        field<s32>(list, 0x8)--;
    }
    drawable->mNodes[5].mList = &mBottomAfterLayoutDrawables;
    mBottomAfterLayoutDrawables.mStartEnd.insertFront(&drawable->mNodes[5].mNode);
    mBottomAfterLayoutDrawables.mCount++;
    mDrawableLock.unlock();
}

void WorldRenderer::addAfterLayoutDrawable(Drawable* drawable)
{
    if (drawable->mNodes[4].mNode.mNext || drawable->mNodes[4].mNode.mPrev) return;
    mDrawableLock.lock();
    void* list = drawable->mNodes[4].mList;
    if (list) {
        drawable->mNodes[4].mList = NULL;
        drawable->mNodes[4].mNode.erase();
        field<s32>(list, 0x8)--;
    }
    drawable->mNodes[4].mList = &mAfterLayoutDrawables;
    mAfterLayoutDrawables.mStartEnd.insertFront(&drawable->mNodes[4].mNode);
    mAfterLayoutDrawables.mCount++;
    mDrawableLock.unlock();
}

void WorldRenderer::setProjection(sead::PerspectiveProjection* projection)
{
    f32 x;
    StereoRenderCamera* cameras = mCameras[0];
    cameras->mPerspectiveProjection.mIsDirty = projection->mIsDirty;
    cameras->mPerspectiveProjection.mIsDeviceDirty = projection->mIsDeviceDirty;
    copyMatrix(&cameras->mPerspectiveProjection.mMatrix, &projection->mMatrix);
    copyMatrix(&cameras->mPerspectiveProjection.mDeviceMatrix, &projection->mDeviceMatrix);
    cameras->mPerspectiveProjection.mDevicePosture = projection->mDevicePosture;
    cameras->mPerspectiveProjection.mDeviceZScale = projection->mDeviceZScale;
    cameras->mPerspectiveProjection.mDeviceZOffset = projection->mDeviceZOffset;
    cameras->mPerspectiveProjection.mNear = projection->mNear;
    cameras->mPerspectiveProjection.mFar = projection->mFar;
    cameras->mPerspectiveProjection.mAngle = projection->mAngle;
    cameras->mPerspectiveProjection.mFovySin = projection->mFovySin;
    cameras->mPerspectiveProjection.mFovyCos = projection->mFovyCos;
    cameras->mPerspectiveProjection.mFovyTan = projection->mFovyTan;
    cameras->mPerspectiveProjection.mAspect = projection->mAspect;
    cameras->mPerspectiveProjection.mOffset.x = projection->mOffset.x;
    cameras->mPerspectiveProjection.mOffset.y = projection->mOffset.y;
    cameras->mFlags &= ~2;
}

void WorldRenderer::removeBottomAfterLayoutDrawable(Drawable* drawable)
{
    if (!drawable->mNodes[5].mNode.mNext && !drawable->mNodes[5].mNode.mPrev) return;
    mDrawableLock.lock();
    if (drawable->mNodes[5].mList) {
        drawable->mNodes[5].mList = NULL;
        drawable->mNodes[5].mNode.erase();
        mBottomAfterLayoutDrawables.mCount--;
    }
    mDrawableLock.unlock();
}

void WorldRenderer::removeAfterLayoutDrawable(Drawable* drawable)
{
    if (!drawable->mNodes[4].mNode.mNext && !drawable->mNodes[4].mNode.mPrev) return;
    mDrawableLock.lock();
    if (drawable->mNodes[4].mList) {
        drawable->mNodes[4].mList = NULL;
        drawable->mNodes[4].mNode.erase();
        mAfterLayoutDrawables.mCount--;
    }
    mDrawableLock.unlock();
}

s32 func_0023328C(S_0023328C* a0, ActorModel* a1)
{
    s32 v9;
    s32 i = 0;
    s32 v = i;
    s32 v2 = -1;
    s32 v3 = v2;
    do {
        s32 v4 = (s32)((u8*)a0 + i * 23580 + 0x159C);
        s32 j = 0;
        s32 v5 = field<s32>(v4, 0x80);
        if (v5 > 0) {
            s32 v6 = field<s32>(v4, 0x88);
            s32 v7 = field<s32>(v4, 0x80);
            for (;;) {
                s32 v8 = (u32)v7 > (u32)j ? v6 + (j * 7 << 3) : v6;
                if (field<u8>(v8, 0x34) == 0) break;
                j++;
                if (v7 <= j) goto L1D;
            }
            if (j != -1) goto L27;
        }
    L1D:;
        if (v5 >= field<s32>(v4, 0x84)) {
            j = v3;
            goto L31;
        }
        field<s32>(v4, 0x80) = v5 + 1;
        j = v5;
    L27:;
        v9 = (u32)field<s32>(v4, 0x80) > (u32)j ? field<s32>(v4, 0x88) + (j * 7 << 3) : field<s32>(v4, 0x88);
        field<u8>(v9, 0x35) = v;
        field<u8>(v9, 0x34) = 1;
        field<u8>(v9, 0x36) = v;
        field<s32>(v9, 0x30) = (s32)a1;
    L31:;
        if (v2 < 0) v2 = j;
        i++;
    } while (i < 2);
    return v2;
}

void func_00233370(S_00233370* a0, s32 a1)
{
    s32 i = 0;
    s32 v = i;
    do {
        s32 v2 = (s32)((u8*)a0 + i * 23580 + 0x159C);
        s32 v3 = field<s32>(v2, 0x80);
        s32 v4 = field<s32>(v2, 0x88);
        if ((u32)v3 > (u32)a1) v4 = v4 + (a1 * 7 << 3);
        if (field<u8>(v4, 0x34) != 0) {
            s32 v5 = field<s32>(v2, 0x88);
            if ((u32)v3 > (u32)a1) v5 = v5 + (a1 * 7 << 3);
            field<u8>(v5, 0x36) = 1;
            s32 v6 = field<s32>(v2, 0x88);
            if ((u32)field<s32>(v2, 0x80) > (u32)a1) v6 = v6 + (a1 * 7 << 3);
            field<u8>(v6, 0x34) = v;
        }
        i++;
    } while (i < 2);
}

ModelGroundColors::ModelGroundColors()
{
    mColors[0].mValue.r = 0;
    mColors[0].mValue.g = 0;
    mColors[0].mValue.b = 0;
    mColors[0].mValue.a = 0xFF;
    mColors[1].mValue.r = 128;
    mColors[1].mValue.g = 128;
    mColors[1].mValue.b = 128;
    mColors[1].mValue.a = 0xFF;
}

void H3dBlendWeights::initialize(f32* values, s32 num)
{
    mWeights = (H3dBlendWeight*)values;
    mValueNum = num;
    s32 i = 0;
    do {
        s32 v = i;
        i++;
        field<f32>(mWeights, v * 4) = 0.0f;
    } while ((u32)i <= (u32)(num - 1));
}

void func_0048C428(sead::PtrArrayImpl* a0, s32 a1)
{
    s32 ptrNum = a0->mPtrNum;
    void** ptrs = a0->mPtrs;
    s32 v = (s32)(ptrNum + ((u32)ptrNum >> 0x1F)) >> 1;
    while (v >= 1) {
        s32 v2 = v;
        s32 v3 = v << 1;
        s32 v4 = v3;
        s32 v5 = ptrNum;
        void* ptrs2 = ptrs[v2 - 1];
        while (v4 <= v5) {
            if (v4 < v5 && ((s32 (*)(s32, s32))a1)((s32)ptrs[v3 - 1], (s32)ptrs[v3]) < 0) v3++;
            void** p = &ptrs[v3];
            if (((s32 (*)(s32, s32))a1)((s32)ptrs2, (s32)p[-1]) >= 0) break;
            void** p2 = &ptrs[v2];
            v2 = v3;
            v3 <<= 1;
            v4 = v3;
            v5 = ptrNum;
            p2[-1] = p[-1];
        }
        v--;
        ptrs[v2 - 1] = ptrs2;
    }
    while (ptrNum > 1) {
        void** p3 = &ptrs[ptrNum];
        void* p32 = p3[-1];
        ptrNum--;
        s32 v8 = 1;
        s32 i = 2;
        p3[-1] = *ptrs;
        if (ptrNum >= 2) {
            do {
                if (i < ptrNum && ((s32 (*)(s32, s32))a1)((s32)ptrs[i - 1], (s32)ptrs[i]) < 0) i++;
                void** p4 = &ptrs[i];
                if (((s32 (*)(s32, s32))a1)((s32)p32, (s32)p4[-1]) >= 0) break;
                void** p5 = &ptrs[v8];
                v8 = i;
                i <<= 1;
                p5[-1] = p4[-1];
            } while (ptrNum >= i);
        }
        ptrs[v8 - 1] = p32;
    }
}

ActorModel* ActorModel::initialize(ModelData* model, H3dMaterialStates* materials, H3dSkeletonState* skeleton, ModelCreateArg* arg)
{
    mModelData = model;
    mCullingIndex = -1;
    mMaterialStates = materials;
    mSkeletonState = skeleton;
    unk160 = arg->mFlags;
    H3dModel* model2 = model->mModel;
    mUsesBoneMatrix = (u32)(model2->unk0 & 2) >> 1;
    func_00522F44(model, (S_00522F44*)&mNodeVisibility, NULL);
    s32 v3 = 0;
    void* p = operator new(8);
    if (p) {
        field<s32>(p, 0x4) = 0;
        field<s32>(p, 0x0) = 0;
    } else {
        p = NULL;
    }
    unk54 = (S_C_006EBEF0_54*)p;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (sActorMgr2) {
        field<s32>(p, 0x0) = (s32)sActorMgr2->mCurrentProfile;
        field<s32>(p, 0x4) = sActorMgr2->mCurrentId;
        S_C_006EBEF0_54* s_C_006EBEF0_54 = unk54;
        S_C_006EBEF0_54_0* s_C_006EBEF0_54_0 = s_C_006EBEF0_54->unk0;
        if (s_C_006EBEF0_54_0) {
            mTiltBackRate = flt(s_C_006EBEF0_54_0->unk2C);
            mTiltFrontRate = flt(s_C_006EBEF0_54->unk0->unk30);
            if (s_C_006EBEF0_54->unk0->unk23 == 2) v3 = 1;
        }
    }
    sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mDrawables, mModelData->mModel->mMeshNum, NULL, 4);
    for (s32 i = 0; mDrawables.mPtrNumMax > i; i++) {
        Drawable* drawable = createDrawable(&mModelData->mModel->mMeshes[i]);
        if (drawable) {
            s32 ptrNum = mDrawables.mPtrNum;
            if (mDrawables.mPtrNumMax > ptrNum) {
                mDrawables.ptrs()[ptrNum] = drawable;
                mDrawables.mPtrNum++;
            }
        }
    }
    sortPtrArray((sead::PtrArrayImpl*)&mDrawables, (void*)&compareModelDrawables);
    if (mUsesBoneMatrix) {
        s32 transformNum = mSkeletonState->mTransformNum;
        mBlendWeights.initialize((f32*)operator new[](transformNum * 0xC), transformNum * 3);
        s32 j = 0;
        s32 v11 = mBlendWeights.mValueNum - 1;
        do {
            s32 v12 = j;
            j++;
            field<f32>(mBlendWeights.mWeights, v12 * 4) = 0.0f;
        } while ((u32)j <= (u32)v11);
        H3dBoneTransform* transforms = mSkeletonState->mTransforms;
        transforms->mFlags |= 2;
    }
    mFlags = 0x80003E;
    if (v3 != 0) mFlags = 0x89003E;
    if (arg->mSkeletonState) mFlags |= 0x1000000;
    if (mUsesBoneMatrix) {
        s32 k = 0;
        s32 transformNum2 = mSkeletonState->mTransformNum;
        for (;;) {
            if ((u32)transformNum2 <= (u32)k) goto L9B;
            if ((s32)(mModelData->mModel->mBones[k].mFlags & 0x70000) != 0) break;
            k++;
        }
        mFlags |= 0x10000000;
    }
L9B:;
    s32 v13 = arg->unk1D;
    s32 v14 = data_0070BB68;
    if (v14 >= 0) v13 = v14;
    if ((model2->unk0 & 4) == 0) {
        if (v13 == 0 && 0.0f < mModelData->mBoundRadius) {
            s32 v15 = func_0023328C((S_0023328C*)sCullingMgr, this);
            mCullingIndex = v15;
            if (v15 >= 0) {
                ModelData* modelData = mModelData;
                mBoundCenter = modelData->mBoundCenter;
                mBoundRadius = modelData->mBoundRadius;
                mFlags |= 0x4000000;
            }
        }
    } else {
        sead::Heap* current = (sead::Heap*)arg->unk28;
        if (!current) current = sead::Heap::getCurrent();
        s32 v16 = sCullingMgr->registerParts(this, current, (sead::Heap*)arg->unk2C);
        mCullingIndex = v16;
        if (v16 >= 0) mFlags |= 0x2000000;
        if (v13 == 1) {
            u32 flags = mFlags;
            if ((s32)(flags & 0x1000) != 0x1000) {
                mFlags = flags | 0x1000;
                if ((s32)((flags | 0x1000) & 0x2000000) != 0) {
                    s32 cullingIndex = mCullingIndex;
                    CullingMgr* sCullingMgr2 = sCullingMgr;
                    for (s32 m = 0; m < 2; m++) {
                        CullingBuffer* cullingBuffer = &sCullingMgr2->mBuffers[m];
                        cullingBuffer->mParts.submit(this, cullingIndex);
                        cullingBuffer->mParts.findVisibleRuns(cullingIndex);
                    }
                }
            }
        }
    }
    sead::CriticalSection* criticalSection = &sWorldRenderer->mModelLock;
    criticalSection->lock();
    mVisibleModel = sWorldRenderer->addVisibleModel(this);
    criticalSection->unlock();
    return this;
}

void ActorModel::setOnBottomScreen(s32 isOnBottom, s32 drawable)
{
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    if (drawable < 0) {
        u32 flags = mFlags;
        if ((s32)(1 & ~(flags >> 1)) != isOnBottom) {
            mFlags = (isOnBottom ^ 1) == 0 ? (s32)(flags & ~8) : (s32)(flags | 8);
            for (s32 i = 0; mDrawables.mPtrNum > i; i++) {
                Drawable** ptrNum = (Drawable**)mDrawables.mPtrNum;
                if (isOnBottom == 0) {
                    Drawable** p = ptrNum;
                    s32 v = i;
                    if ((u32)(s32)p > (u32)v) ptrNum = mDrawables.ptrs();
                    sWorldRenderer2->removeBottomDrawable((u32)(s32)p > (u32)v ? ptrNum[i] : NULL);
                } else {
                    Drawable** p2 = ptrNum;
                    s32 v4 = i;
                    if ((u32)(s32)p2 > (u32)v4) ptrNum = mDrawables.ptrs();
                    sWorldRenderer2->addBottomDrawable((u32)(s32)p2 > (u32)v4 ? ptrNum[i] : NULL);
                }
            }
            for (s32 j = 0; mExtraDrawables.mPtrNum > j; j++) {
                if (isOnBottom == 0) {
                    sWorldRenderer2->removeBottomDrawable((u32)mExtraDrawables.mPtrNum > (u32)j ? (Drawable*)mExtraDrawables.mPtrs[j] : NULL);
                } else {
                    sWorldRenderer2->addBottomDrawable((u32)mExtraDrawables.mPtrNum > (u32)j ? (Drawable*)mExtraDrawables.mPtrs[j] : NULL);
                }
            }
        }
    } else {
        if (isOnBottom == 0) {
            sWorldRenderer2->removeBottomDrawable(mDrawables.at(drawable));
        } else {
            mFlags &= ~2;
            sWorldRenderer2->addBottomDrawable(mDrawables.at(drawable));
        }
        s32 ptrNum2 = mExtraDrawables.mPtrNum;
        if (ptrNum2 != 0) {
            if (isOnBottom == 0) {
                sWorldRenderer2->removeBottomDrawable((u32)ptrNum2 > (u32)drawable ? (Drawable*)mExtraDrawables.mPtrs[drawable] : NULL);
                return;
            }
            sWorldRenderer2->addBottomDrawable((u32)ptrNum2 > (u32)drawable ? (Drawable*)mExtraDrawables.mPtrs[drawable] : NULL);
        }
    }
}

void attachMaterialHook(ActorModel* model, s32 material, MaterialHook* hook)
{
    s32 v = field<s32>(model->mDrawables.at(material), 0xA8);
    if (field<u8>(hook, 0x38) != 0) {
        s32 v2 = field<s32>(hook, 0x1C);
        if (v2 != 0) {
            field<s32>(hook, 0x1C) = 0;
            ((sead::ListNode*)((u8*)hook + 0x10))->erase();
            field<s32>(v2, 0x8)--;
        }
        field<u8>(hook, 0x38) = 0;
    }
    s32 v4 = field<s32>(hook, 0x1C);
    if (v4 != 0) {
        field<s32>(hook, 0x1C) = 0;
        ((sead::ListNode*)((u8*)hook + 0x10))->erase();
        field<s32>(v4, 0x8)--;
    }
    field<s32>(hook, 0x1C) = v + 4;
    ((sead::ListNode*)(v + 4))->insertFront((sead::ListNode*)((u8*)hook + 0x10));
    field<s32>(v, 0xC)++;
    field<u8>(hook, 0x38) = 1;
}

Drawable* ActorModel::createDrawable(H3dMesh* mesh)
{
    void* p = operator new(0xB0);
    if (!p) return (Drawable*)p;
    new (p) MeshDrawable(this, mesh);
    return (Drawable*)p;
}

void ActorModel::setAfterBottomLayout(s32 isAfterLayout)
{
    u32 flags = mFlags;
    if ((s32)(1 & ~(flags >> 5)) != isAfterLayout) {
        WorldRenderer* sWorldRenderer2 = sWorldRenderer;
        mFlags = (isAfterLayout ^ 1) == 0 ? (s32)(flags & ~32) : (s32)(flags | 32);
        for (s32 i = 0; mDrawables.mPtrNum > i; i++) {
            Drawable** ptrNum = (Drawable**)mDrawables.mPtrNum;
            if (isAfterLayout == 0) {
                Drawable** p = ptrNum;
                s32 v = i;
                if ((u32)(s32)p > (u32)v) ptrNum = mDrawables.ptrs();
                sWorldRenderer2->removeBottomAfterLayoutDrawable((u32)(s32)p > (u32)v ? ptrNum[i] : NULL);
            } else {
                Drawable** p2 = ptrNum;
                s32 v4 = i;
                if ((u32)(s32)p2 > (u32)v4) ptrNum = mDrawables.ptrs();
                sWorldRenderer2->addBottomAfterLayoutDrawable((u32)(s32)p2 > (u32)v4 ? ptrNum[i] : NULL);
            }
        }
        for (s32 j = 0; mExtraDrawables.mPtrNum > j; j++) {
            void** ptrNum2 = (void**)mExtraDrawables.mPtrNum;
            if (isAfterLayout == 0) {
                void** p3 = ptrNum2;
                s32 v7 = j;
                if ((u32)(s32)p3 > (u32)v7) ptrNum2 = mExtraDrawables.mPtrs;
                sWorldRenderer2->removeBottomAfterLayoutDrawable((u32)(s32)p3 > (u32)v7 ? (Drawable*)ptrNum2[j] : NULL);
            } else {
                void** p4 = ptrNum2;
                s32 v10 = j;
                if ((u32)(s32)p4 > (u32)v10) ptrNum2 = mExtraDrawables.mPtrs;
                sWorldRenderer2->addBottomAfterLayoutDrawable((u32)(s32)p4 > (u32)v10 ? (Drawable*)ptrNum2[j] : NULL);
            }
        }
    }
}

void ActorModel::setPriority(u8 priority)
{
    mPriority = priority;
    s32 i = 0;
    if (mDrawables.mPtrNum > 0) {
        do {
            u8 priority2 = mPriority;
            Drawable* drawable = mDrawables.at(i);
            i++;
            drawable->mPriority = priority2;
            drawable->mSortKey = drawable->mSortKey & ~0x7F80000 | priority2 << 0x13;
        } while (mDrawables.mPtrNum > i);
    }
}

void ActorModel::setAfterLayout(s32 isAfterLayout)
{
    u32 flags = mFlags;
    if ((s32)(1 & ~(flags >> 4)) != isAfterLayout) {
        WorldRenderer* sWorldRenderer2 = sWorldRenderer;
        mFlags = (isAfterLayout ^ 1) == 0 ? (s32)(flags & ~16) : (s32)(flags | 16);
        for (s32 i = 0; mDrawables.mPtrNum > i; i++) {
            Drawable** ptrNum = (Drawable**)mDrawables.mPtrNum;
            if (isAfterLayout == 0) {
                Drawable** p = ptrNum;
                s32 v = i;
                if ((u32)(s32)p > (u32)v) ptrNum = mDrawables.ptrs();
                sWorldRenderer2->removeAfterLayoutDrawable((u32)(s32)p > (u32)v ? ptrNum[i] : NULL);
            } else {
                Drawable** p2 = ptrNum;
                s32 v4 = i;
                if ((u32)(s32)p2 > (u32)v4) ptrNum = mDrawables.ptrs();
                sWorldRenderer2->addAfterLayoutDrawable((u32)(s32)p2 > (u32)v4 ? ptrNum[i] : NULL);
            }
        }
        for (s32 j = 0; mExtraDrawables.mPtrNum > j; j++) {
            void** ptrNum2 = (void**)mExtraDrawables.mPtrNum;
            if (isAfterLayout == 0) {
                void** p3 = ptrNum2;
                s32 v7 = j;
                if ((u32)(s32)p3 > (u32)v7) ptrNum2 = mExtraDrawables.mPtrs;
                sWorldRenderer2->removeAfterLayoutDrawable((u32)(s32)p3 > (u32)v7 ? (Drawable*)ptrNum2[j] : NULL);
            } else {
                void** p4 = ptrNum2;
                s32 v10 = j;
                if ((u32)(s32)p4 > (u32)v10) ptrNum2 = mExtraDrawables.mPtrs;
                sWorldRenderer2->addAfterLayoutDrawable((u32)(s32)p4 > (u32)v10 ? (Drawable*)ptrNum2[j] : NULL);
            }
        }
    }
}

void ActorModel::setDrawAlpha(s32 priorityOffset, f32 alpha)
{
    mDrawAlpha = alpha;
}

void ActorModel::resetLightSet()
{
    S_C_006EBEF0_54* s_C_006EBEF0_54 = unk54;
    if (!s_C_006EBEF0_54) return;
    ActorMgr* sActorMgr2 = sActorMgr;
    if (!sActorMgr2) return;
    Actor* actor = sActorMgr2->mTable.findById(s_C_006EBEF0_54->unk4);
    if (!actor) {
        setLightSet((u16)sLightMgr->getMainSlotIndex(), false, false);
        return;
    }
    setLightSet((u16)actor->getLightSlotIndex(this), false, false);
}

void ActorModel::setMaterialAlpha(s32 material, s32 color, s32 alpha)
{
    s32 v = material * 0x11;
    s32 v2 = (s32)((u8*)mMaterialStates->mStates + v * 20 + color * 4);
    field<s32>(v2, 0x24) = field<s32>(v2, 0x24) & 0xFFFFFF | alpha << 0x18;
}

void* ActorModel::setConstantColor(s32 material, s32 index, u32* color)
{
    s32 v = material * 0x11;
    s32 v2 = (s32)((u8*)mMaterialStates->mStates + v * 20 + index * 4);
    field<s32>(v2, 0x24) = *color;
    return (void*)v2;
}

// Whether it can be seen: 0 if not. Models without a place in CullingMgr always can.
s32 ActorModel::isInFrustum(sead::Matrix34f* matrix, Frustum* frustum)
{
    s32 cullingIndex = mCullingIndex;
    if (cullingIndex < 0) return cullingIndex;
    sead::Vector3f center;
    nn::math::VEC3Transform(&center, matrix, &mBoundCenter);
    f32 scale = mScale.x;
    if (mScale.y < scale) {
        if (!(scale > mScale.z)) scale = mScale.z;
    } else {
        scale = mScale.y > mScale.z ? mScale.y : mScale.z;
    }
    f32 radius = mBoundRadius * scale;
    for (s32 i = 0; i < frustum->mPlaneNum; i++) {
        Plane& plane = frustum->mPlanes[i];
        if (radius < plane.mNormal.y * center.y + plane.mNormal.z * center.z + (plane.mDistance + plane.mNormal.x * center.x)) return 0;
    }
    return 1;
}

// Puts the meshes into the lists of the world's renderer or takes them out; all of them if mesh is -1.
void ActorModel::setRegistered(bool isRegistered, s32 mesh)
{
    WorldRenderer* sWorldRenderer2 = sWorldRenderer;
    if (mesh < 0) {
        u32 flags = mFlags;
        if ((s32)(1 & ~(flags >> 3)) != isRegistered) {
            mFlags = (isRegistered ^ 1) == 0 ? (s32)(flags & ~8) : (s32)(flags | 8);
            for (s32 i = 0; mDrawables.mPtrNum > i; i++) {
                Drawable** ptrNum = (Drawable**)mDrawables.mPtrNum;
                if (!isRegistered) {
                    Drawable** p = ptrNum;
                    s32 v = i;
                    if ((u32)(s32)p > (u32)v) ptrNum = mDrawables.ptrs();
                    func_001302A8(sWorldRenderer2, (u32)(s32)p > (u32)v ? ptrNum[i] : NULL);
                } else {
                    Drawable** p2 = ptrNum;
                    s32 v4 = i;
                    if ((u32)(s32)p2 > (u32)v4) ptrNum = mDrawables.ptrs();
                    func_00130040(sWorldRenderer2, (u32)(s32)p2 > (u32)v4 ? ptrNum[i] : NULL);
                }
            }
            for (s32 j = 0; mExtraDrawables.mPtrNum > j; j++) {
                if (!isRegistered) {
                    func_001302A8(sWorldRenderer2, (u32)mExtraDrawables.mPtrNum > (u32)j ? (Drawable*)mExtraDrawables.mPtrs[j] : NULL);
                } else {
                    func_00130040(sWorldRenderer2, (u32)mExtraDrawables.mPtrNum > (u32)j ? (Drawable*)mExtraDrawables.mPtrs[j] : NULL);
                }
            }
        }
    } else {
        if (!isRegistered) {
            func_001302A8(sWorldRenderer2, mDrawables.at(mesh));
        } else {
            mFlags &= ~8;
            func_00130040(sWorldRenderer2, mDrawables.at(mesh));
        }
        s32 ptrNum2 = mExtraDrawables.mPtrNum;
        if (ptrNum2 != 0) {
            if (!isRegistered) {
                func_001302A8(sWorldRenderer2, (u32)ptrNum2 > (u32)mesh ? (Drawable*)mExtraDrawables.mPtrs[mesh] : NULL);
                return;
            }
            func_00130040(sWorldRenderer2, (u32)ptrNum2 > (u32)mesh ? (Drawable*)mExtraDrawables.mPtrs[mesh] : NULL);
        }
    }
}

ActorModel::ActorModel()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap),
      unk18(this),
      unk1C(NULL),
      mMaterialStates(NULL),
      mSkeletonState(NULL),
      mNodeVisibility(NULL),
      mIsVisible(true),
      unk44(this),
      unk48(NULL),
      mVisibleModel(NULL),
      mModelData(NULL),
      unk58(NULL),
      mTiltBackRate(0.0f),
      mTiltFrontRate(0.5f),
      mCullingIndex(-1),
      mBoundCenter(sead::Vector3f::zero),
      mBoundRadius(0.0f)
{
    (s32&)unk2C = 0;
    mBlendWeights.mWeights = NULL;
    mBlendWeights.mValueNum = 0;
    mDrawables.mPtrNum = 0;
    mDrawables.mPtrNumMax = 0;
    mDrawables.mPtrs = NULL;
    mExtraDrawables.mPtrNum = 0;
    mExtraDrawables.mPtrNumMax = 0;
    mExtraDrawables.mPtrs = NULL;
    mScale = sead::Vector3f::ones;
    nn::math::MTX34Copy(&mMatrix, &sIdentityMatrix);
    nn::math::MTX34Copy((sead::Matrix34f*)unkB0, &sIdentityMatrix);
    (sead::Matrix33f&)unkB0[0x30] = sIdentityMatrix33;
    nn::math::MTX34Copy(&mViewMatrix, &sIdentityMatrix);

    mGroundColors = new ModelGroundColors();
    mDrawAlpha = 1.0f;
    mAlpha = 1.0f;
    mLightSetIndex = -1;
    unk160 = 0;
    mFlags = 0x4000003F;
    mVisibleFlags = 0xFF;
    mLastVisibleFlags = 0xFF;
    mPriority = 0xC4;
    mUsesBoneMatrix = false;
    mJointCallback = NULL;
    unk170 = 0;
    unk174 = 0;
}

ActorModel::~ActorModel()
{
    VisibleModel* visibleModel = mVisibleModel;
    if (visibleModel) {
        visibleModel->mModel = NULL;
        mVisibleModel->mIsRemoved = true;
        mVisibleModel = NULL;
    }
    s32 cullingIndex = mCullingIndex;
    if (cullingIndex >= 0) {
        u32 flags = mFlags;
        if ((s32)(flags & 0x2000000) == 0) {
            if ((s32)(flags & 0x4000000) != 0) func_00233370((S_00233370*)sCullingMgr, cullingIndex);
        } else {
            sCullingMgr->unregisterParts(cullingIndex);
        }
        mCullingIndex = -1;
        mFlags &= ~0x6000000;
    }
    S_C_006EBEF0_1C* s_C_006EBEF0_1C = unk1C;
    if (s_C_006EBEF0_1C) {
        unk1C = NULL;
        unk10.erase();
        s_C_006EBEF0_1C->unk8--;
    }
    S_C_006EBEF0_48* s_C_006EBEF0_48 = unk48;
    if (s_C_006EBEF0_48) {
        unk48 = NULL;
        unk3C.erase();
        s_C_006EBEF0_48->unk8--;
    }
    setOnBottomScreen(0, -1);
    setRegistered(false, -1);
    setAfterLayout(0);
    setAfterBottomLayout(0);
    for (s32 i = 0; i < mDrawables.mPtrNum; i++) {
        Drawable* drawable = mDrawables.at(i);
        for (s32 j = 0; j < 7; j++) {
            DrawableListNode* drawableListNode = &drawable->mNodes[safeIndex(j, 7)];
            void* list = drawableListNode->mList;
            if (list) {
                drawableListNode->mList = NULL;
                drawableListNode->mNode.erase();
                field<s32>(list, 0x8)--;
            }
        }
    }
    for (s32 k = 0; k < mExtraDrawables.mPtrNum; k++) {
        void* p = (u32)mExtraDrawables.mPtrNum > (u32)k ? mExtraDrawables.mPtrs[k] : NULL;
        for (s32 m = 0; m < 7; m++) {
            sead::ListNode* listNode = (sead::ListNode*)((u8*)p + safeIndex(m, 7) * 16 + 0x4);
            s32 v14 = field<s32>(listNode, 0xC);
            if (v14 != 0) {
                field<s32>(listNode, 0xC) = 0;
                listNode->erase();
                field<s32>(v14, 0x8)--;
            }
        }
    }
}

s32 LightMgr::getMainSlotIndex()
{
    LightTransition* transition = mTransition;
    if (transition) {
        transition = (LightTransition*)transition->mSlots[0];
        if (transition) transition = (LightTransition*)field<s32>(transition, 0x4);
    }
    return (s32)transition;
}

void ModelData::createSkeletonState(H3dSkeletonState* skeleton, sead::Heap* heap)
{
    H3dBuildResult h3dBuildResult;
    sead::Heap* current = heap;
    if (!current) current = sead::Heap::getCurrent();
    void* p = current->tryAlloc(mBufferSizes.mSkeletonBufferSize, 4);
    initSkeletonState(&h3dBuildResult, mModel, skeleton, (s32)p, &mBufferSizes);
}

void ModelData::createMaterialStates(H3dMaterialStates* materials, sead::Heap* heap, sead::Heap* commandHeap)
{
    H3dBuildResult h3dBuildResult;
    sead::Heap* current = heap;
    sead::Heap* heap2 = commandHeap;
    if (!current) current = sead::Heap::getCurrent();
    s32 materialBufferSize = mBufferSizes.mMaterialBufferSize;
    if (!heap2) heap2 = current;
    void* p = current->tryAlloc(materialBufferSize, 4);
    void* p2 = heap2->tryAlloc(mBufferSizes.mCommandBufferSize, 4);
    initMaterialStates(&h3dBuildResult, mModel, materials, (s32)p, (s32)p2, &mBufferSizes);
    s32 i = 0;
    if (materials->mNum != 0) {
        do {
            s32 v5 = i * 0x11;
            i++;
            s32 v6 = (s32)((u8*)materials->mStates + v5 * 20);
            u16 v7 = field<u16>(v6, 0x0);
            if ((v7 & 1) == 0) field<u16>(v6, 0x0) = v7 & ~0x100;
        } while ((u32)materials->mNum > (u32)i);
    }
}

void func_00522F44(ModelData* a0, S_00522F44* a1, sead::Heap* a2)
{
    S_005666D4 b18;
    sead::Heap* current = a2;
    if (!current) current = sead::Heap::getCurrent();
    void* p = current->tryAlloc(a0->mBufferSizes.mMeshBufferSize, 4);
    func_005666D4(&b18, a0->mModel, a1, (s32)p, (s32)&a0->mBufferSizes);
}

void func_005666D4(S_005666D4* a0, H3dModel* a1, S_00522F44* a2, s32 a3, s32 a4)
{
    WorkBuffer workBuffer;
    WorkBlock workBlock;
    s32 v = field<s32>(a4, 0xC);
    workBuffer.mPosition = a3;
    workBuffer.mEnd = v + a3;
    takeWork(&workBlock, &workBuffer, field<s32>(a4, 0x4C), 4);
    s32 address = workBlock.mAddress;
    s32 meshNodeBitNum = a1->mMeshNodeBitNum;
    a2->unk0 = (const char*)address;
    a2->unk4 = (S_00133510_80*)meshNodeBitNum;
    memcpy((void*)address, (void*)a1->unk7C, (u32)(a1->mMeshNodeBitNum + 7) >> 3);
    a2->unk8 = true;
    a0->unk0 = workBuffer.mPosition;
    a0->unk4 = 0;
}
