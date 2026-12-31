#pragma once

#include "Gfx/NameTree.hpp"
#include "Types.hpp"

class H3dBone;
class H3dMaterial;
class H3dMesh;
class H3dMeshCulling;
class H3dModel;
class H3dResource;
struct S_004CFA28_;
struct S_004CFA28_24;
struct S_004CFA28_50;

// A model as its bch file has it.
// 0x94 bytes, as far as is known
class H3dModel
{
public:
    s32 bind(H3dResource* resource, s32 commandSource, s32 commands); // 003FC460

    u8 unk0; // 0
    u8 mBoneScaling; // 1
    u8 unk2[0x32];
    H3dMaterial* mMaterials; // 34
    NameTree mMaterialNames; // 38
    H3dMesh* mMeshes; // 40
    s32 mMeshNum; // 44
    u8 unk48[0x20];
    H3dMeshCulling* mCullings; // 68
    s32 mCullingNum; // 6C
    H3dBone* mBones; // 70
    NameTree mBoneNames; // 74
    const char* unk7C; // 7C
    s32 mMeshNodeBitNum; // 80
    const char* mName; // 84
    NameTree mMeshNodeNames; // 88
    H3dResource* mResource; // 90
};

// 0xc bytes, as far as is known
struct S_004CFA28_50
{
    u8 unk0[0x8];
    H3dModel* unk8; // 8
};

// 0x4 bytes, as far as is known
struct S_004CFA28_
{
    s32 unk0; // 0
};

// 0x18 bytes, as far as is known
struct S_004CFA28_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};
