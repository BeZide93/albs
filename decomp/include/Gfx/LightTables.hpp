#pragma once

#include "Gfx/NameTree.hpp"
#include "Resource/H3dHeader.hpp"
#include "Types.hpp"

class H3dAnimation;
class H3dCamera;
class H3dCameraAnimation;
class H3dContents;
class H3dLut;
class H3dLutSampler;
class H3dMaterialState;
class H3dModel;
class H3dResource;
class H3dShader;
class H3dTexture;
class Light;
struct S_0010B380_54;
struct S_003FD1EC_30_30;
namespace sead { class Color4f; }

// A bch file that is ready to use.
// 0x34 bytes, as far as is known
class H3dResource
{
public:
    s32 undoRelocation(u32* relocation, s32 num, H3dResource* resource); // 003FC784
    void initShaders(WorkBuffer* work, WorkBuffer* commands, s32 commandSource, s32 commandAddress); // 003FC8DC
    s32 init(H3dHeader* header, H3dSections* sections); // 003FCCF8
    s32 unbind(); // 003FD0C8

    H3dSections mSections; // 0
    s32* mSavedAddresses; // 28
    H3dHeader* mHeader; // 2C
    H3dContents* mContents; // 30
};

// 0x4 bytes, as far as is known
struct S_003FD1EC_30_30
{
    H3dLut* unk0; // 0
};

// The tables of a bch file: for each kind the entries, how many, and the tree of their names.
// 0xb4 bytes, as far as is known
class H3dContents
{
public:
    H3dModel** mModels; // 0
    u16 mModelNum; // 4
    u8 unk6[0x2];
    H3dContents* unk8; // 8
    s32 unkC; // C
    const char* unk10; // 10
    s32 unk14; // 14
    H3dShader** mShaders; // 18
    u16 mShaderNum; // 1C
    u8 unk1E[0x6];
    H3dTexture** mTextures; // 24
    NameTree mTextureNames; // 28
    H3dLut** mLuts; // 30
    NameTree mLutNames; // 34
    Light** mLights; // 3C
    u16 mLightNum; // 40
    u8 unk42[0x6];
    H3dCamera** mCameras; // 48
    u8 unk4C[0x8];
    S_0010B380_54* unk54; // 54
    u8 unk58[0x8];
    H3dAnimation** mSkeletalAnims; // 60
    u16 mSkeletalAnimNum; // 64
    u8 unk66[0x6];
    H3dAnimation** mMaterialAnims; // 6C
    u16 mMaterialAnimNum; // 70
    u8 unk72[0x6];
    H3dAnimation** mVisibilityAnims; // 78
    u16 mVisibilityAnimNum; // 7C
    u8 unk7E[0x12];
    H3dCameraAnimation** mCameraAnims; // 90
    u8 unk94[0x20];
};

// 0xc bytes, as far as is known
class H3dLut
{
public:
    H3dLutSampler* mSamplers; // 0
    s32 mSamplerNum; // 4
    u8 unk8[0x4];
};

s32 bindLightLuts(Light* light, H3dResource* resource); // 003FD1EC
void setMaterialColor(H3dMaterialState* state, sead::Color4f* color, u32 componentMask, u16 target); // 003FD364
