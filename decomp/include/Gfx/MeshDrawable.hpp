#pragma once

#include "Gfx/Drawable.hpp"
#include "Gfx/H3dTexCoord.hpp"
#include "Gfx/LightCommandsSlot.hpp"
#include "Gfx/LightMgr.hpp"
#include "Gfx/S_001150CC.hpp"
#include "Gfx/Vector4f.hpp"
#include "Math/Vector.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class ActorModel;
class CommandWriter;
class DepthRange;
class H3dBoneTransform;
class H3dMaterial;
class H3dMaterialParams;
class H3dMaterialState;
class H3dMesh;
class H3dShader;
class H3dShaderProgram;
class H3dSkeletonState;
class H3dSubMesh;
class H3dTexture;
class H3dTextureMatrices;
class JointCallback;
class LightCommands;
class MaterialHookList;
class MeshDrawable;
class RenderContext;
class RenderEnvironment;
struct S_00170378_8;
struct S_00170378_8_8C;
struct S_00170378_8_8C_20;
struct S_003CBAE4;
struct S_003CBB00_80;
struct S_003CBC1C;
struct S_003CBE84;
struct S_003CC030;
struct S_003CC230;
struct S_004CF6E0_150;
struct S_00562930_;
struct S_00562A88;
struct S_0056497C_;
struct S_00564C14_0_D0;
struct S_005681C0_24;
struct S_005681C0_8;
struct S_005681C0_B0;
class ShaderBinaryHeader;
class ShaderEntry;
namespace nn { namespace gr { class FragmentLight; } }
namespace nn { namespace gr { class LightSource; } }
namespace sead { class Heap; }
namespace sead { class Matrix44f; }

// The pose of a model. mFlags is 1 if any of its bones is a billboard.
// 0x24 bytes, as far as is known
class H3dSkeletonState
{
public:
    void updateMatrices(sead::Matrix34f* root); // 00676BF4
    void updateMatricesMaya(sead::Matrix34f* root); // 006772EC
    void updateMatricesSoftimage(sead::Matrix34f* root); // 00677B90
    void updateMatricesWithCallback(sead::Matrix34f* root, JointCallback* callback); // 00676F18
    void updateMatricesMayaWithCallback(sead::Matrix34f* root, JointCallback* callback); // 006776F8
    void updateMatricesSoftimageWithCallback(sead::Matrix34f* root, JointCallback* callback); // 00677FEC

    u8 mFlags; // 0
    u8 mBoneScaling; // 1
    u8 unk2[0x2];
    s16* mParents; // 4
    s32 mParentNum; // 8
    H3dBoneTransform* mTransforms; // C
    s32 mTransformNum; // 10
    sead::Matrix34f* mMatrices; // 14
    s32 mMatrixNum; // 18
    sead::Vector3f* mScales; // 1C
    s32 mScaleNum; // 20
};

// Recorded commands for each set of lights, for both eyes, two buffers that take turns.
// 0x64 bytes, as far as is known
class LightCommands
{
public:
    LightCommands() : mLights(NULL), mLightSetNum(0), mBufferIndex(0), mExtraCommandSize(0), unk54(0), unk58(0), unk5C(0), unk60(0) {}
    void initialize(void* buffer, s32 lightSetNum, s32 extraCommandSize, bool isRightEye); // 003FA4EC
    void record(); // 003FA6B0

    RecordedLight* mLights; // 0
    s32 mLightSetNum; // 4
    LightCommandBuffer mBuffers[2]; // 8
    s32 mBufferIndex; // 48
    bool mIsRightEye; // 4C
    u8 unk4D[0x3];
    s32 mExtraCommandSize; // 50
    s32 unk54; // 54
    s32 unk58; // 58
    s32 unk5C; // 5C
    s32 unk60; // 60
};

// What the GPU is already set to while drawables are drawn, so that only what differs gets written.
// 0x1c bytes, as far as is known
class RenderContext
{
public:
    ShaderBinaryHeader* mShaderBinary; // 0
    s16 mVertexProgram; // 4
    s16 mGeometryProgram; // 6
    Drawable* mLastDrawable; // 8
    sead::Matrix34f* mViewMatrix; // C
    RenderEnvironment* mEnvironment; // 10
    s32 mMaterialId; // 14
    bool mHasMaterialChanges; // 18
    s8 mFogIndex; // 19
    s16 mLightSetIndex; // 1A
};

// 0x24 bytes, as far as is known
struct S_00170378_8_8C
{
    u8 unk0[0x20];
    S_00170378_8_8C_20* unk20; // 20
};

// 0x4 bytes, as far as is known
struct S_00170378_8_8C_20
{
    s32 unk0; // 0
};

// 0x40 bytes, as far as is known
struct S_003CBC1C
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_001150CC unk8; // 8
    u8 unk3C[0x4];
};

// 0x8 bytes, as far as is known
struct S_00564C14_0_D0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x10 bytes, as far as is known
struct S_003CBAE4
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
};

// Positions are 16-bit, attenuations 20-bit floats, as the GPU takes them.
// 0x2c bytes, as far as is known
class nn::gr::LightSource
{
public:
    LightSource(); // 003CBC74
    u32* makeCommand(u32* command); // 00562978
    u32* makeColorCommand(u32* command); // 00562A88

    u8 mIndex; // 0
    bool mIsTwoSided; // 1
    bool mUsesGeometricFactor0; // 2
    bool mUsesGeometricFactor1; // 3
    u8 mDiffuseColor[3]; // 4
    u8 mAmbientColor[3]; // 7
    u8 mSpecular0Color[3]; // A
    u8 mSpecular1Color[3]; // D
    u32 mPositionXY; // 10
    u32 mPositionZ; // 14
    bool mIsDirectional; // 18
    u8 unk19[0x3];
    u32 mAttenuationBias; // 1C
    u32 mAttenuationScale; // 20
    u32 mSpotDirectionXY; // 24
    u32 mSpotDirectionZ; // 28
};

// 0xfb4 bytes, as far as is known
struct S_003CC230
{
    s32 unk0; // 0
    s32 unk4; // 4
    LightMgr unk8; // 8
};

// 0x94 bytes, as far as is known
class H3dTextureMatrices
{
public:
    bool update(H3dMaterialState* state, RenderEnvironment* environment); // 003FA8AC

    sead::Vector4f mRows[8]; // 0
    sead::Vector2f mTranslation; // 80
    u8 unk88[0x8];
    bool mHasTranslation; // 90
    u8 unk91[0x3];
};

// 0x2c bytes, as far as is known
class H3dMaterial
{
public:
    void applyPrepared(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment); // 00564C14
    void prepareAndApply(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment); // 005655D0
    void applyDirectly(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment); // 00565B8C
    void writeLightLuts(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment); // 00565904
    void writeChanges(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment); // 00565204
    s32 writeFog(CommandWriter* writer, H3dMaterialState* state, RenderEnvironment* environment, s32 lastFogIndex); // 00565130
    void writeLuts(CommandWriter* writer, nn::gr::FragmentLight* light); // 00565A10
    void calcLightColors(RenderEnvironment* environment, H3dMaterialState* state); // 00564DA0
    void writeLightColors(CommandWriter* writer, RenderEnvironment* environment, H3dMaterialState* state); // 00565D80

    H3dMaterialParams* mParams; // 0
    H3dTexture* mTextures[3]; // 4
    u32* mTextureCommands; // 10
    s32 mTextureCommandNum; // 14
    u8 unk18[0x4];
    const char* mTextureNames[3]; // 1C
    const char* mName; // 28
};

// 0x28 bytes, as far as is known
class H3dShader
{
public:
    ShaderBinaryHeader* mBinary; // 0
    s32 mBinarySize; // 4
    u32* mCommands; // 8
    s32 mCommandNum; // C
    u32* mConstantCommands; // 10
    s32 mConstantCommandNum; // 14
    u32* mResetCommands; // 18
    s32 mResetCommandNum; // 1C
    s16 mVertexProgram; // 20
    s16 mGeometryProgram; // 22
    H3dShaderProgram* mProgram; // 24
};

// 0x38 bytes, as far as is known
struct S_005681C0_8
{
    u8 unk0[0x34];
    H3dMaterial* unk34; // 34
};

// 0x4 bytes, as far as is known
struct S_005681C0_B0
{
    ShaderEntry* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_005681C0_24
{
    H3dMaterialState* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_0056497C_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_003CBB00_80
{
    sead::Heap* unk0; // 0
    s32 unk4; // 4
};

// 0x94 bytes, as far as is known
struct S_00170378_8
{
    u8 unk0[0x8c];
    S_00170378_8_8C* unk8C; // 8C
    u16* unk90; // 90
};

// 0x18 bytes, as far as is known
struct S_003CC030
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
};

// Bits of the fragment flags: 1 recalculates bump normals, 2 clamps highlights, 4 and 8 distribution tables, 0x10 reflection tables, 0x20 and 0x40 geometric factors. The frame access offset is where the depth and color access commands lie in the fragment commands.
// 0x108 bytes, as far as is known
class H3dMaterialParams
{
public:
    s32 mId; // 0
    u16 mFlags; // 4
    u8 mFragmentFlags; // 6
    u8 mFrameAccessOffset; // 7
    H3dShader* mShader; // 8
    H3dTexCoord mTexCoords[3]; // C
    u16 mLightSetIndex; // 54
    u16 mFogIndex; // 56
    u32 mEmissionColor; // 58
    u32 mAmbientColor; // 5C
    u32 mDiffuseColor; // 60
    u32 mSpecular0Color; // 64
    u32 mSpecular1Color; // 68
    u32 mConstantColors[6]; // 6C
    u32 mBlendColor; // 84
    u8 unk88[0x4];
    void* mLuts[6]; // 8C
    u8 mLayerConfig; // A4
    u8 mFresnelSelector; // A5
    u8 mBumpMode; // A6
    u8 mBumpTexture; // A7
    u32 mLutInputCommands[6]; // A8
    u32 mConstantAssignment; // C0
    f32 mPolygonOffset; // C4
    u32* mCalledFragmentCommands; // C8
    s32 mFragmentCommandNum; // CC
    u32* mFragmentCommands; // D0
    u8 unkD4[0x34];
};

// 0x27 bytes, as far as is known
struct S_004CF6E0_150
{
    u8 unk0[0x10];
    u8 unk10; // 10
    u8 unk11; // 11
    u8 unk12; // 12
    u8 unk13[0x11];
    u8 unk24; // 24
    u8 unk25; // 25
    u8 unk26; // 26
};

// 0x38 bytes, as far as is known
struct S_00562930_
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    s32 unk18; // 18
    s32 unk1C; // 1C
    s32 unk20; // 20
    s32 unk24; // 24
    s32 unk28; // 28
    s32 unk2C; // 2C
    s32 unk30; // 30
    s32 unk34; // 34
};

// 0x70 bytes, as far as is known
struct S_003CBE84
{
    s32 unk0; // 0
    s32 unk4; // 4
    S_003CBC1C unk8; // 8
    u8 unk48[0x28];
};

// Skinning: 1 smooth, 2 rigid.
// 0x34 bytes, as far as is known
class H3dSubMesh
{
public:
    u8 mSkinning; // 0
    u8 unk1[0x1];
    u16 mBoneIndexNum; // 2
    u16 mBoneIndices[20]; // 4
    u32* mCommands; // 2C
    s32 mCommandNum; // 30
};

// 0x1b0 bytes, as far as is known
class nn::gr::FragmentLight
{
public:
    FragmentLight(); // 003CBCDC
    static u32* makeDisableCommand(u32* command, bool isDummyUsed); // 003CBC1C
    u32* makeCommand(u32* command, bool isDummyUsed); // 005626C0
    u32* makeLightCommand(u32* command); // 00562930

    u8 mAmbientColor[3]; // 0
    u8 unk3[0x1];
    nn::gr::LightSource mSources[8]; // 4
    bool mIsSourceEnabled[8]; // 164
    bool mIsSpotEnabled[8]; // 16C
    bool mIsDistanceAttenuationEnabled[8]; // 174
    bool mIsShadowEnabled[8]; // 17C
    u8 mLayerConfig; // 184
    u8 mFresnelSelector; // 185
    u8 mShadowTexture; // 186
    u8 mBumpMode; // 187
    u8 mBumpTexture; // 188
    bool mIsPrimaryShadowEnabled; // 189
    bool mIsSecondaryShadowEnabled; // 18A
    bool mIsAlphaShadowEnabled; // 18B
    bool mIsShadowInverted; // 18C
    bool mIsBumpRecalculated; // 18D
    bool mClampsHighlights; // 18E
    bool mIsDistribution0Enabled; // 18F
    bool mIsDistribution1Enabled; // 190
    bool mIsReflectionEnabled; // 191
    u8 unk192[0x2];
    u8 mDistribution0LutInput; // 194
    bool mIsDistribution0LutAbsolute; // 195
    u8 mDistribution0LutScale; // 196
    u8 unk197[0x1];
    u8 mDistribution1LutInput; // 198
    bool mIsDistribution1LutAbsolute; // 199
    u8 mDistribution1LutScale; // 19A
    u8 unk19B[0x1];
    u8 mSpotLutInput; // 19C
    bool mIsSpotLutAbsolute; // 19D
    u8 mSpotLutScale; // 19E
    u8 unk19F[0x1];
    u8 mFresnelLutInput; // 1A0
    bool mIsFresnelLutAbsolute; // 1A1
    u8 mFresnelLutScale; // 1A2
    u8 unk1A3[0x1];
    u8 mReflectionBlueLutInput; // 1A4
    bool mIsReflectionBlueLutAbsolute; // 1A5
    u8 mReflectionBlueLutScale; // 1A6
    u8 unk1A7[0x1];
    u8 mReflectionGreenLutInput; // 1A8
    bool mIsReflectionGreenLutAbsolute; // 1A9
    u8 mReflectionGreenLutScale; // 1AA
    u8 unk1AB[0x1];
    u8 mReflectionRedLutInput; // 1AC
    bool mIsReflectionRedLutAbsolute; // 1AD
    u8 mReflectionRedLutScale; // 1AE
    u8 unk1AF[0x1];
};

// 0x58 bytes, as far as is known
struct S_00562A88
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
    s32 unkC; // C
    s32 unk10; // 10
    s32 unk14; // 14
    S_003CBC1C unk18; // 18
};

// 0xac bytes, as far as is known
class MeshDrawable : public Drawable
{
public:
    SEAD_RTTI_OVERRIDE(MeshDrawable, Drawable);
    MeshDrawable(ActorModel* model, H3dMesh* mesh); // 001712B4
    virtual bool draw(s32 pass, CommandWriter* writer); // 00170328 v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual bool isDrawnIn(s32 pass); // 005234B8 v10
    virtual void postUpdate(); // 0017089C v14
    void writeShader(CommandWriter* writer, RenderContext* context, sead::Matrix34f* viewMatrix); // 00170378
    void drawMesh(CommandWriter* writer); // 00170558
    void applyMaterial(CommandWriter* writer, bool isWritingShader); // 001708A0

    ActorModel* mModel; // 8C
    H3dMesh* mMesh; // 90
    H3dMaterial* mMaterial; // 94
    ShaderEntry* mShader; // 98
    bool mIsVisible; // 9C
    u8 unk9D[0x3];
    s32 mPartIndex; // A0
    u16 mDepthReadBits; // A4
    u16 mDepthWriteBits; // A6
    MaterialHookList* mHooks; // A8
};

u32* writeBufferFlush(u32* command); // 003CBAE4
s32 toFloat16(f32 value); // 003CBDDC
s32 toFloat24(f32 value); // 003CBE20
u32* writeUniform(u32* command, s32 index, sead::Vector4f* values, s32 num); // 003CBE84
u32* writeCommandJump(u32* commands, bool isSecondBuffer); // 003CC030
void restartCommands(u32** writer, u32* commands); // 003CC054
u32* padCommands(u32* commands, s32 size); // 003CC1E4
u32* writeCommandCall(u32* commands, u32** returnSizeAddress, u32* target, s32 size); // 003CC230
void writeRecordedLights(CommandWriter* writer, H3dMaterialState* state, LightCommands* lights); // 003FC2F8
bool isWritingDepth(Drawable* drawable); // 00523510
u32* writePolygonOffset(DepthRange* range, u32* command, f32 offset); // 0056497C

extern s32 data_007270F8;
extern sead::Matrix44f sIdentityMtx44;
