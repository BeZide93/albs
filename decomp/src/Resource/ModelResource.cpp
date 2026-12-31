#include "Resource/H3dHeader.hpp"

#include "Actor/ActorModel.hpp"
#include "Actor/AnimDataMaterials.hpp"
#include "Actor/AnimatorNames.hpp"
#include "Actor/EventPlayerFunctions.hpp"
#include "Actor/Object/MassRupee.hpp"
#include "Actor/Object/ObjPotMagic.hpp"
#include "Actor/Player/PlayerObject.hpp"
#include "Effect/Emitter.hpp"
#include "Field/MapFieldExtra.hpp"
#include "Gfx/ActorModelCullParts.hpp"
#include "Gfx/Billboard.hpp"
#include "Gfx/CullingMgrUnregister.hpp"
#include "Gfx/GfxMemoryMgr.hpp"
#include "Gfx/Graphics.hpp"
#include "Gfx/H3dAnimPrimitive.hpp"
#include "Gfx/H3dAnimType.hpp"
#include "Gfx/H3dCurve.hpp"
#include "Gfx/H3dLutSampler.hpp"
#include "Gfx/H3dMaterialState.hpp"
#include "Gfx/H3dPose.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/LightTables.hpp"
#include "Gfx/MaterialAnim.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Gfx/MosaicCaptureFrames.hpp"
#include "Gfx/NameTree.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/ShaderEntry.hpp"
#include "Heap/Arena.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Heap/VramHeapSet.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Library/CameraActivate.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/GxLowVram.hpp"
#include "Library/LongDivision.hpp"
#include "Library/NngxMemoryFill.hpp"
#include "Library/OsLightEvent.hpp"
#include "Library/ThreadStart.hpp"
#include "Library/VramArea.hpp"
#include "Math/CurveFunctions.hpp"
#include "Math/InvertMatrix34.hpp"
#include "Math/Matrix.hpp"
#include "Math/Vector.hpp"
#include "Math/VectorCalc.hpp"
#include "Menu/MapMgr.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Resource/GameResourceFactory.hpp"
#include "Resource/ModelResource.hpp"
#include "Sound/SoundLink.hpp"
#include "System/Container.hpp"
#include "System/CriticalSectionTypes.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/Startup.hpp"
#include "System/StaticInitializersObjArrow.hpp"
#include "Types.hpp"

void func_0016DAC0();
void func_003CBE60();
extern s32 data_0070BC48;
extern const char* data_00714C58;
extern u8 data_00725F04[];
extern u32 sVramAEnd;
extern u8 data_00725F0C[];
extern u32 sVramAStart;
extern f32 data_0074F6DC;
extern f32 data_0074F6E0;
extern f32 data_0074F6E4;
extern f32 data_0074F6E8;
extern f32 data_0074F6EC;
extern f32 data_0074F6F0;
extern f32 data_0074F6F4;
extern f32 data_0074F6F8;
extern f32 data_0074F6FC;
extern f32 data_0074F700;
extern f32 data_0074F704;
extern f32 data_0074F708;
extern f32 data_0074F70C;
extern f32 data_0074F710;
extern f32 data_0074F714;
extern f32 data_0074F718;
extern f32 data_0074F71C;
extern f32 data_0074F720;
extern f32 data_0074F724;
extern f32 data_0074F728;
extern f32 data_0074F72C;
extern f32 data_0074F730;
extern f32 data_0074F734;
extern f32 data_0074F738;

void AnimData::init(sead::Heap* heap, ModelData* modelData, H3dAnimation* animation)
{
    sead::Heap* usedHeap = heap;
    if (!usedHeap) usedHeap = sead::Heap::getCurrent();
    mAnimation = animation;
    s32 elementNum = animation->mElementNum;
    mBinding.initialize((u16*)usedHeap->tryAlloc(elementNum << 1, 4), elementNum);
    if (animation->mType == cH3dAnimType_Material) {
        s32 elementNum2 = animation->mElementNum;
        s32 i = 0;
        if (elementNum2 != 0) {
            H3dAnimElement** elements = animation->mElements;
            while (elements[i]->mPrimitive != cH3dAnimPrimitive_Texture) {
                i++;
                if ((u32)elementNum2 <= (u32)i) goto L27;
            }
            s32 textureNum = animation->mTextureNum;
            mTextures.initialize((H3dTexture**)usedHeap->tryAlloc(textureNum << 2, 4), textureNum);
        }
    }
L27:;
    if (modelData) {
        mModelData = modelData;
        H3dAnimation* animation2 = mAnimation;
        H3dModel* model = modelData->mModel;
        H3dAnimType type = animation2->mType;
        if (type == cH3dAnimType_Skeletal) {
            mBinding.bindBones(animation2, model);
            return;
        }
        if (type == cH3dAnimType_Material) {
            mBinding.bindMaterials(animation2, model);
            s32 elementNum3 = animation2->mElementNum;
            s32 j = 0;
            if (elementNum3 != 0) {
                H3dAnimElement** elements2 = animation2->mElements;
                while (elements2[j]->mPrimitive != cH3dAnimPrimitive_Texture) {
                    j++;
                    if ((u32)elementNum3 <= (u32)j) goto L56;
                }
                mTextures.bind(animation2, modelData->mH3dResource);
            }
        L56:;
            ::markAnimatedMaterials(animation2, modelData->mCurrentMaterialStates, &mBinding);
            return;
        }
        if (type == cH3dAnimType_Visibility) mBinding.bindMeshes(animation2, model);
    }
}

bool AnimData::bind(ModelData* modelData)
{
    s32 newResult;
    mModelData = modelData;
    H3dAnimation* animation = mAnimation;
    H3dModel* model = modelData->mModel;
    s32 result = 0;
    H3dAnimType type = animation->mType;
    if (type == cH3dAnimType_Skeletal) {
        newResult = mBinding.bindBones(animation, model);
    } else {
        if (type == cH3dAnimType_Material) {
            s32 v4 = mBinding.bindMaterials(animation, model);
            s32 elementNum = animation->mElementNum;
            result = v4;
            s32 i = 0;
            if (elementNum != 0) {
                H3dAnimElement** elements = animation->mElements;
                while (elements[i]->mPrimitive != cH3dAnimPrimitive_Texture) {
                    i++;
                    if ((u32)elementNum <= (u32)i) goto L25;
                }
                mTextures.bind(animation, modelData->mH3dResource);
            }
        L25:;
            ::markAnimatedMaterials(animation, modelData->mCurrentMaterialStates, &mBinding);
            return 1 & ~((u32)result >> 0xF);
        }
        if (type != cH3dAnimType_Visibility) return 1 & ~((u32)result >> 0xF);
        newResult = mBinding.bindMeshes(animation, model);
    }
    result = newResult;
    return 1 & ~((u32)result >> 0xF);
}

void Animator::bind(s32 index, ActorModel* model)
{
    AnimData** resources = mResources;
    if ((u32)mResourceNum > (u32)index) resources = &resources[index];
    (*resources)->bind(model);
}

bool AnimData::bind(ActorModel* model)
{
    s32 newResult;
    s32 result = 0;
    ModelData* modelData = model->mModelData;
    mModelData = modelData;
    H3dMaterialStates* materialStates = model->mMaterialStates;
    H3dAnimation* animation = mAnimation;
    H3dModel* model2 = modelData->mModel;
    H3dAnimType type = animation->mType;
    if (type == cH3dAnimType_Skeletal) {
        newResult = mBinding.bindBones(animation, model2);
    } else {
        if (type == cH3dAnimType_Material) {
            s32 v4 = mBinding.bindMaterials(animation, model2);
            s32 elementNum = animation->mElementNum;
            result = v4;
            s32 i = 0;
            if (elementNum != 0) {
                H3dAnimElement** elements = animation->mElements;
                while (elements[i]->mPrimitive != cH3dAnimPrimitive_Texture) {
                    i++;
                    if ((u32)elementNum <= (u32)i) goto L28;
                }
                mTextures.bind(animation, model2->mResource);
            }
        L28:;
            if (!materialStates) return 1 & ~((u32)result >> 0xF);
            ::markAnimatedMaterials(animation, materialStates, &mBinding);
            return 1 & ~((u32)result >> 0xF);
        }
        if (type != cH3dAnimType_Visibility) return 1 & ~((u32)result >> 0xF);
        newResult = mBinding.bindMeshes(animation, model2);
    }
    result = newResult;
    return 1 & ~((u32)result >> 0xF);
}

AnimData::AnimData()
{
    mAnimation = NULL;
    mModelData = NULL;
    mBinding.mIndices = NULL;
    mBinding.mNum = 0;
    mTextures.mTextures = NULL;
    mTextures.mNum = 0;
}

// Makes the starting state of the model, notes which materials write depth and test alpha, and takes the bounds from the "OBBox" boxes in the file.
void ModelData::init(sead::Heap* heap, ModelResource* resource, H3dResource* h3dResource, H3dModel* model)
{
    s32 corners[24];
    sead::Vector3f vector;
    s32 textureUnitNum;
    H3dBuildResult result;
    s32 r6;
    s32 r7;
    s32 r8;
    ShaderEntry** p3;
    f32 x;
    mModel = model;
    mResource = resource;
    mH3dResource = h3dResource;
    model->mResource = h3dResource;
    textureUnitNum = 3;
    calcModelBufferSizes(mModel, &mBufferSizes, &textureUnitNum);
    ShaderEntry** i = NULL;
    do {
        H3dMaterialStates* states = (H3dMaterialStates*)((u8*)this + (s32)i * 12 + 0xC);
        sead::Heap* current = heap;
        if (!current) current = sead::Heap::getCurrent();
        void* p = current->tryAlloc(mBufferSizes.mMaterialBufferSize, 4);
        void* commandBuffer = current->tryAlloc(mBufferSizes.mCommandBufferSize, 4);
        initMaterialStates(&result, mModel, states, (s32)p, (s32)commandBuffer, &mBufferSizes);
        s32 j = 0;
        if (states->mNum != 0) {
            do {
                s32 v5 = j * 0x11;
                j++;
                s32 v6 = (s32)((u8*)states->mStates + v5 * 20);
                u16 v7 = field<u16>(v6, 0x0);
                if ((v7 & 1) == 0) field<u16>(v6, 0x0) = v7 & ~0x100;
            } while ((u32)states->mNum > (u32)j);
        }
        i = (ShaderEntry**)((u8*)i + 0x1);
        p3 = i;
        field<s32>(states, 0x8) = -1;
    } while ((s32)p3 < 2);
    mCurrentMaterialStates = &mMaterialStates;
    sead::Heap* current3 = heap;
    if (!current3) current3 = sead::Heap::getCurrent();
    void* skeletonBuffer = current3->tryAlloc(mBufferSizes.mSkeletonBufferSize, 4);
    initSkeletonState(&result, mModel, &mSkeletonState, (s32)skeletonBuffer, &mBufferSizes);
    ModelResourceMgr* modelResourceMgr = sModelResourceMgr;
    u16 materialNum = field<u16>(mModel, 0x38);
    if (materialNum > 0) {
        void* p5 = operator new[](materialNum << 2, heap, 4);
        if (p5) {
            mShaderEntries = (ShaderEntry**)p5;
            mShaderEntryNum = materialNum;
        }
    }
    for (s32 k = 0; field<u16>(mModel, 0x38) > (u32)k; k++) {
        ShaderEntry** shaderEntries = (ShaderEntry**)(k * 0xB);
        s32 v13 = mShaderEntryNum;
        s32 v14 = k;
        s32 v15 = field<s32>(mModel->mMaterials, (s32)shaderEntries * 4);
        if ((u32)v13 <= (u32)v14) {
            i = mShaderEntries;
        } else {
            shaderEntries = mShaderEntries;
        }
        H3dShader* h3dShader = (H3dShader*)field<s32>(v15, 0x8);
        if ((u32)v13 > (u32)v14) i = &shaderEntries[k];
        *i = modelResourceMgr->findShaderEntry(h3dShader);
    }
    u16 v16 = field<u16>(mModel, 0x38);
    if (v16 > 0) {
        void* p6 = operator new[](v16, heap, 4);
        if (p6) {
            mIsDepthWriteOff = (bool*)p6;
            mDepthFlagNum = v16;
        }
    }
    s32 depthFlagNum = mDepthFlagNum;
    if (depthFlagNum > 0) {
        s32 v18 = depthFlagNum & 1;
        s32 v19 = 0;
        if (v18 == 1) {
            v19 = 1;
            *mIsDepthWriteOff = true;
        }
        while (v18 < depthFlagNum) {
            v18 += 2;
            mIsDepthWriteOff[v19] = true;
            mIsDepthWriteOff[v19 + 1] = true;
            v19 += 2;
        }
    }
    u16 v20 = field<u16>(mModel, 0x38);
    if (v20 > 0) {
        void* p7 = operator new[](v20, heap, 4);
        if (p7) {
            mIsAlphaTestOn = (bool*)p7;
            mAlphaFlagNum = v20;
        }
    }
    s32 alphaFlagNum = mAlphaFlagNum;
    if (alphaFlagNum > 0) {
        s32 v22 = alphaFlagNum & 1;
        s32 v23 = 0;
        if (v22 == 1) {
            v23 = 1;
            *mIsAlphaTestOn = false;
        }
        while (v22 < alphaFlagNum) {
            v22 += 2;
            mIsAlphaTestOn[v23] = false;
            mIsAlphaTestOn[v23 + 1] = false;
            v23 += 2;
        }
    }
    u16 v24 = field<u16>(mModel, 0x38);
    if (v24 > 0) {
        void* p8 = operator new[](v24 << 2, heap, 4);
        if (p8) {
            mFragmentCommands = (u32**)p8;
            mFragmentCommandNum = v24;
        }
    }
    s32 material = 0;
    if (mDepthFlagNum > 0) {
        do {
            u32** fragmentCommands = mFragmentCommands;
            s32 isDepthWriteOff2 = 1;
            H3dMaterial* materials = mModel->mMaterials;
            s32 v28 = material * 0xB;
            if ((u32)mFragmentCommandNum > (u32)material) fragmentCommands = &fragmentCommands[material];
            s32 isAlphaTestOn2 = 0;
            s32 foundRegisters = isAlphaTestOn2;
            *fragmentCommands = (u32*)field<s32>(field<s32>(materials, v28 * 4), 0xD0);
            s32 v31 = field<s32>(mModel->mMaterials, v28 * 4);
            s32 nextCommand = field<s32>(v31, 0xD0);
            s32 commands = nextCommand;
            s32 commandEnd = nextCommand + (field<s32>(v31, 0xCC) << 2);
            if (nextCommand != commandEnd) {
                s32 commandHeader = field<s32>(commands, 0x4);
                s32 v36 = (u32)(commandHeader << 4) >> 0x18;
                r7 = (u32)r7 >> 16 << 16 | (u16)commandHeader;
                r6 = ((r6 & (-0x10000) | 1 | (u32)(commandHeader << 0xC) >> 0x1C << 8 & 0xFF00) & ~0xFF0000 | v36 << 16 & 0xFF0000) & 0xFFFFFF | (u32)commandHeader >> 0x1F << 0x18;
                nextCommand = commands + (v36 << 2) + 8;
                if ((u32)commandEnd <= (u32)nextCommand) nextCommand = commandEnd;
                r8 = commands;
                if (nextCommand != commandEnd) {
                    s32 v37 = (nextCommand - commands) * 0x20000000;
                    if ((s32)((u32)v37 >> 0x1F) != 0) nextCommand += 4;
                }
            } else {
                r6 &= ~0xFF;
            }
            while ((s8)r6 != 0) {
                s32 reg = (u16)r7;
                if (reg == 0x104) {
                    foundRegisters |= 2;
                    if ((field<s32>(r8, 0x0) & 1) != 0) isAlphaTestOn2 = 1;
                } else if (reg - 0x100 == 7) {
                    foundRegisters |= 1;
                    if ((field<s32>(r8, 0x0) & 0x1000) != 0) isDepthWriteOff2 = 0;
                }
                if (foundRegisters == 3) break;
                if (nextCommand != commandEnd) {
                    r8 = nextCommand;
                    s32 v39 = field<s32>(nextCommand, 0x4);
                    s32 v40 = (u32)(v39 << 4) >> 0x18;
                    r7 = (u32)r7 >> 16 << 16 | (u16)v39;
                    r6 = (((u32)r6 >> 16 << 16 | 1 | (u32)(v39 << 0xC) >> 0x1C << 8 & 0xFF00) & ~0xFF0000 | v40 << 16 & 0xFF0000) & 0xFFFFFF | (u32)v39 >> 0x1F << 0x18;
                    nextCommand = nextCommand + (v40 << 2) + 8;
                    if ((u32)commandEnd <= (u32)nextCommand) nextCommand = commandEnd;
                    if (nextCommand != commandEnd) {
                        s32 v41 = (nextCommand - commands) * 0x20000000;
                        if ((s32)((u32)v41 >> 0x1F) != 0) nextCommand += 4;
                    }
                } else {
                    r6 &= ~0xFF;
                }
            }
            bool* isDepthWriteOff = mIsDepthWriteOff;
            s32 v42 = isDepthWriteOff2;
            if ((u32)mDepthFlagNum > (u32)material) isDepthWriteOff = &isDepthWriteOff[material];
            *isDepthWriteOff = v42;
            bool* isAlphaTestOn = mIsAlphaTestOn;
            s32 v43 = material;
            if ((u32)mAlphaFlagNum > (u32)v43) isAlphaTestOn = &isAlphaTestOn[material];
            material = v43 + 1;
            *isAlphaTestOn = isAlphaTestOn2;
        } while (mDepthFlagNum > material);
    }
    f32 minZ = 3.40282347e38f;
    f32 maxX = -3.40282347e38f;
    s32 hasBounds = 0;
    f32 minX = minZ;
    f32 minY = minZ;
    f32 maxY = maxX;
    f32 maxZ = maxX;
    __aeabi_vec_ctor_nocookie_nodtor(corners, (void*)&constructVector3f, 0xC, 8);
    s32 m = 0;
    if (mModel->mMeshNum != 0) {
        do {
            H3dMesh* mesh = &mModel->mMeshes[m];
            s32 metadata = field<s32>(mesh, 0x34);
            if (metadata == 0) break;
            const char* p10 = data_00714C58;
            s32 boxIndex = ((NameTree*)(metadata + 4))->find(p10, getStringLength(p10));
            if (boxIndex != 0xFFFF) {
                sead::Vector3f* vector3f = (sead::Vector3f*)field<s32>(field<s32>(field<s32>(mesh, 0x34), 0x0), boxIndex * 12 + 0x8);
                copy<3>(&vector, (u8*)vector3f + 0x30);
                if ((data_0070BC48 & 1) == 0 && __cxa_guard_acquire((s32*)&data_0070BC48) != 0) {
                    data_0074F6DC = 1.0f;
                    data_0074F6E0 = 1.0f;
                    data_0074F6E4 = 1.0f;
                    data_0074F6E8 = -1.0f;
                    data_0074F6EC = 1.0f;
                    data_0074F6F0 = 1.0f;
                    data_0074F6F4 = -1.0f;
                    data_0074F6F8 = 1.0f;
                    data_0074F6FC = -1.0f;
                    data_0074F700 = 1.0f;
                    data_0074F704 = 1.0f;
                    data_0074F708 = -1.0f;
                    data_0074F70C = 1.0f;
                    data_0074F710 = -1.0f;
                    data_0074F714 = 1.0f;
                    data_0074F718 = -1.0f;
                    data_0074F71C = -1.0f;
                    data_0074F720 = 1.0f;
                    data_0074F724 = -1.0f;
                    data_0074F728 = -1.0f;
                    data_0074F72C = -1.0f;
                    data_0074F730 = 1.0f;
                    data_0074F734 = -1.0f;
                    data_0074F738 = -1.0f;
                }
                vector.setMul(vector, 0.5f);
                for (s32 n = 0; n < 8; n++) {
                    s32 v50 = n * 3;
                    sead::Vector3f* corner = (sead::Vector3f*)((s32)corners + (v50 << 2));
                    multiplyComponents(corner, (sead::Vector3f*)((v50 << 2) + (s32)&data_0074F6DC), &vector);
                    transformVector(corner, (sead::Matrix33f*)((u8*)vector3f + 0xC), corner);
                    corner->setAdd(*corner, *vector3f);
                }
                s32 v51 = 0;
                do {
                    s32 v52 = v51 * 3;
                    v51++;
                    s32 v53 = (s32)corners + (v52 << 2);
                    f32 x66 = field<f32>(v53, 0x0);
                    f32 x67 = field<f32>(v53, 0x4);
                    if (minX > x66) minX = x66;
                    f32 x68 = field<f32>(v53, 0x8);
                    if (minY > x67) minY = x67;
                    f32 x69 = maxX;
                    if (minZ > x68) minZ = x68;
                    f32 x70 = maxY;
                    if (!(x69 > x66)) maxX = x66;
                    f32 x71 = maxZ;
                    if (!(x70 > x67)) maxY = x67;
                    if (!(x71 > x68)) maxZ = x68;
                } while (v51 < 8);
                hasBounds = 1;
            }
            m++;
        } while ((u32)mModel->mMeshNum > (u32)m);
        if (hasBounds != 0) {
            mBoundCenter.z = (minZ + maxZ) * 0.5f;
            mBoundCenter.x = (minX + maxX) * 0.5f;
            mBoundCenter.y = (minY + maxY) * 0.5f;
            f32 radius = (maxX - minX) * 0.5f;
            f32 halfHeight = (maxY - minY) * 0.5f;
            f32 halfDepth = (maxZ - minZ) * 0.5f;
            if (!(radius > halfHeight)) {
                if (halfHeight > halfDepth) {
                    radius = halfHeight;
                    goto L20B;
                }
            } else if (radius > halfDepth) {
                goto L20B;
            }
            radius = halfDepth;
        L20B:;
            mBoundRadius = radius;
            mBoundMin.x = minX;
            mBoundMin.y = minY;
            mBoundMin.z = minZ;
            mBoundMax.x = maxX;
            mBoundMax.y = maxY;
            mBoundMax.z = maxZ;
        }
    }
}

// The file has moved in memory: makes everything anew that points into it.
void ModelData::onReload(sead::Heap* heap)
{
    for (s32 i = 0; i < 2; i++) {
        s32 materialStates = (s32)((u8*)this + i * 12 + 0xC);
        s32 j = 0;
        field<s32>(materialStates, 0x8) = -1;
        if (field<s32>(materialStates, 0x4) != 0) {
            do {
                s32 v2 = j * 0x11;
                H3dMaterialState* state = (H3dMaterialState*)(field<s32>(materialStates, 0x0) + v2 * 0x14);
                resetMaterialTextures(mModel, (u16)j, state);
                j++;
                state->mFlags |= 0x100;
            } while ((u32)field<s32>(materialStates, 0x4) > (u32)j);
        }
    }
    s32 k = 0;
    if (mFragmentCommandNum > 0) {
        do {
            u32** fragmentCommandNum = (u32**)mFragmentCommandNum;
            H3dMaterial* materials = mModel->mMaterials;
            u32** p = fragmentCommandNum;
            s32 v5 = k;
            s32 v6 = k * 0xB;
            if ((u32)(s32)p > (u32)v5) fragmentCommandNum = mFragmentCommands;
            u32* p2 = *((u32)(s32)p <= (u32)v5 ? mFragmentCommands : &fragmentCommandNum[k]);
            k++;
            field<s32>(field<s32>(materials, v6 * 4), 0xD0) = (s32)p2;
        } while (mFragmentCommandNum > k);
    }
    if (mActorModels.mCount != 0) {
        sead::ListNode* next = mActorModels.mStartEnd.mNext;
        while ((s32)next != (s32)&mActorModels) {
            ((ActorModel*)field<s32>(next, 0x8))->onReload(heap);
            next = next->mNext;
        }
    }
}

ModelData::ModelData()
{
    f32 x;
    mH3dResource = NULL;
    mModel = NULL;
    __aeabi_vec_ctor_nocookie_nodtor(&mMaterialStates, (void*)&func_0016DAC0, 0xC, 2);
    mSkeletonState.mParents = NULL;
    mSkeletonState.mParentNum = 0;
    mSkeletonState.mTransforms = NULL;
    mSkeletonState.mTransformNum = 0;
    mSkeletonState.mMatrices = NULL;
    mSkeletonState.mMatrixNum = 0;
    mSkeletonState.mScales = NULL;
    mSkeletonState.mScaleNum = 0;
    __aeabi_memclr(&mBufferSizes, 0x60);
    mBufferSizes.mMaterialBufferSize = 0;
    mBufferSizes.mCommandBufferSize = 0;
    mBufferSizes.mSkeletonBufferSize = 0;
    mBufferSizes.mMeshBufferSize = 0;
    mBufferSizes.mBoundsBufferSize = 0;
    mBufferSizes.mRunsBufferSize = 0;
    mBufferSizes.mMaterialStateNum = 0;
    mBufferSizes.mMaterialStateSize = 0;
    mBufferSizes.mCommandNum = 0;
    mBufferSizes.mCommandSize = 0;
    mBufferSizes.mParentNum = 0;
    mBufferSizes.mParentSize = 0;
    mBufferSizes.mTransformNum = 0;
    mBufferSizes.mTransformSize = 0;
    mBufferSizes.mMatrixNum = 0;
    mBufferSizes.mMatrixSize = 0;
    mBufferSizes.mScaleNum = 0;
    mBufferSizes.mScaleSize = 0;
    mBufferSizes.mMeshBitNum = 0;
    mBufferSizes.mMeshBitSize = 0;
    mBufferSizes.mCullingNum = 0;
    mBufferSizes.mCullingSize = 0;
    mBufferSizes.mVisibleRunsNum = 0;
    mBufferSizes.mVisibleRunsSize = 0;
    mShaderEntryNum = 0;
    mShaderEntries = NULL;
    mDepthFlagNum = 0;
    mIsDepthWriteOff = NULL;
    mAlphaFlagNum = 0;
    mIsAlphaTestOn = NULL;
    mActorModels.mStartEnd.mNext = &mActorModels.mStartEnd;
    mActorModels.mCount = 0;
    mActorModels.mStartEnd.mPrev = &mActorModels.mStartEnd;
    mBoundCenter = *&sead::Vector3f::zero;
    mBoundRadius = 0.0f;
    mBoundMin.x = 3.40282347e38f;
    mBoundMin.y = 3.40282347e38f;
    mBoundMin.z = 3.40282347e38f;
    mBoundMax.x = -3.40282347e38f;
    mBoundMax.y = -3.40282347e38f;
    mBoundMax.z = -3.40282347e38f;
    mFragmentCommandNum = 0;
    mFragmentCommands = NULL;
}

// Moves the data from video memory to main memory, because its part of video memory is about to be freed.
void ModelResource::reload(sead::Heap* heap)
{
    u32* bankEnd;
    s32 v21;
    s32 v5;
    void* rawExtBuffer;
    if (!mIsInVram) return;
    sead::CriticalSection* criticalSection = &sCullingMgr->mEntryLock;
    criticalSection->lock();
    unbind();
    if (!heap) {
        v5 = 1;
    } else {
        v5 = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    sead::Heap* oldHeap = (sead::Heap*)v5;
    s32 i = 0;
    s32 j = 6;
    sLoadsToVram = false;
    sTextureResource = mTextureResource;
    sLoadingName = mName.mStringTop;
    u8* rawData = mRawData;
    u8* sizes = &rawData[32];
    u8* offsets = &rawData[8];
    do {
        u8* section = (u8*)field<s32>(sizes, 0x0);
        sizes = &sizes[4];
        u8* sectionSize = section;
        if (sectionSize) section = (u8*)field<s32>(offsets, 0x0);
        offsets = &offsets[4];
        if (sectionSize) section = &rawData[(s32)section];
        field<s32>(this, i * 4 + 0xE4) = (s32)section;
        j--;
        i++;
    } while (j != 0);
    mSections.mWork = NULL;
    mSections.mWorkCommands = NULL;
    GfxMemoryMgr* gfxMemoryMgr = sGfxMemoryMgr;
    mRawDataSource = NULL;
    mRawExtSource = NULL;
    mCommandSource = NULL;
    mIsInVram = false;
    mSections.mWork = heap->tryAlloc(field<s32>(rawData, 0x38), 4);
    s32 workCommandBytes = field<s32>(rawData, 0x3C);
    mSections.mWorkCommandSource = heap->tryAlloc(workCommandBytes, 16);
    if (!sLoadsToVram || workCommandBytes == 0 || !gfxMemoryMgr->canAllocate(workCommandBytes, 16)) {
        void* workCommandSource = mSections.mWorkCommandSource;
        mSections.mWorkCommandSource = NULL;
        mSections.mWorkCommands = workCommandSource;
    } else {
        void* workCommandBuffer = gfxMemoryMgr->allocateVram(workCommandBytes, 16, 2);
        void* workCommandSource2 = mSections.mWorkCommandSource;
        mSections.mWorkCommands = workCommandBuffer;
        if (workCommandSource2 && workCommandBuffer) mIsInVram = true;
    }
    if (sLoadsToVram) {
        s32 commandBytes = field<s32>(rawData, 0x28);
        if (commandBytes != 0) {
            bool v12 = gfxMemoryMgr->canAllocate(commandBytes, 16);
            if (v12) {
                void* commands = mSections.mCommands;
                mSections.mCommandSource = commands;
                mCommandSource = commands;
                void* commandBuffer = gfxMemoryMgr->allocateVram(commandBytes, 16, 2);
                mSections.mCommands = commandBuffer;
                if (mSections.mCommandSource && commandBuffer) mIsInVram = true;
            }
            if (!sLoadsToVram) goto L11C;
        }
        s32 isRawDataInVram = 0;
        s32 rawDataBytes = field<s32>(rawData, 0x2C);
        void* rawData2 = mSections.mRawData;
        s32 isInBankA = 0;
        if (rawDataBytes != 0 && rawData2 && gfxMemoryMgr->canAllocate(rawDataBytes, 128)) {
            mRawDataSource = rawData2;
            void* rawDataBuffer = gfxMemoryMgr->allocateVram(rawDataBytes, 128, 2);
            mSections.mRawData = rawDataBuffer;
            if (rawDataBuffer) {
                isRawDataInVram = 1;
                if (((s32&)data_00725F0C & 1) != 0) {
                    bankEnd = &sVramAEnd;
                    if (((s32&)data_00725F04 & 1) != 0) goto LC3;
                } else {
                    s32 v19 = __cxa_guard_acquire((s32*)data_00725F0C);
                    if (v19 == 0) {
                        bankEnd = &sVramAEnd;
                        if (((s32&)data_00725F04 & 1) != 0) goto LC3;
                    } else {
                        sVramAStart = nn::gxlow::getVramStartAddress(0x20000);
                        bankEnd = &sVramAEnd;
                        if (((s32&)data_00725F04 & 1) != 0) goto LC3;
                    }
                }
                v21 = __cxa_guard_acquire((s32*)data_00725F04);
                if (v21 != 0) *bankEnd = nn::gxlow::getVramEndAddress(0x20000);
            LC3:;
                void* rangeStart = (void*)sVramAStart;
                void* rangeEnd = rawDataBuffer;
                if (rangeStart <= rangeEnd) {
                    rangeStart = rawDataBuffer;
                    rangeEnd = (void*)*bankEnd;
                }
                isInBankA = rangeStart > rangeEnd ? 0 : 1;
                mIsInVram = true;
            }
        }
        s32 rawExtBytes = field<s32>(rawData, 0x30);
        s32 canTakeRawExt = 0;
        s32 usesBankA = canTakeRawExt;
        s32 usesAnyBank = canTakeRawExt;
        if (rawExtBytes != 0) {
            if (isRawDataInVram == 0) {
                canTakeRawExt = gfxMemoryMgr->canAllocate(rawExtBytes, 128);
                usesAnyBank = 1;
            } else {
                if (isInBankA == 0) {
                    bool v28 = gfxMemoryMgr->canAllocateA(rawExtBytes, 128);
                    if (v28) goto LEC;
                    bool v30 = gfxMemoryMgr->canAllocateB(rawExtBytes, 128);
                    if (!v30) goto LFE;
                } else {
                    bool v32 = gfxMemoryMgr->canAllocateB(rawExtBytes, 128);
                    if (!v32) {
                        bool v34 = gfxMemoryMgr->canAllocateA(rawExtBytes, 128);
                        if (v34) goto LEC;
                        goto LFE;
                    }
                }
                canTakeRawExt = 1;
                goto LFE;
            LEC:;
                usesBankA = 1;
                canTakeRawExt = usesBankA;
            }
        LFE:;
            void* rawExt = mSections.mRawExt;
            if (rawExt && canTakeRawExt != 0) {
                mRawExtSource = rawExt;
                if (usesAnyBank == 0) {
                    rawExtBuffer = gfxMemoryMgr->allocate(usesBankA != 0 ? 0x20000 : 0x30000, 0x101, 0, rawExtBytes);
                } else {
                    rawExtBuffer = gfxMemoryMgr->allocateVram(rawExtBytes, 128, 2);
                }
                mSections.mRawExt = rawExtBuffer;
                if (rawExtBuffer) mIsInVram = true;
            }
        }
    }
L11C:;
    mH3dResource->init((H3dHeader*)rawData, &mSections);
    s32 k = 0;
    for (;;) {
        H3dResource* h3dResource = mH3dResource;
        H3dContents* contents = h3dResource->mContents;
        if (contents->mModelNum <= (u32)k) break;
        H3dModel* model = contents->mModels[k];
        s32 bindResult = model->bind(h3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
        if ((s32)((u32)bindResult >> 0x1F) != 0) {
            s32 shaderBindResult = model->bind(sModelResourceMgr->mShaderResource->mH3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
            if ((s32)((u32)shaderBindResult >> 0x1F) != 0) {
                s32 secondBindResult = model->bind(sModelResourceMgr->mSecondResource->mH3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
                if ((s32)((u32)secondBindResult >> 0x1F) != 0) {
                    ModelResource* sTextureResource2 = sTextureResource;
                    if (!sTextureResource2) {
                        MapMgr* sMapMgr2 = sMapMgr;
                        if (!sMapMgr2) goto L14D;
                        sTextureResource2 = sMapMgr2->mSharedResource;
                    }
                    if (sTextureResource2) {
                        mTextureResource = sTextureResource2;
                        model->bind(sTextureResource2->mH3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
                    }
                }
            }
        }
    L14D:;
        k++;
    }
    if (mIsInVram) {
        H3dHeader* header = mH3dResource->mHeader;
        sGraphics->lockDrawContext();
        s32 commandSize = header->mCommandSize;
        if (commandSize != 0) {
            void* commandSource = mSections.mCommandSource;
            if (commandSource) {
                void* commands2 = mSections.mCommands;
                if (commands2) nngxAddVramDmaCommand(commandSource, commands2, commandSize);
            }
        }
        s32 rawDataSize = header->mRawDataSize;
        if (rawDataSize != 0) {
            void* rawData3 = mSections.mRawData;
            if (rawData3) {
                void* rawDataSource = mRawDataSource;
                if (rawDataSource) nngxAddVramDmaCommand(rawDataSource, rawData3, rawDataSize);
            }
        }
        s32 rawExtSize = header->mRawExtSize;
        if (rawExtSize != 0) {
            void* rawExt2 = mSections.mRawExt;
            if (rawExt2) {
                void* rawExtSource = mRawExtSource;
                if (rawExtSource) nngxAddVramDmaCommand(rawExtSource, rawExt2, rawExtSize);
            }
        }
        s32 workCommandSize = header->mWorkCommandSize;
        if (workCommandSize != 0) {
            void* workCommandSource3 = mSections.mWorkCommandSource;
            if (workCommandSource3) {
                void* workCommands = mSections.mWorkCommands;
                if (workCommands) nngxAddVramDmaCommand(workCommandSource3, workCommands, workCommandSize);
            }
        }
        sGraphics->unlockDrawContext();
    }
    sLoadingName = "";
    for (s32 m = 0; mModels.mPtrNum > m; m++) {
        ((u32)mModels.mPtrNum > (u32)m ? (ModelData*)mModels.unsafeAt(m) : NULL)->onReload(heap);
    }
    sTextureResource = NULL;
    if ((u32)(s32)oldHeap != (u32)1) sHeapMgr->setCurrentHeap(oldHeap);
    criticalSection->unlock();
}

void ModelResource::doCreate(u8* buffer, u32 size, sead::Heap* heap)
{
    u32* bankEnd;
    s32 v17;
    void* rawExtBuffer;
    ModelData* newModelData;
    H3dAnimation** animationPlace;
    H3dAnimation* animation;
    AnimData* animData_;
    mCleansUpOnDelete = sCleansUpOnDelete;
    void* resource = operator new(0x34, heap, 4);
    if (resource) {
        field<s32>(resource, 0x20) = 0;
        field<s32>(resource, 0x24) = 0;
        field<s32>(resource, 0x28) = 0;
        field<s32>(resource, 0x2C) = 0;
        field<s32>(resource, 0x30) = 0;
    }
    mH3dResource = (H3dResource*)resource;
    mTextureResource = NULL;
    s32 i = 0;
    s32 j = 6;
    u8* sizes = &buffer[32];
    u8* offsets = &buffer[8];
    do {
        u8* section = (u8*)field<s32>(sizes, 0x0);
        sizes = &sizes[4];
        u8* sectionSize = section;
        if (sectionSize) section = (u8*)field<s32>(offsets, 0x0);
        offsets = &offsets[4];
        if (sectionSize) section = &buffer[(s32)section];
        field<s32>(this, i * 4 + 0xE4) = (s32)section;
        j--;
        i++;
    } while (j != 0);
    mSections.mWork = NULL;
    mSections.mWorkCommands = NULL;
    GfxMemoryMgr* gfxMemoryMgr = sGfxMemoryMgr;
    mRawDataSource = NULL;
    mRawExtSource = NULL;
    mCommandSource = NULL;
    mIsInVram = false;
    mSections.mWork = heap->tryAlloc(field<s32>(buffer, 0x38), 4);
    s32 workCommandBytes = field<s32>(buffer, 0x3C);
    mSections.mWorkCommandSource = heap->tryAlloc(workCommandBytes, 16);
    if (!sLoadsToVram || workCommandBytes == 0 || !gfxMemoryMgr->canAllocate(workCommandBytes, 16)) {
        mSections.mWorkCommands = mSections.mWorkCommandSource;
        mSections.mWorkCommandSource = NULL;
    } else {
        void* workCommandBuffer = gfxMemoryMgr->allocateVram(workCommandBytes, 16, 2);
        void* workCommandSource = mSections.mWorkCommandSource;
        mSections.mWorkCommands = workCommandBuffer;
        if (workCommandSource && workCommandBuffer) mIsInVram = true;
    }
    if (sLoadsToVram) {
        s32 commandBytes = field<s32>(buffer, 0x28);
        if (commandBytes != 0) {
            bool v7 = gfxMemoryMgr->canAllocate(commandBytes, 16);
            if (v7) {
                void* commands = mSections.mCommands;
                mSections.mCommandSource = commands;
                mCommandSource = commands;
                void* commandBuffer = gfxMemoryMgr->allocateVram(commandBytes, 16, 2);
                mSections.mCommands = commandBuffer;
                if (mSections.mCommandSource && commandBuffer) mIsInVram = true;
            }
            if (!sLoadsToVram) goto L108;
        }
        s32 rawDataBytes = field<s32>(buffer, 0x2C);
        void* rawData = mSections.mRawData;
        s32 isRawDataInVram = 0;
        void* p8 = (void*)rawDataBytes;
        s32 v12 = 0;
        if ((u32)(s32)p8 != (u32)v12) {
            p8 = rawData;
            v12 = 0;
        }
        s32 isInBankA = isRawDataInVram;
        if ((u32)(s32)p8 != (u32)v12 && gfxMemoryMgr->canAllocate(rawDataBytes, 128)) {
            mRawDataSource = rawData;
            void* rawDataBuffer = gfxMemoryMgr->allocateVram(rawDataBytes, 128, 2);
            mSections.mRawData = rawDataBuffer;
            if (rawDataBuffer) {
                isRawDataInVram = 1;
                if (((s32&)data_00725F0C & 1) != 0) {
                    bankEnd = &sVramAEnd;
                    if (((s32&)data_00725F04 & 1) != 0) goto LB0;
                } else {
                    s32 v15 = __cxa_guard_acquire((s32*)data_00725F0C);
                    if (v15 == 0) {
                        bankEnd = &sVramAEnd;
                        if (((s32&)data_00725F04 & 1) != 0) goto LB0;
                    } else {
                        sVramAStart = nn::gxlow::getVramStartAddress(0x20000);
                        bankEnd = &sVramAEnd;
                        if (((s32&)data_00725F04 & 1) != 0) goto LB0;
                    }
                }
                v17 = __cxa_guard_acquire((s32*)data_00725F04);
                if (v17 != 0) *bankEnd = nn::gxlow::getVramEndAddress(0x20000);
            LB0:;
                void* rangeStart = (void*)sVramAStart;
                void* rangeEnd = rawDataBuffer;
                if (rangeStart <= rangeEnd) {
                    rangeStart = rawDataBuffer;
                    rangeEnd = (void*)*bankEnd;
                }
                isInBankA = rangeStart > rangeEnd ? 0 : 1;
                mIsInVram = true;
            }
        }
        s32 rawExtBytes = field<s32>(buffer, 0x30);
        s32 canTakeRawExt = 0;
        s32 usesBankA = canTakeRawExt;
        s32 usesAnyBank = canTakeRawExt;
        if (rawExtBytes != 0) {
            if (isRawDataInVram == 0) {
                canTakeRawExt = gfxMemoryMgr->canAllocate(rawExtBytes, 128);
                usesAnyBank = 1;
            } else {
                if (isInBankA == 0) {
                    bool v24 = gfxMemoryMgr->canAllocateA(rawExtBytes, 128);
                    if (v24) goto LD8;
                    bool v26 = gfxMemoryMgr->canAllocateB(rawExtBytes, 128);
                    if (!v26) goto LEA;
                } else {
                    bool v28 = gfxMemoryMgr->canAllocateB(rawExtBytes, 128);
                    if (!v28) {
                        bool v30 = gfxMemoryMgr->canAllocateA(rawExtBytes, 128);
                        if (v30) goto LD8;
                        goto LEA;
                    }
                }
                canTakeRawExt = 1;
                goto LEA;
            LD8:;
                usesBankA = 1;
                canTakeRawExt = usesBankA;
            }
        LEA:;
            void* rawExt = mSections.mRawExt;
            if (rawExt && canTakeRawExt != 0) {
                mRawExtSource = rawExt;
                if (usesAnyBank == 0) {
                    rawExtBuffer = gfxMemoryMgr->allocate(usesBankA != 0 ? 0x20000 : 0x30000, 0x101, 0, rawExtBytes);
                } else {
                    rawExtBuffer = gfxMemoryMgr->allocateVram(rawExtBytes, 128, 2);
                }
                mSections.mRawExt = rawExtBuffer;
                if (rawExtBuffer) mIsInVram = true;
            }
        }
    }
L108:;
    mH3dResource->init((H3dHeader*)buffer, &mSections);
    s32 k = 0;
    for (;;) {
        H3dResource* h3dResource = mH3dResource;
        H3dContents* contents = h3dResource->mContents;
        if (contents->mModelNum <= (u32)k) break;
        H3dModel* model = contents->mModels[k];
        s32 bindResult = model->bind(h3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
        if ((s32)((u32)bindResult >> 0x1F) != 0) {
            s32 shaderBindResult = model->bind(sModelResourceMgr->mShaderResource->mH3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
            if ((s32)((u32)shaderBindResult >> 0x1F) != 0) {
                s32 secondBindResult = model->bind(sModelResourceMgr->mSecondResource->mH3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
                if ((s32)((u32)secondBindResult >> 0x1F) != 0) {
                    ModelResource* sTextureResource2 = sTextureResource;
                    if (!sTextureResource2) {
                        MapMgr* sMapMgr2 = sMapMgr;
                        if (!sMapMgr2) goto L139;
                        sTextureResource2 = sMapMgr2->mSharedResource;
                    }
                    if (sTextureResource2) {
                        mTextureResource = sTextureResource2;
                        model->bind(sTextureResource2->mH3dResource, (s32)mSections.mCommandSource, (s32)mSections.mCommands);
                    }
                }
            }
        }
    L139:;
        k++;
    }
    if (mIsInVram) {
        H3dHeader* header = mH3dResource->mHeader;
        sGraphics->lockDrawContext();
        s32 commandSize = header->mCommandSize;
        if (commandSize != 0) {
            void* commandSource = mSections.mCommandSource;
            if (commandSource) {
                void* commands2 = mSections.mCommands;
                if (commands2) nngxAddVramDmaCommand(commandSource, commands2, commandSize);
            }
        }
        s32 rawDataSize = header->mRawDataSize;
        if (rawDataSize != 0) {
            void* rawData2 = mSections.mRawData;
            if (rawData2) {
                void* rawDataSource = mRawDataSource;
                if (rawDataSource) nngxAddVramDmaCommand(rawDataSource, rawData2, rawDataSize);
            }
        }
        s32 rawExtSize = header->mRawExtSize;
        if (rawExtSize != 0) {
            void* rawExt2 = mSections.mRawExt;
            if (rawExt2) {
                void* rawExtSource = mRawExtSource;
                if (rawExtSource) nngxAddVramDmaCommand(rawExtSource, rawExt2, rawExtSize);
            }
        }
        s32 workCommandSize = header->mWorkCommandSize;
        if (workCommandSize != 0) {
            void* workCommandSource2 = mSections.mWorkCommandSource;
            if (workCommandSource2) {
                void* workCommands = mSections.mWorkCommands;
                if (workCommands) nngxAddVramDmaCommand(workCommandSource2, workCommands, workCommandSize);
            }
        }
        sGraphics->unlockDrawContext();
    }
    H3dContents* contents2 = mH3dResource->mContents;
    u16 materialAnimNum = contents2->mMaterialAnimNum;
    u16 skeletalAnimNum = contents2->mSkeletalAnimNum;
    u16 modelNum = contents2->mModelNum;
    s32 animNum = skeletalAnimNum + materialAnimNum + contents2->mVisibilityAnimNum;
    if (modelNum != 0) sead::allocatePtrArrayBuffer((sead::PtrArrayImpl*)&mModels, modelNum, heap, 4);
    if (animNum != 0) sead::allocatePtrArrayBuffer(&mAnims, animNum, heap, 4);
    void* firstModelData = NULL;
    void* modelIndex = firstModelData;
    if (modelNum != 0) {
        do {
            newModelData = new (heap, 4) ModelData();
            H3dResource* h3dResource2 = mH3dResource;
            (newModelData)->init(heap, this, h3dResource2, h3dResource2->mContents->mModels[(s32)modelIndex]);
            s32 ptrNum = mModels.mPtrNum;
            contents2 = (H3dContents*)&mModels;
            if (ptrNum < mModels.mPtrNumMax) {
                field<s32>(contents2->unk8, ptrNum * 4) = (s32)newModelData;
                contents2->mModels = (H3dModel**)((u8*)contents2->mModels + 0x1);
            }
            if (!firstModelData) firstModelData = newModelData;
            modelIndex = (u8*)modelIndex + 0x1;
        } while ((u32)(s32)modelIndex < (u32)modelNum);
    }
    for (s32 m = 0; (u32)m < (u32)animNum; m++) {
        if ((u32)m >= skeletalAnimNum) {
            if ((u32)m >= (u32)(skeletalAnimNum + materialAnimNum)) {
                animation = mH3dResource->mContents->mVisibilityAnims[m + skeletalAnimNum * -1 + materialAnimNum * -1];
                goto L1C8;
            }
            animationPlace = &mH3dResource->mContents->mMaterialAnims[m + skeletalAnimNum * -1];
        } else {
            animationPlace = &mH3dResource->mContents->mSkeletalAnims[m];
        }
        animation = *animationPlace;
    L1C8:;
        animData_ = new (heap, 4) AnimData();
        (animData_)->init(heap, (ModelData*)firstModelData, animation);
        contents2 = (H3dContents*)&mAnims;
        H3dModel** models2 = contents2->mModels;
        if ((s32)models2 < field<s32>(contents2, 0x4)) {
            field<s32>(contents2->unk8, (s32)models2 * 4) = (s32)animData_;
            contents2->mModels = (H3dModel**)((u8*)contents2->mModels + 0x1);
        }
    }
}

ModelResource::ModelResource()
    : sead::IDisposer(NULL, sead::HeapNullOption_UseCurrentHeap)
{
    field<s32>(this, 0x24) = (s32)data_006F5B80;
    mLevel = 7;
    mArchive = 0xFF;
    mH3dResource = NULL;
    mModels.mPtrNum = 0;
    mModels.mPtrNumMax = 0;
    mModels.ptrs() = NULL;
    mAnims.mPtrNum = 0;
    mAnims.mPtrNumMax = 0;
    mAnims.mPtrs = NULL;
    mTextureResource = NULL;
    mSections.mCommandSource = NULL;
    mSections.mWorkCommandSource = NULL;
    unk10C = 0;
    mIsInVram = false;
    mCleansUpOnDelete = false;
}

ModelResource::~ModelResource()
{
    if (mCleansUpOnDelete) mH3dResource->unbind();
}

void H3dShaderProgram::init(ShaderBinaryHeader* binary, s32 vertexProgram, s32 geometryProgram, void* buffer)
{
    s32 i = 0;
    s32 position = (s32)((u8*)binary + 0x8);
    s32 programNum = (u8)binary->mProgramNum;
    mProgramNum = programNum;
    mVertexBools = i;
    mGeometryBools = i;
    if (programNum != 0) {
        do {
            s32 offset = field<s32>(position, 0x0);
            position += 4;
            s32 v4 = (s32)((u8*)this + i * 4);
            programNum--;
            i++;
            field<s32>(v4, 0x10) = (s32)((u8*)binary + offset);
        } while (programNum != 0);
    }
    mCode = (u32*)(field<s32>(position, 0x8) + position);
    mCodeNum = field<s32>(position, 0xC);
    s32 v5 = field<s32>(position, 0x10);
    mSwizzleNum = field<s32>(position, 0x14);
    s32 swizzles = v5 + position;
    assignBuffer(buffer);
    s32 swizzleNum = mSwizzleNum;
    if (swizzleNum != 0) {
        s32 j = 0;
        do {
            s32 swizzle = field<s32>(swizzles, 0x0);
            swizzles += 8;
            swizzleNum--;
            mSwizzles[j] = swizzle;
            j++;
        } while (swizzleNum != 0);
    }
    u8 primitiveMode = mPrimitiveMode;
    writeConstantCommands();
    calcCommandOffsets();
    mVertexProgram = vertexProgram;
    mGeometryProgram = geometryProgram;
    s32* outputIndices = mOutputIndices;
    s32 outputIndex = 0;
    s32 outputOffset = outputIndex;
    mOutputIndex = outputIndices[geometryProgram + 1] + outputIndices[vertexProgram + 1];
    if (geometryProgram >= 0) mPrimitiveMode = 3;
    s32 program = outputIndex;
    if (mProgramNum != 0) {
        do {
            if (!mPrograms[program]->mIsGeometry) {
                mGeometryProgram = -1;
                writeOutputCommands(&mOutputCommands[outputOffset], program, -1);
                s32 outputCommandNums = mOutputCommandNums[outputIndex];
                outputIndex = (u8)(outputIndex + 1);
                outputOffset += outputCommandNums;
                for (s32 k = 0; mProgramNum > (u32)k; k++) {
                    if (mPrograms[k]->mIsGeometry) {
                        mGeometryProgram = k;
                        writeOutputCommands(&mOutputCommands[outputOffset], program, k);
                        s32 outputCommandNums2 = mOutputCommandNums[outputIndex];
                        outputIndex = (u8)(outputIndex + 1);
                        outputOffset += outputCommandNums2;
                    }
                }
            }
            program++;
        } while (mProgramNum > (u32)program);
    }
    mGeometryProgram = geometryProgram;
    if (geometryProgram < 0) mPrimitiveMode = primitiveMode;
}

void H3dShaderProgram::assignBuffer(void* buffer)
{
    s32 commandNum = 0;
    s32 program = commandNum;
    s32 swizzleNum = mSwizzleNum;
    mSwizzles = (u32*)buffer;
    u8 programNum = mProgramNum;
    s32 v3 = (s32)((u8*)buffer + swizzleNum * 4);
    mConstantCommandNums = (s32*)v3;
    s32 v4 = v3 + (programNum << 2);
    mConstantCommands = (u32*)v4;
    if (programNum != 0) {
        do {
            ShaderProgramHeader* programs = mPrograms[program];
            s32 constantNum = programs->mConstantNum;
            s32 constants = (s32)((u8*)programs + programs->mConstantOffset);
            for (s32 i = 0; (u32)constantNum > (u32)i; i++) {
                u16 constantType = field<u16>(constants, i * 20);
                if (constantType != 0) {
                    if (constantType == 1) {
                        commandNum += 2;
                    } else if (constantType == 2) {
                        commandNum += 6;
                    }
                }
            }
            v4 = v4 + (commandNum << 2);
            mConstantCommandNums[program] = commandNum;
            program = (u8)(program + 1);
            commandNum = 0;
        } while (mProgramNum > (u32)program);
    }
    s32 v7 = 0;
    mGeometryProgramNum = v7;
    u8 programNum2 = mProgramNum;
    if (programNum2 != 0) {
        do {
            ShaderProgramHeader* programs2 = mPrograms[v7];
            v7 = (u8)(v7 + 1);
            mGeometryProgramNum += programs2->mIsGeometry;
        } while (programNum2 > (u32)v7);
    }
    mOutputCommandNums = (s32*)v4;
    s32 geometryProgramNum = mGeometryProgramNum;
    s32 outputIndex = 0;
    s32 vertexProgram = outputIndex;
    s32 outputNum = (programNum2 - geometryProgramNum) * (geometryProgramNum + 1);
    if (programNum2 != 0) {
        do {
            if (!mPrograms[vertexProgram]->mIsGeometry) {
                s32 j = 0;
                mOutputCommandNums[outputIndex] = 0x26;
                s32 programNum3 = mProgramNum;
                outputIndex = (u8)(outputIndex + 1);
                do {
                    ShaderProgramHeader* programs3 = mPrograms[j];
                    if (programs3->mIsGeometry) {
                        mOutputCommandNums[outputIndex] = programs3->mGeometryMode == 1 ? 0x32 : 0x30;
                        outputIndex = (u8)(outputIndex + 1);
                    }
                    programNum3--;
                    j++;
                } while (programNum3 > 0);
            }
            vertexProgram = (u8)(vertexProgram + 1);
        } while (mProgramNum > (u32)vertexProgram);
    }
    s32 position = v4 + (outputNum << 2);
    mOutputCommands = (u32*)position;
    if (outputNum != 0) {
        s32* p = &mOutputCommandNums[-1];
        if ((outputNum & 1) != 0) {
            s32 p2 = p[1];
            p = &p[1];
            position = position + (p2 << 2);
        }
        s32 v13 = (u32)(outputNum << 0x17) >> 0x18;
        s32 v12 = outputNum & 1;
        s32 v14 = v13;
        while (v14 != 0) {
            s32 p4 = p[1];
            s32 p3 = p[2];
            v13 = (u8)(v13 - 1);
            v12 = (v12 != 0);
            v14 = v13;
            p = &p[2];
            position = position + (p4 << 2) + (p3 << 2);
        }
    }
    mConstantCommandOffsets = (s32*)position;
    u8 programNum4 = mProgramNum;
    s32 v15 = position + (programNum4 << 2);
    mOutputIndices = (s32*)v15;
    mOutputCommandOffsets = (s32*)(v15 + (programNum4 << 2) + 4);
}

// Works out which registers of the shader hold position, color and texture coordinates.
u32* H3dShaderProgram::writeOutputCommands(u32* commands, s32 vertexProgram, s32 geometryProgram)
{
    s32 b2b0[159];
    s32 v6;
    s32 outputNum;
    u32* p8;
    u32* p7;
    s32 v = vertexProgram;
    s32 v2 = mGeometryProgram;
    b2b0[149] = 0;
    if (v2 >= 0) {
        v = geometryProgram;
        b2b0[149] = 1;
    }
    b2b0[130] = 0;
    s32 clockMask = 0;
    b2b0[148] = 0;
    b2b0[150] = 0;
    s32 v4 = b2b0[149];
    b2b0[140] = 0;
    b2b0[151] = (s32)((u8*)this + vertexProgram * 4);
    ShaderProgramHeader* programs = mPrograms[v];
    b2b0[141] = (s32)programs;
    if (v4 != 0) {
        bool v5 = programs->mMergesOutputs;
        programs = (ShaderProgramHeader*)b2b0[141];
        if (v5) {
            s32 v9 = 0;
            s32 outputOffset = programs->mOutputOffset;
            s32 v10 = v9;
            b2b0[146] = field<s32>(b2b0[151], 0x10);
            b2b0[143] = b2b0[141] + outputOffset;
            s32 v11 = b2b0[146];
            b2b0[138] = v11 + field<s32>(v11, 0x28);
            s32 v12 = v9;
            if (field<s32>(b2b0[141], 0x2C) != 0) {
                do {
                    s32 v13 = b2b0[143] + (v12 << 3);
                    u16 v14 = field<u16>(v13, 0x0);
                    if (v14 < 9 && v14 != 7) {
                        s32 v15 = field<s32>(b2b0[146], 0x2C);
                        if (v15 != 0) {
                            s32 v16 = b2b0[138];
                            s32 i = 0;
                            s32 v17 = v16 + (v12 << 3);
                            b2b0[144] = lsl(1, v12);
                            do {
                                u16 v18 = field<u16>(v17, 0x0);
                                if (v18 < 9 && v18 != 7) {
                                    u16 v19 = field<u16>(v13, 0x0);
                                    if (v19 == field<u16>(v16, 0x0)) {
                                        s32 v20 = b2b0[140];
                                        v10 |= lsl(1, i);
                                        s32 v21 = (s32)&b2b0[v20 * 2 + 2];
                                        field<u16>(v21, 0x0) = v19;
                                        field<u16>(v21, 0x2) = v20;
                                        u16 v22 = field<u16>(v13, 0x4);
                                        v9 |= b2b0[144];
                                        b2b0[140]++;
                                        field<u16>(v21, 0x4) = v22;
                                    }
                                }
                                v15--;
                                v16 += 8;
                                i++;
                            } while (v15 != 0);
                        }
                    }
                    v12++;
                } while ((u32)field<s32>(b2b0[141], 0x2C) > (u32)v12);
            }
            s32 v23 = field<s32>(b2b0[141], 0x2C);
            if (v23 != 0) {
                s32 v24 = b2b0[143];
                s32 j = 0;
                s32 v25 = v24 + 4;
                do {
                    if ((v9 & lsl(1, j)) == 0) {
                        u16 v26 = field<u16>(v24, 0x0);
                        if (v26 < 9 && v26 != 7) {
                            s32 v27 = b2b0[140];
                            s32 v28 = (s32)&b2b0[v27 * 2 + 2];
                            b2b0[140] = v27 + 1;
                            field<u16>(v28, 0x0) = v26;
                            field<u16>(v28, 0x2) = v27;
                            field<u16>(v28, 0x4) = field<u16>(v25, 0x0);
                        }
                    }
                    v23--;
                    v24 += 8;
                    v25 += 8;
                    j++;
                } while (v23 != 0);
            }
            s32 v29 = field<s32>(b2b0[146], 0x2C);
            if (v29 == 0) goto LBC;
            s32 v30 = b2b0[138];
            s32 k = 0;
            s32 v31 = v30 + 4;
            for (;;) {
                if ((v10 & lsl(1, k)) == 0) {
                    u16 v32 = field<u16>(v30, 0x0);
                    if (v32 < 9 && v32 != 7) {
                        s32 v33 = b2b0[140];
                        s32 v34 = (s32)&b2b0[v33 * 2 + 2];
                        b2b0[140] = v33 + 1;
                        field<u16>(v34, 0x0) = v32;
                        field<u16>(v34, 0x2) = v33;
                        field<u16>(v34, 0x4) = field<u16>(v31, 0x0);
                    }
                }
                v29--;
                v30 += 8;
                v31 += 8;
                k++;
                if (v29 == 0) goto LBC;
            }
        }
    }
    v6 = (s32)((u8*)programs + programs->mOutputOffset);
    outputNum = programs->mOutputNum;
    if (outputNum != 0) {
        s32* p = (s32*)(v6 - 8);
        s32* p2 = (s32*)b2b0;
        if ((outputNum & 1) != 0) {
            s32* p3 = &p2[2];
            s32* p4 = &p[2];
            p2 = p3;
            p = p4;
            copyTwoWords(p3, p4);
        }
        s32 v7 = field<s32>(b2b0[141], 0x2C);
        s32 v8 = (u32)v7 >> 1;
        if (v8 != 0) {
            do {
                copyTwoWords(&p2[2], &p[2]);
                s32* p5 = &p2[4];
                s32* p6 = &p[4];
                p2 = p5;
                p = p6;
                copyTwoWords(p5, p6);
                v8--;
            } while (v8 != 0);
        }
    }
    b2b0[140] = field<s32>(b2b0[141], 0x2C);
LBC:;
    for (s32 m = 0; m < 7; m++) {
        s32 n = 0;
        b2b0[m + 131] = 0x1F1F1F1F;
        if (b2b0[140] > 0) {
            do {
                s32 v35 = (s32)&b2b0[n * 2 + 2];
                s32 v36 = 0;
                u16 componentMask = field<u16>(v35, 0x4);
                u16 outputKind = field<u16>(v35, 0x0);
                u16 outputRegister = field<u16>(v35, 0x2);
                s32 component = v36;
                while (outputRegister == m && component < 4) {
                    if ((componentMask & lsl(1, component)) != 0) {
                        s32 semantic = 0x1F;
                        switch (outputKind) {
                        case 0:
                            semantic = v36;
                            v36++;
                            if (v36 != 2) goto L105;
                            clockMask |= 1;
                            goto L105;
                        case 1:
                            clockMask |= 0x1000000;
                            semantic = v36 + 4;
                            break;
                        case 2:
                            clockMask |= 2;
                            semantic = v36 + 8;
                            break;
                        case 3:
                            if ((u32)v36 < 2) {
                                semantic = v36 + 0xC;
                                v36++;
                            }
                            clockMask |= 0x100;
                            b2b0[148] = 1;
                            goto L105;
                        case 4:
                            semantic = 16;
                            clockMask |= 0x10000;
                            b2b0[148] = 1;
                            goto L105;
                        case 5:
                            if ((u32)v36 < 2) {
                                semantic = v36 + 0xE;
                                v36++;
                            }
                            clockMask |= 0x200;
                            b2b0[148] = 1;
                            goto L105;
                        case 6:
                            if ((u32)v36 < 2) {
                                semantic = v36 + 0x16;
                                v36++;
                            }
                            clockMask |= 0x400;
                            b2b0[148] = 1;
                            goto L105;
                        case 8:
                            if ((u32)v36 < 3) {
                                semantic = v36 + 0x12;
                                v36++;
                            }
                            clockMask |= 0x1000000;
                            goto L105;
                        case 7: default:
                            goto L105;
                        }
                        v36++;
                    L105:;
                        b2b0[m + 131] = lsl(semantic, component << 3) | b2b0[m + 131] & ~lsl(0xFF, component << 3);
                    }
                    component++;
                }
                n++;
            } while (b2b0[140] > n);
            if (b2b0[m + 131] != 0x1F1F1F1F) {
                b2b0[130]++;
                b2b0[150] |= lsl(1, m);
            }
        }
    }
    if (b2b0[149] == 0) {
        *commands = 0;
        commands[1] = 0x80229;
        commands[2] = 0;
        s32 v42 = b2b0[130];
        commands[3] = 0x10253;
        s32 v43 = 0xF02BA - ((s32)0xA0000000 >> 0x1D);
        commands[4] = (s32)(s32)0xA0000000;
        commands[5] = 0xB0289;
        s32 v44 = v43 - ((s32)0xA0000000 >> 0x1F) - 0x6C;
        commands[6] = field<s32>(field<s32>(b2b0[151], 0x10), 0x8) | 0x7FFF0000;
        commands[7] = 0xF02BA;
        commands[8] = b2b0[150];
        commands[9] = v43;
        commands[10] = v42 - 1;
        commands[11] = v43 - 0x6C;
        commands[12] = 0;
        commands[13] = v44;
        commands[14] = v42 - 1;
        commands[15] = v44 - 8;
        p7 = &commands[15];
    } else {
        s32 v45 = 0;
        s32 v46 = field<s32>(b2b0[151], 0x10);
        b2b0[6] = 0;
        b2b0[27] = 0;
        s32 v47 = field<s32>(v46, 0x28) + v46;
        b2b0[7] = field<s32>(v46, 0x2C);
        do {
            s32 v48 = 0;
            b2b0[v45 + 8] = 0x1F1F1F1F;
            if (b2b0[7] != 0) {
                do {
                    s32 v49 = v47 + (v48 << 3);
                    s32 v50 = 0;
                    u16 v51 = field<u16>(v49, 0x2);
                    s32 v52 = v50;
                    while (v51 == v45 && v52 < 4) {
                        if ((field<u16>(v49, 0x4) & lsl(1, v52)) != 0) {
                            s32 v53 = 0x1F;
                            switch (field<u16>(v49, 0x0)) {
                            case 0:
                                v53 = v50;
                                v50++;
                                goto L168;
                            case 1:
                                v53 = v50 + 4;
                                break;
                            case 2:
                                v53 = v50 + 8;
                                break;
                            case 3:
                                if ((u32)v50 >= 2) goto L168;
                                v53 = v50 + 0xC;
                                break;
                            case 4:
                                v53 = 16;
                                goto L168;
                            case 5:
                                if ((u32)v50 >= 2) goto L168;
                                v53 = v50 + 0xE;
                                break;
                            case 6:
                                if ((u32)v50 >= 2) goto L168;
                                v53 = v50 + 0x16;
                                break;
                            case 8:
                                if ((u32)v50 >= 3) goto L168;
                                v53 = v50 + 0x12;
                                break;
                            case 9:
                                v53 = 0xFF;
                                goto L168;
                            case 7: default:
                                goto L168;
                            }
                            v50++;
                        L168:;
                            b2b0[v45 + 8] = lsl(v53, v52 << 3) | b2b0[v45 + 8] & ~lsl(0xFF, v52 << 3);
                        }
                        v52++;
                    }
                    v48++;
                } while ((u32)b2b0[7] > (u32)v48);
                if (b2b0[v45 + 8] != 0x1F1F1F1F) {
                    b2b0[6]++;
                    b2b0[27] |= lsl(1, v45);
                }
            }
            v45++;
        } while (v45 < 16);
        s32 v54 = (s32)((u8*)this + geometryProgram * 4);
        s32 geometryMode = field<u8>(field<s32>(v54, 0x10), 0x14);
        if (geometryMode == 1) {
            *commands = (s32)(s32)0x80000000;
            p8 = &commands[1];
        } else {
            *commands = 0;
            p8 = &commands[1];
        }
        *p8 = 0xA0229;
        p8[1] = 0;
        p8[2] = 0x30253;
        s32 v56 = b2b0[6] - 1;
        p8[3] = (geometryMode == 0 ? 0 : 0x100) | v56 | 0x8000000;
        p8[4] = 0xB0289;
        p8[5] = field<s32>(field<s32>(v54, 0x10), 0x8) | 0x7FFF0000;
        p8[6] = 0xF028A;
        p8[7] = b2b0[150];
        p8[8] = 0xF028D;
        p8[9] = field<s32>(field<s32>(b2b0[151], 0x10), 0x8) | 0x7FFF0000;
        p8[10] = 0xF02BA;
        p8[11] = b2b0[27];
        p8[12] = 0xF02BD;
        p8[13] = v56;
        p8[14] = 0xF0251;
        p8[15] = 0x76543210;
        p8[16] = 0xF028B;
        p8[17] = (s32)(s32)0xFEDCBA98;
        p8[18] = 0xF028C;
        u32* p9 = &p8[19];
        if (geometryMode == 1) {
            u8 v57 = field<u8>(field<s32>(v54, 0x10), 0x16);
            if (v57 != 0) {
                *p9 = v57 - 1;
                p9[1] = 0x10254;
                p9 = &p9[2];
            }
        } else if (geometryMode == 2) {
            s32 v58 = field<s32>(v54, 0x10);
            geometryMode = 0x1000002 | field<u8>(v58, 0x15) << 16 | (b2b0[6] << 0xC) - 0x1000 | (field<u8>(v58, 0x17) << 8) - 0x100;
        }
        *p9 = geometryMode;
        p9[1] = 0xF0252;
        p9[2] = v56;
        p9[3] = 0xF024A;
        p7 = &p9[3];
    }
    p7[1] = b2b0[130] - 1;
    s32 v59 = 0;
    p7[2] = 0x1025E;
    s32 v60 = 3;
    p7[3] = b2b0[130];
    p7[4] = 0xF004F;
    u32* p10 = &p7[5];
    s32 v61 = b2b0[131];
    s32 v62 = (s32)&b2b0[130];
    do {
        s32 v63 = field<s32>(v62, 0x8);
        v62 += 8;
        if (v61 != 0x1F1F1F1F) {
            *p10 = v61;
            s32 v64 = v59 + 0x50 | 0xF0000;
            v59++;
            p10[1] = v64;
            p10 = &p10[2];
        }
        v61 = field<s32>(v62, 0x4);
        if (v63 != 0x1F1F1F1F) {
            *p10 = v63;
            s32 v65 = v59 + 0x50 | 0xF0000;
            v59++;
            p10[1] = v65;
            p10 = &p10[2];
        }
        v60--;
    } while (v60 != 0);
    s32 v66 = b2b0[137];
    if (v66 != 0x1F1F1F1F) {
        *p10 = v66;
        s32 v67 = v59 + 0x50 | 0xF0000;
        v59++;
        p10[1] = v67;
        p10 = &p10[2];
    }
    s32 v68 = 7 - v59;
    if (v68 > 0) {
        s32 v69 = 0;
        s32 v70 = (s32)&b2b0[v59 + 130];
        u32* p11 = &p10[-2];
        if ((v68 & 1) != 0) {
            s32 v71 = field<s32>(v70, 0x4);
            v70 += 4;
            p11[2] = v71;
            p11[3] = v59 + 0x50 | 0xF0000;
            v69 = 1;
            p11 = &p11[2];
        }
        s32 v72 = v68 >> 1;
        if (v72 != 0) {
            do {
                p11[2] = field<s32>(v70, 0x4);
                p11[3] = v59 + v69 + 0x50 | 0xF0000;
                s32 v73 = field<s32>(v70, 0x8);
                v70 += 8;
                v72--;
                p11[4] = v73;
                p11[5] = v59 + v69 + 0x51 | 0xF0000;
                v69 += 2;
                p11 = &p11[4];
            } while (v72 != 0);
        }
        p10 = &p10[-v59 * 2 + 14];
    }
    *p10 = b2b0[148];
    p10[1] = 0xF0064;
    s32 v74 = b2b0[149];
    p10[2] = clockMask;
    p10[3] = 0xF0064 | 0xF0064 >> 16;
    u32* p12 = &p10[4];
    if (v74 != 0) {
        *p12 = 0;
        p12[1] = 0x8025E;
        p12 = &p12[2];
    }
    return p12;
}

void H3dShaderProgram::calcCommandOffsets()
{
    s32 v;
    *mConstantCommandOffsets = 0;
    u8 programNum = mProgramNum;
    if (programNum <= 1) {
        v = 0;
    } else {
        v = 1 & ~programNum;
        if (v == 1) mConstantCommandOffsets[1] = *mConstantCommandNums;
    }
    s32 v2 = v + 1;
    while (mProgramNum > v2) {
        s32* constantCommandOffsets = mConstantCommandOffsets;
        s32 v3 = (v2 << 2) - 4;
        s32 v4 = (v2 << 2) + 4;
        s32 v5 = field<s32>(constantCommandOffsets, v3) + field<s32>(mConstantCommandNums, v3);
        constantCommandOffsets[v2] = v5;
        s32 constantCommandNums = mConstantCommandNums[v2];
        v2 += 2;
        field<s32>(mConstantCommandOffsets, v4) = v5 + constantCommandNums;
    }
    s32 geometryIndex = 1;
    s32 vertexIndex = 0;
    *mOutputIndices = 0;
    s32 program = geometryIndex;
    if ((u32)(mProgramNum + 1) > 1) {
        do {
            s32* outputIndices = mOutputIndices;
            if (field<u8>(field<s32>(this, program * 4 + 0xC), 0x6) == 0) {
                outputIndices[program] = vertexIndex;
                vertexIndex = (u8)(mGeometryProgramNum + vertexIndex + 1);
            } else {
                s32 v9 = geometryIndex;
                geometryIndex = (u8)(geometryIndex + 1);
                outputIndices[program] = v9;
            }
            program++;
        } while ((u32)(mProgramNum + 1) > (u32)program);
    }
    s32 geometryProgramNum = mGeometryProgramNum;
    s32 v10 = mProgramNum - geometryProgramNum;
    *mOutputCommandOffsets = 0;
    s32 outputNum = v10 * (geometryProgramNum + 1);
    if ((u32)outputNum > 1) {
        s32 v12 = 1 & ~outputNum;
        if (v12 == 1) mOutputCommandOffsets[1] = *mOutputCommandNums;
        s32 v13 = v12 + 1;
        while ((u32)v13 < (u32)outputNum) {
            s32* outputCommandOffsets = mOutputCommandOffsets;
            s32 v14 = (v13 << 2) - 4;
            s32 v15 = (v13 << 2) + 4;
            s32 v16 = field<s32>(outputCommandOffsets, v14) + field<s32>(mOutputCommandNums, v14);
            outputCommandOffsets[v13] = v16;
            s32 outputCommandNums = mOutputCommandNums[v13];
            v13 += 2;
            field<s32>(mOutputCommandOffsets, v15) = v16 + outputCommandNums;
        }
    }
}

u32* writeShaderPrologue(u32* commands, bool isGeometryUsed, s32 mode)
{
    *commands = !isGeometryUsed ? mode << 8 : 0x300;
    commands[1] = 0x2025E;
    commands[2] = 0;
    s32 i = 5;
    commands[3] = 0x900251;
    u32* p = &commands[3];
    do {
        i--;
        p[1] = (s32)(s32)0xEAD0FEAD;
        p[2] = (s32)(s32)0xEAD0FEAD;
        p = &p[2];
    } while (i != 0);
    u32* p2 = &commands[(0xA & 1) * -1 + 14];
    *p2 = 0;
    p2[1] = 0x1D00200;
    s32 j = 0xF;
    u32* p3 = &p2[1];
    do {
        j--;
        p3[1] = (s32)(s32)0xEAD0FEAD;
        p3[2] = (s32)(s32)0xEAD0FEAD;
        p3 = &p3[2];
    } while (j != 0);
    u32* p4 = &p2[(0x1E & 1) * -1 + 32];
    *p4 = isGeometryUsed ? 2 : 0;
    p4[1] = 0x10229;
    p4[2] = 0;
    p4[3] = 0x1D00200;
    s32 k = 0xF;
    u32* p5 = &p4[3];
    do {
        k--;
        p5[1] = (s32)(s32)0xEAD0FEAD;
        p5[2] = (s32)(s32)0xEAD0FEAD;
        p5 = &p5[2];
    } while (k != 0);
    u32* p6 = &p4[(0x1E & 1) * -1 + 34];
    *p6 = isGeometryUsed;
    p6[1] = 0x10244;
    return &p6[2];
}

void H3dShaderProgram::writeConstantCommands()
{
    u32* p3;
    s32 offset = 0;
    s32 program = offset;
    if (mProgramNum > 0) {
        do {
            ShaderProgramHeader* programs = mPrograms[program];
            s32 floatRegister = 0x2C0;
            u32* commands = &mConstantCommands[offset];
            s32 intRegister = floatRegister - 0xF;
            u32* bools = &mVertexBools;
            if (programs->mIsGeometry) {
                floatRegister = 0x290;
                intRegister = floatRegister - 0xF;
                bools = &mGeometryBools;
            }
            s32 i = 0;
            s32 constants = (s32)((u8*)programs + programs->mConstantOffset);
            if (programs->mConstantNum != 0) {
                s32 floatHeader = floatRegister | (s32)0x803F0000;
                do {
                    s32 constant = constants + i * 0x14;
                    u16 constantType = field<u16>(constant, 0x0);
                    if (constantType == 0) {
                        *bools = *bools | lsl(field<s32>(constant, 0x4) & 1, field<u16>(constant, 0x2));
                    } else {
                        if (constantType == 1) {
                            *commands = field<s32>(constant, 0xC) << 16 | field<s32>(constant, 0x10) << 0x18 | (field<s32>(constant, 0x4) | field<s32>(constant, 0x8) << 8);
                            p3 = &commands[1];
                            *p3 = field<u16>(constant, 0x2) + intRegister | 0xF0000;
                        } else {
                            if (constantType != 2) goto L52;
                            *commands = field<u16>(constant, 0x2);
                            commands[1] = floatHeader;
                            commands[2] = (u32)(field<s32>(constant, 0xC) << 8) >> 0x18 | field<s32>(constant, 0x10) << 8;
                            commands[3] = (u16)((u32)field<s32>(constant, 0x8) >> 8) | field<s32>(constant, 0xC) << 16 & (-0x10000);
                            commands[4] = field<s32>(constant, 0x4) & 0xFFFFFF | field<s32>(constant, 0x8) << 0x18;
                            commands[5] = (s32)(s32)0xEAD0FEAD;
                            p3 = &commands[5];
                        }
                        commands = &p3[1];
                    }
                L52:;
                    i++;
                } while ((u32)programs->mConstantNum > (u32)i);
            }
            s32 constantCommandNums = mConstantCommandNums[program];
            program++;
            offset += constantCommandNums;
        } while (mProgramNum > program);
    }
}

void H3dShaderProgram::clear()
{
    mVertexProgram = 0;
    mGeometryProgram = -1;
    mProgramNum = 0;
    mCodeNum = 0;
    mSwizzleNum = 0;
    mPrimitiveMode = 3;
    mVertexBools = 0;
    mGeometryBools = 0;
    mGeometryProgramNum = 0;
}

s32 TextureBinding::bind(H3dAnimation* animation, H3dResource* resource)
{
    s32 result;
    s32 isMissing = 0;
    s32 textureNum = animation->mTextureNum;
    s32 isFound = isMissing;
    if ((u32)textureNum > (u32)mNum) {
        result = (s32)(s32)0x80000001;
    } else {
        s32 i = 0;
        if (textureNum != 0) {
            do {
                if (!mTextures[i]) {
                    H3dTexture* texture = NULL;
                    const char* textureNames = animation->mTextureNames[i];
                    H3dTexture*** p = &resource->mContents->mTextures;
                    s32 textureIndex = ((NameTree*)&p[1])->find(textureNames, getStringLength(textureNames));
                    if (textureIndex - 0xFF00 != 0xFF) texture = resource->mContents->mTextures[textureIndex];
                    H3dTexture** textures2 = mTextures;
                    if (texture) {
                        isFound = 1;
                    } else {
                        isMissing = 1;
                    }
                    textures2[i] = texture;
                }
                i++;
            } while ((u32)animation->mTextureNum > (u32)i);
        }
        s32 textureNum2 = animation->mTextureNum;
        while ((u32)mNum > (u32)textureNum2) {
            s32 v6 = textureNum2;
            textureNum2++;
            mTextures[v6] = NULL;
        }
        if (isFound == 0) {
            if (isMissing != 0) {
                result = (s32)(s32)0x80008000;
                return result;
            }
        } else if (isMissing != 0) {
            result = 0x4000;
            return result;
        }
        result = 0;
    }
    return result;
}

void TextureBinding::initialize(H3dTexture** textures, s32 num)
{
    mTextures = textures;
    mNum = num;
    s32 i = 0;
    if (num != 0) {
        do {
            s32 v = i;
            i++;
            mTextures[v] = NULL;
        } while ((u32)i < (u32)num);
    }
}

// Pads the commands to 16 bytes and ends them with a jump; writes to the copy in main memory if the commands are in video memory.
void writeTextureCommands(s32 a0, H3dCommandList* list, nn::gr::TextureUnit* unit, s32 a3, s32 a4, s32 a5, s32 commandSource, s32 commands)
{
    u32* start = list->mCommands;
    s32 v = commandSource;
    s32 v2 = 0;
    if (v != v2) {
        v = commands;
        v2 = 0;
    }
    if (v == v2) {
        u32* end = unit->makeFullCommand(start, true);
        s32 v4 = ((s32)((u8*)end + -(s32)start) & ~3) + 8;
        if ((v4 & 0xF) != 0) {
            s32 size = 4 - ((u32)(v4 << 0x1C) >> 0x1E);
            if (size > 0) {
                u32* p2 = &end[-1];
                if ((size & 1) != 0) {
                    p2[1] = 0;
                    p2 = &p2[1];
                }
                s32 paddingNum = size >> 1;
                if (paddingNum != 0) {
                    do {
                        p2[1] = 0;
                        paddingNum--;
                        p2[2] = 0;
                        p2 = &p2[2];
                    } while (paddingNum != 0);
                }
                end = &end[size];
            }
        }
        list->mNum = (s32)((u8*)writeCommandJump(end, true) + -(s32)start) >> 2;
        list->mCommands = start;
        return;
    }
    u32* copyStart = (u32*)((u8*)start + commandSource - commands);
    u32* copyEnd = unit->makeFullCommand(copyStart, true);
    s32 copySize = ((s32)((u8*)copyEnd + -(s32)copyStart) & ~3) + 8;
    if ((copySize & 0xF) != 0) {
        s32 copyPaddingNum = 4 - ((u32)(copySize << 0x1C) >> 0x1E);
        if (copyPaddingNum > 0) {
            u32* p5 = &copyEnd[-1];
            if ((copyPaddingNum & 1) != 0) {
                p5[1] = 0;
                p5 = &p5[1];
            }
            s32 v11 = copyPaddingNum >> 1;
            if (v11 != 0) {
                do {
                    p5[1] = 0;
                    v11--;
                    p5[2] = 0;
                    p5 = &p5[2];
                } while (v11 != 0);
            }
            copyEnd = &copyEnd[copyPaddingNum];
        }
    }
    writeCommandJump(copyEnd, true);
}

// Looks up the textures, the shaders and the tables for light by their names; negative if something isn't in this file.
s32 H3dModel::bind(H3dResource* resource, s32 commandSource, s32 commands)
{
    H3dTexture** b114[3];
    s32 b108[47];
    s32 b4c[6];
    u8 v19;
    H3dLutSampler* samplers;
    field<s32>(b108, 0xB8) = 0;
    u16 v = field<u16>(this, 0x38);
    H3dMaterial* materials = mMaterials;
    H3dMaterial* h3dMaterial = &materials[v];
    field<s32>(b108, 0xA8) = (s32)h3dMaterial;
    if (materials != h3dMaterial) {
        b4c[3] = (s32)b108 + 0x3C;
        b4c[4] = (s32)b108 + 0x60;
        do {
            H3dMaterialParams* params = materials->mParams;
            if (params) {
                if (!params->mShader) {
                    const char* p = (const char*)field<s32>(params, 0x104);
                    H3dShader*** p2 = &resource->mContents->mShaders;
                    s32 v2 = ((NameTree*)&p2[1])->find(p, getStringLength(p));
                    if (v2 - 0xFF00 != 0xFF) {
                        params->mShader = resource->mContents->mShaders[v2];
                    } else {
                        field<s32>(b108, 0xB8) |= (s32)0x80000010;
                    }
                }
                for (s32 i = 0; i < 6; i++) {
                    s32 v4 = (s32)((u8*)params + i * 4);
                    if (field<s32>(v4, 0x8C) == 0) {
                        const char* p3 = (const char*)field<s32>(v4, 0xD4);
                        if (p3 && field<s32>(v4, 0xEC) != 0) {
                            H3dLut*** p4 = &resource->mContents->mLuts;
                            s32 v5 = ((NameTree*)&p4[1])->find(p3, getStringLength(p3));
                            if (v5 - 0xFF00 != 0xFF) {
                                s32 v7 = field<s32>(v4, 0xEC);
                                H3dLut* luts = resource->mContents->mLuts[v5];
                                if (v7 != 0) {
                                    samplers = luts->mSamplers;
                                    H3dLutSampler* h3dLutSampler = &samplers[luts->mSamplerNum];
                                    while (samplers != h3dLutSampler && func_0010FBAC(samplers->mName, (const char*)v7) != 0) {
                                        samplers = (H3dLutSampler*)((u8*)samplers + 0x10);
                                    }
                                    if (samplers != &luts->mSamplers[luts->mSamplerNum]) goto L5D;
                                }
                                samplers = NULL;
                            L5D:;
                                field<s32>(v4, 0x8C) = (s32)samplers;
                            } else {
                                field<s32>(b108, 0xB8) |= (s32)0x80000020;
                            }
                        }
                    }
                }
            }
            new (b108) nn::gr::TextureUnit();
            b4c[0] = (s32)b108;
            b4c[1] = b4c[3];
            s32 j = 0;
            b4c[2] = b4c[4];
            s32 v10 = j;
            b114[0] = &materials->mTextures[0];
            b114[1] = &materials->mTextures[1];
            b114[2] = &materials->mTextures[2];
            do {
                s32 v11 = (s32)b114[v10];
                if (field<s32>(v11, 0x0) == 0) {
                    const char* textureNames = materials->mTextureNames[v10];
                    if (textureNames) {
                        H3dTexture*** p6 = &resource->mContents->mTextures;
                        s32 v12 = ((NameTree*)&p6[1])->find(textureNames, getStringLength(textureNames));
                        if (v12 - 0xFF00 != 0xFF) {
                            j++;
                            field<s32>(v11, 0x0) = (s32)resource->mContents->mTextures[v12];
                        } else {
                            field<s32>(b108, 0xB8) |= (s32)0x80000008;
                        }
                    }
                }
                s32 v14 = field<s32>(v11, 0x0);
                s32 v15 = field<s32>(materials, 0x18) + (v10 << 4);
                s32 v16 = b4c[v10];
                if (v14 != 0) {
                    u8 v17 = field<u8>(v14, 0x18);
                    s32 v18 = v10;
                    if (v18 != 0) {
                        field<u8>(v16, 0x8) = v17;
                        v19 = field<u8>(v15, 0x1);
                        if (v18 == 1) {
                            field<u8>(v16, 0xA) = v19;
                            field<u8>(v16, 0x9) = field<u8>(v15, 0x2);
                            field<u8>(v16, 0xB) = field<u8>(v15, 0x3);
                            field<u8>(v16, 0xC) = field<u8>(v15, 0x4);
                            field<f32>(v16, 0x10) = field<f32>(v15, 0x8);
                            field<u8>(v16, 0x14) = field<u8>(v15, 0x5);
                            field<u8>(v16, 0x15) = field<u8>(v14, 0x19) - 1;
                            field<u8>(v16, 0x16) = field<u8>(v15, 0xC);
                            field<u8>(v16, 0x17) = field<u8>(v15, 0xD);
                            field<u8>(v16, 0x18) = field<u8>(v15, 0xE);
                            field<u8>(v16, 0x19) = field<u8>(v15, 0xF);
                            if (v18 == 1) goto LB0_1;
                            goto LB2;
                        }
                    } else {
                        field<u8>(v16, 0x8) = v17;
                        v19 = field<u8>(v15, 0x1);
                        if (v18 == 0) {
                            field<u8>(v16, 0xA) = v19;
                            field<u8>(v16, 0x9) = field<u8>(v15, 0x2);
                            field<u8>(v16, 0xB) = field<u8>(v15, 0x3);
                            field<u8>(v16, 0xC) = field<u8>(v15, 0x4);
                            field<f32>(v16, 0x10) = field<f32>(v15, 0x8);
                            field<u8>(v16, 0x14) = field<u8>(v15, 0x5);
                            field<u8>(v16, 0x15) = field<u8>(v14, 0x19) - 1;
                            field<u8>(v16, 0x16) = field<u8>(v15, 0xC);
                            field<u8>(v16, 0x17) = field<u8>(v15, 0xD);
                            field<u8>(v16, 0x18) = field<u8>(v15, 0xE);
                            field<u8>(v16, 0x19) = field<u8>(v15, 0xF);
                            if (v18 == 0) goto LB0_1;
                            goto LB2;
                        }
                    }
                    field<u8>(v16, 0xA) = v19;
                    field<u8>(v16, 0x9) = field<u8>(v15, 0x2);
                    field<u8>(v16, 0xB) = field<u8>(v15, 0x3);
                    field<u8>(v16, 0xC) = field<u8>(v15, 0x4);
                    field<f32>(v16, 0x10) = field<f32>(v15, 0x8);
                    field<u8>(v16, 0x14) = field<u8>(v15, 0x5);
                    field<u8>(v16, 0x15) = field<u8>(v14, 0x19) - 1;
                    field<u8>(v16, 0x16) = field<u8>(v15, 0xC);
                    field<u8>(v16, 0x17) = field<u8>(v15, 0xD);
                    field<u8>(v16, 0x18) = field<u8>(v15, 0xE);
                    field<u8>(v16, 0x19) = field<u8>(v15, 0xF);
                    if (v10 != 2) goto LB2;
                LB0_1:;
                    field<u8>(v16, 0x1C) = field<u8>(v15, 0x0);
                }
            LB2:;
                v10++;
            } while (v10 < 3);
            if (j != 0) {
                s32 v20 = field<s32>(materials, 0x18);
                writeTextureCommands((s32)this, (H3dCommandList*)&materials->mTextureCommands, (nn::gr::TextureUnit*)b108, v20, v20 + 16, v20 + 32, commandSource, commands);
            }
            materials = (H3dMaterial*)((u8*)materials + 0x2C);
        } while ((u32)(s32)materials != (u32)field<s32>(b108, 0xA8));
    }
    return field<s32>(b108, 0xB8);
}

// Turns the addresses in the file back into offsets.
s32 H3dResource::undoRelocation(u32* relocation, s32 num, H3dResource* resource)
{
    s32 place;
    void* commandSource2;
    s32 section;
    s32 result = 0;
    s32* savedAddresses = resource->mSavedAddresses;
    s32 v2 = result;
    if (num != 0) {
        do {
            u32 entry = relocation[v2];
            s32 offset = entry & 0x1FFFFFF;
            s32 kind = entry << 3 >> 0x1C;
            if (kind != 1) offset <<= 2;
            if ((s32)(entry >> 0x1D) == 2) {
                void* commandSource = resource->mSections.mCommandSource;
                if (commandSource) {
                    place = (s32)((u8*)commandSource + offset);
                    goto L15;
                }
            }
            place = field<s32>(resource, (entry >> 0x1D) * 4) + offset;
        L15:;
            s32 value = field<s32>(place, 0x0);
            switch (kind) {
            case 0: case 1: case 2: case 4: case 9: case 14:
                break;
            case 3:
                commandSource2 = resource->mSections.mCommandSource;
                if (commandSource2) value = (s32)((u8*)resource->mSections.mCommands + value - (s32)commandSource2);
                break;
            case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 13:
                value = *savedAddresses;
                savedAddresses = &savedAddresses[1];
                break;
            default:
                result |= (s32)0x80000080;
                break;
            }
            switch (kind) {
            case 1:
                section = 1;
                break;
            case 2: case 3:
                section = 2;
                break;
            case 4: case 5: case 6: case 7: case 8:
                section = 3;
                break;
            case 9: case 10: case 11: case 12: case 13:
                section = 4;
                break;
            case 0: default:
                section = 0;
                break;
            }
            v2++;
            field<s32>(place, 0x0) = value - field<s32>(resource, section * 4);
        } while ((u32)v2 < (u32)num);
    }
    return result;
}

void H3dResource::initShaders(WorkBuffer* work, WorkBuffer* commands, s32 commandSource, s32 commandAddress)
{
    H3dShaderProgram* program;
    H3dContents* contents = mContents;
    H3dShader** shaders = contents->mShaders;
    u32* position = (u32*)commands->mPosition;
    H3dShader** shaderEnd = &shaders[contents->mShaderNum];
    while (shaders != shaderEnd) {
        H3dShader* shader = *shaders;
        s32 binarySize = shader->mBinarySize;
        if (binarySize != 0) {
            H3dShaderProgram* h3dShaderProgram = (H3dShaderProgram*)(work->mPosition + 3 & ~3);
            work->mPosition = (s32)((u8*)h3dShaderProgram + 0x104);
            if (!h3dShaderProgram) {
                program = NULL;
            } else {
                h3dShaderProgram->clear();
                __aeabi_vec_ctor_nocookie_nodtor(&h3dShaderProgram->mTextureMatrix0, (void*)&func_003CBE60, 8, 3);
                h3dShaderProgram->mTextureTranslation.mShaderType = 0;
                h3dShaderProgram->mTextureTranslation.mSymbolType = 2;
                h3dShaderProgram->mTextureTranslation.mStart = 0xFF;
                h3dShaderProgram->mTextureTranslation.mEnd = 0xFF;
                h3dShaderProgram->mTextureTranslation.mName = NULL;
                h3dShaderProgram->mTexCoordMap.mShaderType = 0;
                h3dShaderProgram->mTexCoordMap.mSymbolType = 2;
                h3dShaderProgram->mTexCoordMap.mStart = 0xFF;
                h3dShaderProgram->mTexCoordMap.mEnd = 0xFF;
                h3dShaderProgram->mTexCoordMap.mName = NULL;
                h3dShaderProgram->mMaterialAmbient.mShaderType = 0;
                h3dShaderProgram->mMaterialAmbient.mSymbolType = 2;
                h3dShaderProgram->mMaterialAmbient.mStart = 0xFF;
                h3dShaderProgram->mMaterialAmbient.mEnd = 0xFF;
                h3dShaderProgram->mMaterialAmbient.mName = NULL;
                h3dShaderProgram->mMaterialDiffuse.mShaderType = 0;
                h3dShaderProgram->mMaterialDiffuse.mSymbolType = 2;
                h3dShaderProgram->mMaterialDiffuse.mStart = 0xFF;
                h3dShaderProgram->mMaterialDiffuse.mEnd = 0xFF;
                program = h3dShaderProgram;
                h3dShaderProgram->mMaterialDiffuse.mName = NULL;
            }
            s32 v4 = program->calcBufferSize(shader->mBinary);
            s32 bufferSize = v4;
            if (bufferSize != 0) {
                v4 = work->mPosition + 3 & ~3;
                work->mPosition = bufferSize + v4;
            }
            program->init(shader->mBinary, shader->mVertexProgram, shader->mGeometryProgram, (void*)v4);
            nn::gr::BindSymbol* bindSymbol = &program->mTextureMatrix0;
            H3dShaderProgram* h3dShaderProgram3 = program;
            if (shader->mGeometryProgram != -1) program->mPrimitiveMode = 3;
            findBindSymbol(h3dShaderProgram3, bindSymbol, "TexMtx0");
            findBindSymbol(program, &program->mTextureMatrix1, "TexMtx1");
            findBindSymbol(program, &program->mTextureMatrix2, "TexMtx2");
            findBindSymbol(program, &program->mTextureTranslation, "TexTran");
            findBindSymbol(program, &program->mTexCoordMap, "TexcMap");
            findBindSymbol(program, &program->mMaterialAmbient, "MatAmbi");
            findBindSymbol(program, &program->mMaterialDiffuse, "MatDiff");
            u32* p3 = program->writeFullCommands(position);
            u32* p4 = p3;
            s32 v24 = ((s32)((u8*)p3 + -(s32)position) & ~3) + 8;
            if ((v24 & 0xF) != 0) {
                s32 v25 = 4 - ((u32)(v24 << 0x1C) >> 0x1E);
                if (v25 > 0) {
                    u32* p5 = &p4[-1];
                    if ((v25 & 1) != 0) {
                        p5[1] = 0;
                        p5 = &p5[1];
                    }
                    s32 v26 = v25 >> 1;
                    if (v26 != 0) {
                        do {
                            p5[1] = 0;
                            v26--;
                            p5[2] = 0;
                            p5 = &p5[2];
                        } while (v26 != 0);
                    }
                    p4 = &p4[v25];
                }
            }
            u32* constantStart = writeCommandJump(p4, true);
            shader->mCommandNum = (s32)((u8*)constantStart + -(s32)position) >> 2;
            shader->mCommands = position;
            u32* p7 = program->writeCommands(constantStart, false);
            u32* p8 = p7;
            s32 v29 = ((s32)((u8*)p7 + -(s32)constantStart) & ~3) + 8;
            if ((v29 & 0xF) != 0) {
                s32 v30 = 4 - ((u32)(v29 << 0x1C) >> 0x1E);
                if (v30 > 0) {
                    u32* p9 = &p8[-1];
                    if ((v30 & 1) != 0) {
                        p9[1] = 0;
                        p9 = &p9[1];
                    }
                    s32 v31 = v30 >> 1;
                    if (v31 != 0) {
                        do {
                            p9[1] = 0;
                            v31--;
                            p9[2] = 0;
                            p9 = &p9[2];
                        } while (v31 != 0);
                    }
                    p8 = &p8[v30];
                }
            }
            u32* resetStart = writeCommandJump(p8, true);
            shader->mConstantCommandNum = (s32)((u8*)resetStart + -(s32)constantStart) >> 2;
            shader->mConstantCommands = constantStart;
            u32* p11 = program->writeCommands(resetStart, true);
            u32* p12 = p11;
            s32 v34 = ((s32)((u8*)p11 + -(s32)resetStart) & ~3) + 8;
            if ((v34 & 0xF) != 0) {
                s32 v35 = 4 - ((u32)(v34 << 0x1C) >> 0x1E);
                if (v35 > 0) {
                    u32* p13 = &p12[-1];
                    if ((v35 & 1) != 0) {
                        p13[1] = 0;
                        p13 = &p13[1];
                    }
                    s32 v36 = v35 >> 1;
                    if (v36 != 0) {
                        do {
                            p13[1] = 0;
                            v36--;
                            p13[2] = 0;
                            p13 = &p13[2];
                        } while (v36 != 0);
                    }
                    p12 = &p12[v35];
                }
            }
            u32* commandEnd = writeCommandJump(p12, true);
            position = commandEnd;
            shader->mResetCommandNum = (s32)((u8*)commandEnd + -(s32)resetStart) >> 2;
            shader->mResetCommands = resetStart;
            if (commandSource != 0 && commandAddress != 0) {
                shader->mCommands = (u32*)(((s32)((u8*)shader->mCommands + -commandSource) & ~3) + commandAddress);
                shader->mConstantCommands = (u32*)(((s32)((u8*)shader->mConstantCommands + -commandSource) & ~3) + commandAddress);
                shader->mResetCommands = (u32*)(commandAddress + ((s32)((u8*)shader->mResetCommands + -commandSource) & ~3));
            }
            shader->mProgram = program;
        }
        shaders = &shaders[1];
    }
    commands->mPosition = (s32)position;
}

// Turns the offsets in the file into addresses and prepares its shaders; negative if the file is wrong.
s32 H3dResource::init(H3dHeader* header, H3dSections* sections)
{
    WorkBuffer work3;
    WorkBuffer commandBuffer;
    H3dRelocateResult relocateResult;
    s32 result = (s32)(((s32)sections->mCommands & 0xF) == 0 && ((s32)sections->mRawData & 0x7F) == 0 && ((s32)sections->mRawExt & 0x7F) == 0 && ((s32)sections->mWork & 3) == 0 && ((s32)sections->mWorkCommands & 0xF) == 0 ? NULL : (void*)(s32)0x80000020);
    u8 minVersion = header->mMinVersion;
    if ((s32)header->mMagic != 0x484342) result |= (s32)0x80000040;
    u8 version = header->mVersion;
    if (minVersion > 0x21) result |= (s32)0x80000002;
    u8 flags = header->mFlags;
    if (version < 0x21) result |= (s32)0x80000004;
    if ((flags & 2) != 0) result |= (s32)0x80000008;
    s32 v2 = result;
    if ((result & (s32)0x80000000) >= 0) {
        void* work = sections->mWork;
        s32 workSize = header->mWorkSize;
        work3.mPosition = (s32)work;
        work3.mEnd = (s32)((u8*)work + workSize);
        void* workCommandSource = sections->mWorkCommandSource;
        s32 workCommandSize = header->mWorkCommandSize;
        if (!workCommandSource) workCommandSource = sections->mWorkCommands;
        commandBuffer.mPosition = (s32)workCommandSource;
        commandBuffer.mEnd = (s32)((u8*)workCommandSource + workCommandSize);
        relocateH3d(&relocateResult, this, sections->mRelocation, (u32)header->mRelocationSize >> 2, sections, header, &work3);
        if (relocateResult.mResult >> 0x1F == -1) {
            v2 = relocateResult.mResult | result;
        } else {
            f32 contents = flt((s32)sections->mContents);
            f32 strings = flt((s32)sections->mStrings);
            f32 commands = flt((s32)sections->mCommands);
            f32 rawData = flt((s32)sections->mRawData);
            f32 rawExt = flt((s32)sections->mRawExt);
            f32 relocation = flt((s32)sections->mRelocation);
            f32 work2 = flt((s32)sections->mWork);
            f32 workCommands = flt((s32)sections->mWorkCommands);
            (f32&)mSections.mContents = contents;
            (f32&)mSections.mStrings = strings;
            (f32&)mSections.mCommands = commands;
            (f32&)mSections.mRawData = rawData;
            (f32&)mSections.mRawExt = rawExt;
            (f32&)mSections.mRelocation = relocation;
            (f32&)mSections.mWork = work2;
            (f32&)mSections.mWorkCommands = workCommands;
            void* workCommandSource2 = sections->mWorkCommandSource;
            mSections.mCommandSource = sections->mCommandSource;
            mSections.mWorkCommandSource = workCommandSource2;
            mSavedAddresses = relocateResult.mSavedAddresses;
            mHeader = header;
            (f32&)mContents = contents;
            initShaders(&work3, &commandBuffer, (s32)workCommandSource2, bits(workCommands));
            header->mFlags |= 2;
            v2 = result;
        }
    }
    return v2;
}

// Each relocation has the section to change, the kind of address and the place; addresses for the graphics chip are kept aside to undo them later.
void relocateH3d(H3dRelocateResult* out, H3dResource* resource, u32* relocation, s32 num, H3dSections* sections, H3dHeader* header, WorkBuffer* work)
{
    s32 savedPlace;
    s32 section;
    s32 result = 0;
    s32 v2 = 1 & ~(header->mFlags >> 2);
    s32 v4 = nngxGetPhysicalAddr((void*)nn::gxlow::getVramStartAddress(0x20000));
    s32 i = 0;
    s32 v5 = i;
    f32 position = flt(work->mPosition);
    if (num != 0) {
        do {
            u32 entry = relocation[v5];
            s32 kind = entry << 3 >> 0x1C;
            s32 offset = entry & 0x1FFFFFF;
            void* commandSource = sections->mCommandSource;
            if (kind != 1) offset <<= 2;
            s32 place = (s32)((s32)(entry >> 0x1D) == 2 && commandSource ? (u8*)commandSource + offset : (u8*)((void*)(field<s32>(sections, (entry >> 0x1D) * 4) + offset)));
            s32 value = field<s32>(place, 0x0);
            switch (kind) {
            case 1:
                section = 1;
                break;
            case 2: case 3:
                section = 2;
                break;
            case 4: case 5: case 6: case 7: case 8:
                section = 3;
                break;
            case 9: case 10: case 11: case 12: case 13:
                section = 4;
                break;
            case 0: default:
                section = 0;
                break;
            }
            void* address = (void*)(field<s32>(sections, section * 4) + value);
            void* virtualAddress = address;
            switch (kind) {
            case 0: case 1: case 2: case 4: case 9:
                break;
            case 3:
                if (commandSource) address = (u8*)commandSource + value;
                break;
            case 5: case 10:
                field<s32>(place, 0x0) = (u32)nngxGetPhysicalAddr(address) >> 3;
                if (v2 == 0) goto L89;
                goto L78;
            case 6: case 11:
                field<s32>(place, 0x0) = nngxGetPhysicalAddr(address) - v4;
                if (v2 == 0) goto L89;
                goto L78;
            case 7: case 12:
                field<s32>(place, 0x0) = nngxGetPhysicalAddr(address) - v4 | (s32)0x80000000;
                if (v2 == 0) goto L89;
                goto L78;
            case 8: case 13:
                field<s32>(place, 0x0) = nngxGetPhysicalAddr(address) - v4;
                if (v2 == 0) goto L89;
                goto L78;
            case 14:
                field<s32>(place, 0x0) = (u32)v4 >> 3;
                goto L89;
            default:
                result |= (s32)0x80000080;
                goto L89;
            }
            field<s32>(place, 0x0) = (s32)address;
            goto L89;
        L78:;
            i++;
            savedPlace = work->mPosition + 3 & ~3;
            work->mPosition = savedPlace + 4;
            field<s32>(savedPlace, 0x0) = (s32)virtualAddress;
        L89:;
            v5++;
        } while ((u32)v5 < (u32)num);
    }
    s32 v16 = v2;
    s32 v17 = 0;
    if (v16 != v17) {
        v16 = header->mAddressNum;
        v17 = i;
    }
    if (v16 != v17) result |= (s32)0x80000080;
    (f32&)out->mSavedAddresses = position;
    out->mResult = result;
}

void ModelResource::unbind()
{
    mH3dResource->unbind();
}

// Undoes what init and bind did, so that the file can be moved.
s32 H3dResource::unbind()
{
    s32 result = 0;
    u8 flags = mHeader->mFlags;
    if ((flags & 2) != 0) {
        if ((flags & 4) != 0) {
            result = (s32)(s32)0x80000010;
        } else {
            H3dContents* contents = mContents;
            H3dModel** models = contents->mModels;
            H3dModel** modelEnd = &models[contents->mModelNum];
            while (models != modelEnd) {
                H3dModel* model = *models;
                u16 materialNum = field<u16>(model, 0x38);
                H3dMaterial* material = model->mMaterials;
                H3dMaterial* materialEnd = &material[materialNum];
                while (material != materialEnd) {
                    H3dMaterialParams* params = material->mParams;
                    if (params) {
                        params->mShader = NULL;
                        params->mLuts[0] = NULL;
                        params->mLuts[1] = NULL;
                        params->mLuts[2] = NULL;
                        params->mLuts[3] = NULL;
                        params->mLuts[4] = NULL;
                        params->mLuts[5] = NULL;
                    }
                    material->mTextures[0] = NULL;
                    material->mTextures[1] = NULL;
                    material->mTextures[2] = NULL;
                    material = (H3dMaterial*)((u8*)material + 0x2C);
                }
                models = &models[1];
            }
            H3dContents* contents2 = mContents;
            Light** lights = contents2->mLights;
            Light** lightEnd = &lights[contents2->mLightNum];
            while (lights != lightEnd) {
                Light* light = *lights;
                lights = &lights[1];
                if ((light->mType & 8) != 0) {
                    light->mDistanceSampler = NULL;
                    light->mAngleSampler = NULL;
                }
            }
            s32 v3 = undoRelocation(mSections.mRelocation, (u32)mHeader->mRelocationSize >> 2, this);
            H3dHeader* header = mHeader;
            result = v3 | 0;
            header->mFlags &= ~2;
            mHeader = NULL;
        }
    }
    return result;
}

void ActorModel::onReload(sead::Heap* heap)
{
    s32 i = 0;
    H3dModel* model = mModelData->mModel;
    if (mMaterialStates->mNum != 0) {
        do {
            s32 v = i * 0x11;
            H3dMaterialState* state = (H3dMaterialState*)((u8*)mMaterialStates->mStates + v * 20);
            resetMaterialTextures(model, (u16)i, state);
            i++;
            state->mFlags |= 0x100;
        } while ((u32)mMaterialStates->mNum > (u32)i);
    }
    if ((s32)(mFlags & 0x2000000) != 0) {
        sCullingMgr->unregisterParts(mCullingIndex);
        mCullingIndex = sCullingMgr->registerParts(this, heap, heap);
    }
    mFlags |= 0x4000;
}

// True if one of the two current heaps has this much left.
bool GfxMemoryMgr::canAllocate(s32 size, s32 alignment)
{
    s32 r8;
    VramHeap* currentHeapA = mCurrentHeapA;
    s32 position = currentHeapA->mPosition;
    s32 startA = position < 0 ? (position - alignment + 1) / alignment * alignment : (position + alignment - 1) / alignment * alignment;
    s32 restB = 0;
    VramHeap* currentHeapB = mCurrentHeapB;
    s32 endA = currentHeapA->mStart + currentHeapA->mSize;
    if ((u32)startA < (u32)endA) r8 = endA - startA;
    s32 position2 = currentHeapB->mPosition;
    if ((u32)startA >= (u32)endA) r8 = restB;
    s32 startB = position2 < 0 ? (position2 - alignment + 1) / alignment * alignment : (position2 + alignment - 1) / alignment * alignment;
    s32 endB = currentHeapB->mStart + currentHeapB->mSize;
    if ((u32)startB < (u32)endB) restB = endB - startB;
    return (u32)r8 >= (u32)size || (u32)restB >= (u32)size ? 1 : 0;
}

bool GfxMemoryMgr::canAllocateA(s32 size, s32 alignment)
{
    VramHeap* currentHeapA = mCurrentHeapA;
    s32 position = currentHeapA->mPosition;
    s32 start = position < 0 ? (position - alignment + 1) / alignment * alignment : (position + alignment - 1) / alignment * alignment;
    s32 end = currentHeapA->mStart + currentHeapA->mSize;
    s32 rest = (u32)start >= (u32)end ? 0 : end - start;
    return (u32)rest < (u32)size ? 0 : 1;
}

bool GfxMemoryMgr::canAllocateB(s32 size, s32 alignment)
{
    VramHeap* currentHeapB = mCurrentHeapB;
    s32 position = currentHeapB->mPosition;
    s32 start = position < 0 ? (position - alignment + 1) / alignment * alignment : (position + alignment - 1) / alignment * alignment;
    s32 end = currentHeapB->mStart + currentHeapB->mSize;
    s32 rest = (u32)start >= (u32)end ? 0 : end - start;
    return (u32)rest < (u32)size ? 0 : 1;
}

u32* H3dShaderProgram::writeFullCommands(u32* commands)
{
    u32* p = writeShaderPrologue(commands, (mGeometryProgram >> 0x1F) + 1, mPrimitiveMode);
    if (mGeometryProgram >= 0) {
        *p = 0;
        p[1] = 0xF029B;
        u32* p2 = writeDataCommands(&p[2], 0x29C, mCode, mCodeNum);
        *p2 = 1;
        p2[1] = 0xF028F;
        p2[2] = 0;
        p2[3] = 0xF02A5;
        u32* p3 = writeDataCommands(&p2[4], 0x2A6, mSwizzles, mSwizzleNum);
        s32 geometryProgram = mGeometryProgram;
        memcpy(p3, &mConstantCommands[mConstantCommandOffsets[geometryProgram]], mConstantCommandNums[geometryProgram] << 2);
        u32* p5 = &p3[mConstantCommandNums[mGeometryProgram]];
        *p5 = mGeometryBools | 0x7FFF0000;
        p5[1] = 0xF0280;
        p = &p5[2];
    }
    *p = 0;
    p[1] = 0xF02CB;
    s32 codeNum = mCodeNum;
    u32* p6 = &p[2];
    if ((u32)codeNum >= 0x200) codeNum = 0x200;
    u32* p7 = writeDataCommands(p6, 0x2CC, mCode, codeNum);
    *p7 = 1;
    p7[1] = 0xF02BF;
    p7[2] = 0;
    p7[3] = 0xF02D5;
    u32* p8 = writeDataCommands(&p7[4], 0x2D6, mSwizzles, mSwizzleNum);
    s32 vertexProgram = mVertexProgram;
    memcpy(p8, &mConstantCommands[mConstantCommandOffsets[vertexProgram]], mConstantCommandNums[vertexProgram] << 2);
    u32* p10 = &p8[mConstantCommandNums[mVertexProgram]];
    *p10 = mVertexBools | 0x7FFF0000;
    p10[1] = 0xF02B0;
    p10[2] = mPrimitiveMode != 3 ? 0 : 0x100;
    s32 v7 = 0x100;
    p10[3] = 0x20229;
    if (mPrimitiveMode != 3) v7 = 0;
    p10[4] = v7;
    p10[5] = 0x20253;
    s32 outputIndex = mOutputIndex;
    memcpy(&p10[6], &mOutputCommands[mOutputCommandOffsets[outputIndex]], mOutputCommandNums[outputIndex] << 2);
    return &p10[mOutputCommandNums[mOutputIndex] + 6];
}

// A command can carry 128 words at most.
u32* H3dShaderProgram::writeDataCommands(u32* commands, s32 reg, u32* data, s32 num)
{
    u32 first;
    s32 restNum = num;
    for (;;) {
        first = *data;
        if ((u32)restNum <= 128) break;
        *commands = first;
        commands[1] = reg | 0x7FF0000;
        memcpy(&commands[2], &data[1], 0x1FC);
        commands[129] = (s32)(s32)0xEAD0FEAD;
        data = &data[128];
        restNum -= 128;
        commands = &commands[130];
    }
    *commands = first;
    commands[1] = (restNum << 0x14) + (s32)(s32)0xFFF00000 | reg | 0xF0000;
    memcpy(&commands[2], &data[1], (restNum << 2) - 4);
    u32* end = &commands[restNum + 1];
    if ((restNum & 1) == 0) {
        *end = (s32)(s32)0xEAD0FEAD;
        end = &end[1];
    }
    return end;
}

bool findBindSymbol(H3dShaderProgram* shader, nn::gr::BindSymbol* symbol, const char* name)
{
    s32 uniform;
    s32 symbolType;
    ShaderProgramHeader* programs = shader->mPrograms[(symbol->mShaderType == 1 ? shader->mGeometryProgram : shader->mVertexProgram)];
    s32 strings = (s32)((u8*)programs + programs->mSymbolOffset);
    s32 uniforms = (s32)((u8*)programs + programs->mUniformOffset);
    s32 length = getStringLength(name);
    s32 i = 0;
    if (programs->mUniformNum != 0) {
        for (;;) {
            uniform = uniforms + (i << 3);
            s32 v5 = compareStrings(name, (const char*)(field<s32>(uniform, 0x0) + strings), length);
            if (v5 == 0) {
                s8 v7 = field<s8>(field<s32>(uniform, 0x0), strings + length);
                if (v7 == 0 || v7 == 0x2E) break;
            }
            i++;
            if ((u32)programs->mUniformNum <= (u32)i) return false;
        }
        symbol->mName = (const char*)(field<s32>(uniform, 0x0) + strings);
        s32 start = (u8)field<s32>(uniform, 0x4);
        symbol->mStart = start;
        s32 end = (u32)(field<s32>(uniform, 0x4) << 8) >> 0x18;
        symbol->mEnd = end;
        if ((u32)start < 0x88) {
            if ((u32)start < 0x78) {
                if ((u32)start < 0x70) {
                    if ((u32)start < 16) {
                        symbolType = symbol->mSymbolType;
                        if (symbolType == 1) return symbolType;
                        return false;
                    }
                    u8 symbolType2 = symbol->mSymbolType;
                    symbol->mStart = start - 16;
                    symbol->mEnd = end - 16;
                    if (symbolType2 != 2) return false;
                } else {
                    u8 symbolType3 = symbol->mSymbolType;
                    symbol->mStart = start - 0x70;
                    symbol->mEnd = end - 0x70;
                    if (symbolType3 != 3) return false;
                }
            } else {
                u8 symbolType4 = symbol->mSymbolType;
                symbol->mStart = start - 0x78;
                symbol->mEnd = end - 0x78;
                if (symbolType4 != 4) return false;
            }
            symbolType = 1;
            return symbolType;
        }
    }
    return false;
}

u32* H3dShaderProgram::writeCommands(u32* commands, bool isWithPrologue)
{
    if (isWithPrologue) commands = writeShaderPrologue(commands, (mGeometryProgram >> 0x1F) + 1, mPrimitiveMode);
    s32 geometryProgram = mGeometryProgram;
    if (geometryProgram >= 0) {
        memcpy(commands, &mConstantCommands[mConstantCommandOffsets[geometryProgram]], mConstantCommandNums[geometryProgram] << 2);
        u32* p2 = &commands[mConstantCommandNums[mGeometryProgram]];
        *p2 = mGeometryBools | 0x7FFF0000;
        p2[1] = 0xF0280;
        commands = &p2[2];
    }
    s32 vertexProgram = mVertexProgram;
    memcpy(commands, &mConstantCommands[mConstantCommandOffsets[vertexProgram]], mConstantCommandNums[vertexProgram] << 2);
    u32* p4 = &commands[mConstantCommandNums[mVertexProgram]];
    *p4 = mVertexBools | 0x7FFF0000;
    p4[1] = 0xF02B0;
    p4[2] = mPrimitiveMode != 3 ? 0 : 0x100;
    s32 v3 = 0x100;
    p4[3] = 0x20229;
    if (mPrimitiveMode != 3) v3 = 0;
    p4[4] = v3;
    p4[5] = 0x20253;
    s32 outputIndex = mOutputIndex;
    memcpy(&p4[6], &mOutputCommands[mOutputCommandOffsets[outputIndex]], mOutputCommandNums[outputIndex] << 2);
    return &p4[mOutputCommandNums[mOutputIndex] + 6];
}

s32 H3dShaderProgram::calcBufferSize(ShaderBinaryHeader* binary)
{
    s32 position = (s32)((u8*)binary + 0x8);
    s32 programNum2 = (u8)binary->mProgramNum;
    mProgramNum = programNum2;
    if (programNum2 != 0) {
        s32 i = 0;
        do {
            s32 offset = field<s32>(position, 0x0);
            position += 4;
            s32 v4 = (s32)((u8*)this + i * 4);
            programNum2--;
            i++;
            field<s32>(v4, 0x10) = (s32)((u8*)binary + offset);
        } while (programNum2 != 0);
    }
    mSwizzleNum = field<s32>(position, 0x14);
    s32 constantCommandNum = 0;
    u8 programNum = mProgramNum;
    s32 v6 = constantCommandNum;
    s32 v7 = (mSwizzleNum << 2) + (programNum << 2);
    if (programNum != 0) {
        do {
            ShaderProgramHeader* programs = mPrograms[v6];
            s32 constantNum = programs->mConstantNum;
            s32 constants = (s32)((u8*)programs + programs->mConstantOffset);
            for (s32 j = 0; (u32)constantNum > (u32)j; j++) {
                u16 constantType = field<u16>(constants, j * 20);
                if (constantType != 0) {
                    if (constantType == 1) {
                        constantCommandNum += 2;
                    } else if (constantType == 2) {
                        constantCommandNum += 6;
                    }
                }
            }
            v6 = (u8)(v6 + 1);
        } while (programNum > (u32)v6);
    }
    s32 geometryNum = 0;
    s32 v10 = v7 + (constantCommandNum << 2);
    if (programNum != 0) {
        s32 v11 = 0;
        if ((programNum & 1) != 0) {
            v11 = 1;
            geometryNum = mPrograms[0]->mIsGeometry;
        }
        s32 v12 = programNum >> 1;
        s32 v13 = 0;
        if (v12 != 0) {
            do {
                s32 v14 = (s32)((u8*)this + v11 * 4);
                v12--;
                v11 += 2;
                geometryNum += field<u8>(field<s32>(v14, 0x10), 0x6);
                v13 += field<u8>(field<s32>(v14, 0x14), 0x6);
            } while (v12 != 0);
        }
        geometryNum += v13;
    }
    s32 outputNum = (programNum - geometryNum) * (geometryNum + 1);
    s32 program = 0;
    s32 size = v10 + (outputNum << 2);
    if (programNum != 0) {
        do {
            if (!mPrograms[program]->mIsGeometry) {
                s32 v18 = programNum;
                s32 k = 0;
                size += 0x98;
                do {
                    ShaderProgramHeader* programs2 = mPrograms[k];
                    if (programs2->mIsGeometry) size = size + (programs2->mGeometryMode == 1 ? 0xC8 : 0xC0);
                    v18--;
                    k++;
                } while (v18 > 0);
            }
            program = (u8)(program + 1);
        } while (programNum > (u32)program);
    }
    return size + (programNum << 2) + (programNum << 2) + (outputNum << 2) + 4;
}

void calcModelBufferSizes(H3dModel* model, H3dModelBufferSizes* sizes, s32* textureUnitNum)
{
    s32 v4;
    s32 v16;
    sizes->mMaterialBufferSize = 0;
    sizes->mCommandBufferSize = 0;
    sizes->mSkeletonBufferSize = 0;
    sizes->mMeshBufferSize = 0;
    sizes->mBoundsBufferSize = 0;
    sizes->mRunsBufferSize = 0;
    s32 commandNum = (*textureUnitNum * 7 << 1) + 0x23 & ~3;
    u16 materialNum = field<u16>(model, 0x38);
    sizes->mMaterialBufferSize = materialNum * 0x154 + 3;
    sizes->mMaterialStateNum = materialNum;
    sizes->mMaterialStateSize = materialNum * 0x154;
    s32 v3 = field<u16>(model, 0x38);
    if (v3 == 0 || commandNum << 3 == 0) {
        v3 = 0;
        v4 = v3;
    } else {
        v4 = (commandNum << 3) * v3;
        sizes->mCommandBufferSize = sizes->mCommandBufferSize + v4 + 0xF;
    }
    sizes->mCommandSize = v4;
    sizes->mCommandNum = v3;
    u16 boneNum = field<u16>(model, 0x74);
    s32 v6 = sizes->mSkeletonBufferSize + (boneNum << 1) + 3;
    sizes->mSkeletonBufferSize = v6;
    sizes->mParentNum = boneNum;
    sizes->mParentSize = boneNum << 1;
    u16 v7 = field<u16>(model, 0x74);
    s32 v8 = v6 + (v7 << 6) + 3;
    sizes->mSkeletonBufferSize = v8;
    sizes->mTransformNum = v7;
    sizes->mTransformSize = v7 << 6;
    u16 v9 = field<u16>(model, 0x74);
    s32 v10 = v9 * 0x30;
    sizes->mMatrixSize = v10;
    s32 v11 = v8 + v10 + 3;
    sizes->mMatrixNum = v9;
    sizes->mSkeletonBufferSize = v11;
    if (model->mBoneScaling == 2) {
        u16 v12 = field<u16>(model, 0x74);
        s32 v13 = v12 * 0xC;
        sizes->mScaleSize = v13;
        sizes->mScaleNum = v12;
        sizes->mSkeletonBufferSize = v11 + v13 + 3;
    }
    s32 v14 = model->mMeshNodeBitNum + 7;
    s32 meshBitBytes = (u32)v14 >> 3;
    if (meshBitBytes == 0) {
        meshBitBytes = 0;
        v16 = meshBitBytes;
    } else {
        sizes->mMeshBufferSize = sizes->mMeshBufferSize + meshBitBytes + 3;
        v16 = meshBitBytes;
    }
    sizes->mMeshBitNum = meshBitBytes;
    sizes->mMeshBitSize = v16;
    s32 cullingNum = model->mCullingNum;
    sizes->mBoundsBufferSize = sizes->mBoundsBufferSize + (cullingNum << 3) + 3;
    sizes->mCullingNum = cullingNum;
    sizes->mCullingSize = cullingNum << 3;
    s32 cullingNum2 = model->mCullingNum;
    s32 i = 0;
    if (cullingNum2 != 0) {
        do {
            H3dMeshCulling* h3dMeshCulling = &model->mCullings[i];
            i++;
            s32 nodeNum = h3dMeshCulling->mNodeNum;
            sizes->mBoundsBufferSize = sizes->mBoundsBufferSize + nodeNum * 0x18 + 3;
            cullingNum2 = model->mCullingNum;
        } while ((u32)cullingNum2 > (u32)i);
    }
    s32 v17 = cullingNum2 * 0xC;
    sizes->mRunsBufferSize = sizes->mRunsBufferSize + v17 + 3;
    sizes->mVisibleRunsNum = cullingNum2;
    sizes->mVisibleRunsSize = v17;
    s32 j = 0;
    if (model->mCullingNum != 0) {
        do {
            s32 runsBufferSize = sizes->mRunsBufferSize;
            H3dMeshCulling* h3dMeshCulling2 = &model->mCullings[j];
            j++;
            s32 v18 = field<s32>(h3dMeshCulling2, 0x14);
            s32 v19 = (u32)(v18 << 0x17) >> 0x18;
            if ((v18 & 1) != 0) v19++;
            sizes->mRunsBufferSize = (s32)(runsBufferSize + ((u32)(v19 << 0x18) >> 0x15)) + 3;
        } while ((u32)model->mCullingNum > (u32)j);
    }
}

void initSkeletonState(H3dBuildResult* out, H3dModel* model, H3dSkeletonState* skeleton, s32 buffer, H3dModelBufferSizes* sizes)
{
    WorkBlock block3;
    WorkBlock block2;
    WorkBuffer work;
    WorkBlock scaleBlock;
    WorkBlock block;
    s32 skeletonBufferSize = sizes->mSkeletonBufferSize;
    work.mPosition = buffer;
    work.mEnd = skeletonBufferSize + buffer;
    takeWork(&block, &work, sizes->mParentSize, 4);
    s32 parentNum = (u32)block.mSize >> 1;
    skeleton->mParents = (s16*)block.mAddress;
    skeleton->mParentNum = parentNum;
    for (s32 i = 0; (u32)parentNum > (u32)i; i++) {
    }
    takeWork(&block2, &work, sizes->mTransformSize, 4);
    s32 transformNum = (u32)block2.mSize >> 6;
    skeleton->mTransforms = (H3dBoneTransform*)block2.mAddress;
    skeleton->mTransformNum = transformNum;
    for (s32 j = 0; (u32)transformNum > (u32)j; j++) {
    }
    takeWork(&block3, &work, sizes->mMatrixSize, 4);
    s32 size = block3.mSize;
    skeleton->mMatrices = (sead::Matrix34f*)block3.mAddress;
    s32 matrixNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)size)) >> 32) >> 5;
    skeleton->mMatrixNum = matrixNum;
    for (s32 k = 0; (u32)matrixNum > (u32)k; k++) {
    }
    if (model->mBoneScaling == 2) {
        takeWork(&scaleBlock, &work, sizes->mScaleSize, 4);
        s32 size2 = scaleBlock.mSize;
        skeleton->mScales = (sead::Vector3f*)scaleBlock.mAddress;
        s32 scaleNum = (u32)(s32)(((s64)((u64)(u32)(s32)(s32)0xAAAAAAAB * (u32)size2)) >> 32) >> 3;
        skeleton->mScaleNum = scaleNum;
        for (s32 m = 0; (u32)scaleNum > (u32)m; m++) {
        }
    }
    s16* parents = skeleton->mParents;
    s32 boneIndex = 0;
    s32 hasBillboard = boneIndex;
    s16* parentEnd = &parents[skeleton->mParentNum];
    while (parents != parentEnd) {
        H3dBone* bone = &model->mBones[boneIndex];
        *parents = (u16)bone->mParent;
        nn::math::MTX34Inverse(&skeleton->mMatrices[boneIndex], &bone->mInverseBindMatrix);
        parents = &parents[1];
        boneIndex++;
        if ((s32)(bone->mFlags & 0x70000) != 0) hasBillboard = 1;
    }
    resetPose(model, skeleton);
    skeleton->mBoneScaling = model->mBoneScaling;
    if (hasBillboard != 0) skeleton->mFlags |= 1;
    out->mPosition = work.mPosition;
    out->mResult = 0;
}

void resetMaterialTextures(H3dModel* model, u16 material, H3dMaterialState* state)
{
    H3dMaterial* h3dMaterial = &model->mMaterials[material];
    H3dTexture* textures = h3dMaterial->mTextures[0];
    if (textures) {
        f32 unit0CommandNum = flt(textures->mUnit0CommandNum);
        u8 v = textures->mFormat;
        (f32&)state->mTexture0Commands = flt((s32)textures->mUnit0Commands);
        (f32&)state->mTexture0CommandNum = unit0CommandNum;
        u8 etc1Textures = state->mEtc1Textures;
        s32 v2 = v == 0xC ? 1 : 0;
        state->mEtc1Textures = v2 != 0 ? etc1Textures | 1 : etc1Textures & ~1;
    }
    H3dTexture* textures2 = h3dMaterial->mTextures[1];
    if (textures2) {
        f32 unit1CommandNum = flt(textures2->mUnit1CommandNum);
        s32 v3 = textures2->mFormat == 0xC ? 1 : 0;
        (f32&)state->mTexture1Commands = flt((s32)textures2->mUnit1Commands);
        (f32&)state->mTexture1CommandNum = unit1CommandNum;
        u8 etc1Textures2 = state->mEtc1Textures;
        state->mEtc1Textures = v3 != 0 ? etc1Textures2 | 2 : etc1Textures2 & ~2;
    }
    H3dTexture* textures3 = h3dMaterial->mTextures[2];
    if (textures3) {
        u32* unit2Commands = textures3->mUnit2Commands;
        s32 v4 = textures3->mFormat == 0xC ? 1 : 0;
        state->mTexture2CommandNum = textures3->mUnit2CommandNum;
        state->mTexture2Commands = unit2Commands;
        u8 etc1Textures3 = state->mEtc1Textures;
        state->mEtc1Textures = v4 != 0 ? etc1Textures3 | 4 : etc1Textures3 & ~4;
    }
}

ShaderEntry* ModelResourceMgr::findShaderEntry(H3dShader* shader)
{
    s32 i = 0;
    if (mShaderEntryNum > 0) {
        void* shaderEntries = mShaderEntries;
        s32 shaderEntryNum = mShaderEntryNum;
        for (;;) {
            s32 entry = (s32)((u32)shaderEntryNum > (u32)i ? (u8*)shaderEntries + i * 4 : (u8*)shaderEntries);
            if ((u32)field<s32>(field<s32>(entry, 0x0), 0x4) == (u32)(s32)shader) break;
            i++;
            if (shaderEntryNum <= i) return NULL;
        }
        if ((u32)shaderEntryNum > (u32)i) shaderEntries = (u8*)shaderEntries + i * 4;
        return (ShaderEntry*)field<s32>(shaderEntries, 0x0);
    }
    return NULL;
}
