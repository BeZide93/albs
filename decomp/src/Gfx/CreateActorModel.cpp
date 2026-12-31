#include "Gfx/CreateActorModel.hpp"

#include "Actor/Actor.hpp"
#include "Actor/ActorModel.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/DynamicMeshModel.hpp"
#include "Gfx/FadeActorModel.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/ModelTexture.hpp"
#include "Gfx/OffscreenMgrSetDepthBuffer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Gfx/WorldRenderer.hpp"
#include "Library/ListConstruct.hpp"
#include "Library/ListSort.hpp"
#include "Raw.hpp"
#include "Resource/ModelResource.hpp"
#include "System/Container.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

ActorModel* createActorModel(ModelCreateArg* arg)
{
    void* p6;
    ModelData* modelData;
    H3dMaterialStates* h3dMaterialStates;
    void* fadeModel;
    ActorModel* source = arg->mSource;
    if (!source) {
        modelData = arg->mModelData;
        if (!modelData) {
            ModelResource* modelResource = sModelResourceMgr->find(arg->mPath, -1);
            if (*arg->mName.mStringTop == 0) {
                modelData = modelResource->findModel(arg->mPath);
            } else {
                modelData = modelResource->findModel(arg->mName);
            }
        }
    } else {
        modelData = source->mModelData;
    }
    H3dMaterialStates* materialStates = arg->mMaterialStates;
    if (materialStates) {
        h3dMaterialStates = materialStates;
    } else {
        ActorModel* source2 = arg->mSource;
        h3dMaterialStates = source2 ? source2->mMaterialStates : modelData->mCurrentMaterialStates;
    }
    if (materialStates || (arg->mSharesMaterials && (arg->mFlags & 1) == 0)) {
        if (modelData->mCurrentMaterialStates == h3dMaterialStates) arg->mFlags |= 0x40000000;
    } else {
        void* newMaterialStates = operator new(8, arg->mMaterialHeap, 4);
        if (newMaterialStates) {
            field<s32>(newMaterialStates, 0x0) = 0;
            field<s32>(newMaterialStates, 0x4) = 0;
        }
        h3dMaterialStates = (H3dMaterialStates*)newMaterialStates;
        modelData->createMaterialStates((H3dMaterialStates*)newMaterialStates, arg->mMaterialHeap, arg->mCommandHeap);
    }
    H3dSkeletonState* skeletonState = arg->mSkeletonState;
    if (!skeletonState) {
        void* newSkeletonState = operator new(0x24);
        if (newSkeletonState) {
            field<s32>(newSkeletonState, 0x4) = 0;
            field<s32>(newSkeletonState, 0x8) = 0;
            field<s32>(newSkeletonState, 0xC) = 0;
            field<s32>(newSkeletonState, 0x10) = 0;
            field<s32>(newSkeletonState, 0x14) = 0;
            field<s32>(newSkeletonState, 0x18) = 0;
            field<s32>(newSkeletonState, 0x1C) = 0;
            field<s32>(newSkeletonState, 0x20) = 0;
        }
        skeletonState = (H3dSkeletonState*)newSkeletonState;
        modelData->createSkeletonState((H3dSkeletonState*)newSkeletonState, NULL);
    }
    u8 modelKind = arg->mModelKind;
    void* model = NULL;
    if (modelKind != 0) {
        if (modelKind == 1) {
            void* p5 = operator new(0x178);
            if (!p5) goto L79;
            new (p5) ActorModel();
            p6 = p5;
        } else {
            if (modelKind != 2) goto L7A;
            void* dynamicModel = operator new(0x220);
            if (!dynamicModel) goto L79;
            new (dynamicModel) DynamicMeshModel();
            p6 = dynamicModel;
        }
        model = p6;
        goto L7A;
    }
    fadeModel = operator new(0x190);
    if (fadeModel) {
        new (fadeModel) FadeActorModel();
        model = fadeModel;
        goto L7A;
    }
L79:;
    model = NULL;
L7A:;
    vcall<void>(model, 0x1C, (s32)modelData, (s32)h3dMaterialStates, (s32)skeletonState, (s32)arg);
    vcall<void>(model, 0x10, arg->unk39);
    sWorldRenderer->addModel((ActorModel*)model);
    s32 modelList = field<s32>(model, 0x48);
    sead::ListNode* listNode = (sead::ListNode*)((u8*)model + 0x3C);
    sead::ListNode* listNode2 = (sead::ListNode*)(field<s32>(model, 0x50) + 0xC4);
    if (modelList != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(modelList, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)listNode2;
    listNode2->insertFront(listNode);
    field<s32>(listNode2, 0x8)++;
    return (ActorModel*)model;
}

void OffscreenMgr::add(ModelTexture* texture)
{
    sead::ListNode* listNode = texture ? &texture->mNode : NULL;
    s32 list = field<s32>(listNode, 0xC);
    if (list != 0) {
        field<s32>(listNode, 0xC) = 0;
        listNode->erase();
        field<s32>(list, 0x8)--;
    }
    field<s32>(listNode, 0xC) = (s32)&mRenderers;
    mRenderers.mStartEnd.insertFront(listNode);
    mRenderers.mCount++;
    func_0049F500(&mRenderers, -8, (s32)&comparePointers);
}
