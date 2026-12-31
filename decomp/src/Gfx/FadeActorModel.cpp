#include "Gfx/FadeActorModel.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Drawable.hpp"
#include "Gfx/FadeBlendDrawable.hpp"
#include "Gfx/FadeDepthDrawable.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Library/CameraActivate.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006E18A0[];

ActorModel* FadeActorModel::initialize(ModelData* model, H3dMaterialStates* materials, H3dSkeletonState* skeleton, ModelCreateArg* arg)
{
    FadeDepthDrawable* depthDrawable;
    ActorModel::initialize(model, materials, skeleton, arg);
    s32 meshNum = model->mModel->mMeshNum;
    sead::allocatePtrArrayBuffer(&mExtraDrawables, meshNum, NULL, 4);
    sead::allocatePtrArrayBuffer(&mDepthDrawables, meshNum, NULL, 4);
    sead::allocatePtrArrayBuffer(&mBlendDrawables, meshNum, NULL, 4);
    for (s32 i = 0; i < meshNum; i++) {
        H3dMesh* mesh = &mModelData->mModel->mMeshes[i];
        depthDrawable = new FadeDepthDrawable(this, mesh);
        void* blendDrawable = operator new(0xB8);
        if (blendDrawable) {
            new (blendDrawable) FadeBlendDrawable(this, mesh);
            field<s32>(blendDrawable, 0xAC) = (s32)depthDrawable;
            s32 v9 = field<s32>(blendDrawable, 0x8C);
            s32 v8 = field<s32>(blendDrawable, 0x90);
            s32 v10 = field<s32>(v9, 0x50);
            u16 v11 = field<u16>(v8, 0x0);
            field<u8>(blendDrawable, 0xB0) = field<u8>((u32)field<s32>(v10, 0xB4) > v11 ? v11 + field<s32>(v10, 0xB8) : field<s32>(v10, 0xB8), 0x0);
            s32 v12 = field<s32>(v9, 0x50);
            u16 v13 = field<u16>(v8, 0x0);
            field<u8>(blendDrawable, 0xB1) = field<u8>((u32)field<s32>(v12, 0xBC) > v13 ? v13 + field<s32>(v12, 0xC0) : field<s32>(v12, 0xC0), 0x0);
            field<s32>(depthDrawable, 0xAC) = (s32)blendDrawable;
        }
        s32 ptrNum = mDepthDrawables.mPtrNum;
        if (ptrNum < mDepthDrawables.mPtrNumMax) {
            mDepthDrawables.mPtrs[ptrNum] = depthDrawable;
            mDepthDrawables.mPtrNum++;
        }
        s32 ptrNum2 = mBlendDrawables.mPtrNum;
        if (ptrNum2 < mBlendDrawables.mPtrNumMax) {
            mBlendDrawables.mPtrs[ptrNum2] = blendDrawable;
            mBlendDrawables.mPtrNum++;
        }
    }
    s32 j = 0;
    mDrawables.mPtrNum = j;
    if (meshNum > 0) {
        do {
            void** ptrNum3 = (void**)mDepthDrawables.mPtrNum;
            void** p7 = ptrNum3;
            s32 v14 = j;
            if ((u32)(s32)p7 > (u32)v14) ptrNum3 = mDepthDrawables.mPtrs;
            s32 ptrNum4 = mDrawables.mPtrNum;
            s32 ptrNumMax = mDrawables.mPtrNumMax;
            void* p8 = (u32)(s32)p7 > (u32)v14 ? ptrNum3[j] : NULL;
            if (ptrNum4 < ptrNumMax) {
                mDrawables.ptrs()[ptrNum4] = (Drawable*)p8;
                mDrawables.mPtrNum++;
            }
            void** ptrNum5 = (void**)mBlendDrawables.mPtrNum;
            void** p9 = ptrNum5;
            s32 v15 = j;
            if ((u32)(s32)p9 > (u32)v15) ptrNum5 = mBlendDrawables.mPtrs;
            s32 ptrNum6 = mExtraDrawables.mPtrNum;
            s32 ptrNumMax2 = mExtraDrawables.mPtrNumMax;
            void* p10 = (u32)(s32)p9 > (u32)v15 ? ptrNum5[j] : NULL;
            if (ptrNum6 < ptrNumMax2) {
                mExtraDrawables.mPtrs[ptrNum6] = p10;
                mExtraDrawables.mPtrNum++;
            }
            j++;
        } while (j < meshNum);
    }
    mFlags |= 0x20000000;
    return this;
}

Drawable* FadeActorModel::createDrawable(H3dMesh* mesh)
{
    return NULL;
}

void FadeActorModel::setPriority(u8 priority)
{
    f32 drawAlpha = mDrawAlpha;
    mPriority = priority;
    s32 ptrNum = mDepthDrawables.mPtrNum;
    s32 isTranslucent = drawAlpha < 1.0f ? 1 : 0;
    s32 i = 0;
    if (ptrNum > 0) {
        do {
            u8 depthPriority = mPriority;
            void* depthDrawable = (u32)mDepthDrawables.mPtrNum > (u32)i ? mDepthDrawables.mPtrs[i] : NULL;
            field<u8>(depthDrawable, 0x87) = depthPriority;
            field<s32>(depthDrawable, 0x7C) = field<s32>(depthDrawable, 0x7C) & ~0x7F80000 | depthPriority << 0x13;
            void* depthDrawable2 = (u32)mDepthDrawables.mPtrNum > (u32)i ? mDepthDrawables.mPtrs[i] : NULL;
            field<u8>(depthDrawable2, 0x88) = isTranslucent;
            s32 v2 = field<s32>(depthDrawable2, 0x7C);
            field<s32>(depthDrawable2, 0x7C) = isTranslucent != 0 ? v2 | 0x8000000 : v2 & ~0x8000000;
            void* blendDrawable = (u32)mBlendDrawables.mPtrNum > (u32)i ? mBlendDrawables.mPtrs[i] : NULL;
            s32 blendPriority = (u8)(mPriority + 1);
            field<u8>(blendDrawable, 0x87) = blendPriority;
            field<s32>(blendDrawable, 0x7C) = field<s32>(blendDrawable, 0x7C) & ~0x7F80000 | blendPriority << 0x13;
            void* blendDrawable2 = (u32)mBlendDrawables.mPtrNum > (u32)i ? mBlendDrawables.mPtrs[i] : NULL;
            i++;
            field<u8>(blendDrawable2, 0x88) = isTranslucent;
            s32 v4 = field<s32>(blendDrawable2, 0x7C);
            field<s32>(blendDrawable2, 0x7C) = isTranslucent != 0 ? v4 | 0x8000000 : v4 & ~0x8000000;
        } while (mDepthDrawables.mPtrNum > i);
    }
}

void FadeActorModel::setDrawAlpha(s32 priorityOffset, f32 alpha)
{
    f32 drawAlpha = mDrawAlpha;
    if (drawAlpha != alpha) {
        if (drawAlpha >= 1.0f) {
            if (alpha < 1.0f) {
                s32 i = 0;
                if (mDepthDrawables.mPtrNum > 0) {
                    do {
                        void* depthDrawable = (u32)mDepthDrawables.mPtrNum > (u32)i ? mDepthDrawables.mPtrs[i] : NULL;
                        s32 depthPriority = (u8)(mPriority + priorityOffset);
                        field<u8>(depthDrawable, 0x87) = depthPriority;
                        field<s32>(depthDrawable, 0x7C) = field<s32>(depthDrawable, 0x7C) & ~0x7F80000 | depthPriority << 0x13;
                        void* depthDrawable2 = (u32)mDepthDrawables.mPtrNum > (u32)i ? mDepthDrawables.mPtrs[i] : NULL;
                        field<u8>(depthDrawable2, 0x88) = 1;
                        field<s32>(depthDrawable2, 0x7C) |= 0x8000000;
                        void* blendDrawable = (u32)mBlendDrawables.mPtrNum > (u32)i ? mBlendDrawables.mPtrs[i] : NULL;
                        s32 blendPriority = (u8)(mPriority + priorityOffset + 1);
                        field<u8>(blendDrawable, 0x87) = blendPriority;
                        field<s32>(blendDrawable, 0x7C) = field<s32>(blendDrawable, 0x7C) & ~0x7F80000 | blendPriority << 0x13;
                        void* blendDrawable2 = (u32)mBlendDrawables.mPtrNum > (u32)i ? mBlendDrawables.mPtrs[i] : NULL;
                        i++;
                        field<u8>(blendDrawable2, 0x88) = 1;
                        field<s32>(blendDrawable2, 0x7C) |= 0x8000000;
                    } while (mDepthDrawables.mPtrNum > i);
                }
            }
        } else if (alpha >= 1.0f) {
            s32 j = 0;
            if (mDepthDrawables.mPtrNum > 0) {
                do {
                    u8 priority = mPriority;
                    void* p5 = (u32)mDepthDrawables.mPtrNum > (u32)j ? mDepthDrawables.mPtrs[j] : NULL;
                    field<u8>(p5, 0x87) = priority;
                    field<s32>(p5, 0x7C) = field<s32>(p5, 0x7C) & ~0x7F80000 | priority << 0x13;
                    void* p6 = (u32)mDepthDrawables.mPtrNum > (u32)j ? mDepthDrawables.mPtrs[j] : NULL;
                    j++;
                    field<u8>(p6, 0x88) = 0;
                    field<s32>(p6, 0x7C) &= ~0x8000000;
                } while (mDepthDrawables.mPtrNum > j);
            }
        }
        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        mDrawAlpha = alpha;
    }
}

FadeActorModel::FadeActorModel()
{
    mDepthDrawables.mPtrNum = 0;
    mDepthDrawables.mPtrNumMax = 0;
    mDepthDrawables.mPtrs = NULL;
    mBlendDrawables.mPtrNum = 0;
    mBlendDrawables.mPtrNumMax = 0;
    mBlendDrawables.mPtrs = NULL;
}

FadeActorModel::~FadeActorModel()
{

}
