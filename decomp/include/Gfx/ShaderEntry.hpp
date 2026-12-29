#pragma once

#include "Field/MapFieldExtra.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Gfx/MeshDrawable.hpp"
#include "Library/Gfx/BindSymbol.hpp"
#include "Math/Vector.hpp"
#include "Resource/H3dHeader.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class H3dMesh;
class H3dModel;
class H3dResource;
class ModelData;
class ModelResource;
struct S_002C3870__8;
class ShaderEntry;
namespace sead { class Heap; }

// 0x44 bytes, as far as is known
struct S_002C3870__8
{
    u8 unk0[0x40];
    H3dMesh* unk40; // 40
};

// Where the shader of a model wants its matrices, the light from the sky and the colors of the material.
// 0x48 bytes, as far as is known
class ShaderEntry
{
public:
    u8 mIndex; // 0
    u8 unk1[0x3];
    H3dShader* mShader; // 4
    nn::gr::BindSymbol mWorldMatrix; // 8
    nn::gr::BindSymbol mNormalMatrix; // 10
    nn::gr::BindSymbol mUniversal; // 18
    nn::gr::BindSymbol mGroundColor; // 20
    nn::gr::BindSymbol mSkyColor; // 28
    nn::gr::BindSymbol mSkyDirection; // 30
    nn::gr::BindSymbol mMaterialAmbient; // 38
    nn::gr::BindSymbol mMaterialDiffuse; // 40
};

// One model of a ModelResource, the pose and the materials it starts with, and the ActorModels that show it.
// 0x104 bytes, as far as is known
class ModelData
{
public:
    ModelData(); // 0016E460
    void init(sead::Heap* heap, ModelResource* resource, H3dResource* h3dResource, H3dModel* model); // 0016DAD0
    void onReload(sead::Heap* heap); // 0016E354
    void createMaterialStates(H3dMaterialStates* materials, sead::Heap* heap, sead::Heap* commandHeap); // 00522E7C
    void createSkeletonState(H3dSkeletonState* skeleton, sead::Heap* heap); // 00522E1C

    ModelResource* mResource; // 0
    H3dResource* mH3dResource; // 4
    H3dModel* mModel; // 8
    H3dMaterialStates mMaterialStates; // C
    s32 unk14; // 14
    H3dMaterialStates mSecondMaterialStates; // 18
    s32 unk20; // 20
    H3dMaterialStates* mCurrentMaterialStates; // 24
    H3dSkeletonState mSkeletonState; // 28
    H3dModelBufferSizes mBufferSizes; // 4C
    s32 mShaderEntryNum; // AC
    ShaderEntry** mShaderEntries; // B0
    s32 mDepthFlagNum; // B4
    bool* mIsDepthWriteOff; // B8
    s32 mAlphaFlagNum; // BC
    bool* mIsAlphaTestOn; // C0
    sead::ListImpl mActorModels; // C4
    sead::Vector3f mBoundCenter; // D0
    f32 mBoundRadius; // DC
    sead::Vector3f mBoundMin; // E0
    sead::Vector3f mBoundMax; // EC
    s32 mFragmentCommandNum; // F8
    u32** mFragmentCommands; // FC
    u8 unk100[0x4];
};
