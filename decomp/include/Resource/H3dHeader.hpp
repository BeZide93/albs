#pragma once

#include "Library/Gfx/BindSymbol.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class H3dAnimElement;
class H3dBuildResult;
class H3dCommandList;
class H3dContents;
class H3dHeader;
class H3dMaterialState;
class H3dModel;
class H3dModelBufferSizes;
class H3dRelocateResult;
class H3dResource;
class H3dSections;
class H3dShaderProgram;
class H3dSkeletonState;
class H3dTexture;
class Light;
class ModelResource;
struct S_00133600_FC;
struct S_00133600_FC_0;
struct S_00133600__18;
struct S_00133600__C;
struct S_00133870_20;
struct S_00133870_2C;
struct S_00133870_4;
struct S_00133870_4_24;
struct S_00133870_8;
struct S_00133870_A0;
struct S_0016E354_C8;
struct S_0023387C;
struct S_0023387C_0;
struct S_003CA380_B0;
struct S_003CA380_B8;
struct S_003CA380_C0;
struct S_003CA380_C4;
struct S_003CA380_C8;
struct S_003CA75C;
struct S_003CA75C_;
struct S_003CB3DC_B8;
struct S_003FB084_30_24;
struct S_003FB084__0;
struct S_003FC784;
struct S_003FC784__28;
struct S_003FC784__30_0;
struct S_003FC784__30_3C;
struct S_003FCE5C_;
struct S_0056613C_;
struct S_0056613C_10;
struct S_0056613C_8;
struct S_00566350_;
class ShaderBinaryHeader;
class ShaderProgramHeader;
class WorkBuffer;
namespace nn { namespace gr { class TextureUnit; } }

// 0x4 bytes, as far as is known
struct S_00133870_A0
{
    u16 unk0; // 0
    u8 unk2[0x2];
};

// 0x28 bytes, as far as is known
struct S_00133870_20
{
    u8 unk0[0x24];
    s8 unk24; // 24
    u8 unk25[0x3];
};

// 0x18 bytes, as far as is known
struct S_00133870_2C
{
    s32 unk0; // 0
    f32 unk4; // 4
    f32 unk8; // 8
    f32 unkC; // C
    s32 unk10; // 10
    s8 unk14; // 14
    u8 unk15[0x3];
};

// 0x4 bytes, as far as is known
struct S_00133870_8
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
struct S_00133600_FC_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// Start of a bch file ("BCH", the binary format of the library H3D).
// 0x44 bytes, as far as is known
class H3dHeader
{
public:
    u32 mMagic; // 0
    u8 mMinVersion; // 4
    u8 mVersion; // 5
    u8 unk6[0x22];
    s32 mCommandSize; // 28
    s32 mRawDataSize; // 2C
    s32 mRawExtSize; // 30
    s32 mRelocationSize; // 34
    s32 mWorkSize; // 38
    s32 mWorkCommandSize; // 3C
    u8 mFlags; // 40
    u8 unk41[0x1];
    u16 mAddressNum; // 42
};

// 0x4 bytes, as far as is known
struct S_0023387C
{
    S_0023387C_0* unk0; // 0
};

// 0x1c bytes, as far as is known
struct S_0023387C_0
{
    u8 unk0[0x18];
    s32 unk18; // 18
};

// 0x28 bytes, as far as is known
struct S_00133870_4
{
    u8 unk0[0x24];
    S_00133870_4_24* unk24; // 24
};

// 0x18 bytes, as far as is known
struct S_00133870_4_24
{
    u8 unk0[0x14];
    s32 unk14; // 14
};

// Start of a compiled shader ("DVLB").
// 0x8 bytes, as far as is known
class ShaderBinaryHeader
{
public:
    u32 mMagic; // 0
    s32 mProgramNum; // 4
};

// 0x40 bytes, as far as is known
struct S_003CA75C_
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
    s32 unk38; // 38
    s32 unk3C; // 3C
};

// 0x8 bytes, as far as is known
struct S_003CA75C
{
    s32 unk0; // 0
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003CB3DC_B8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00133600__18
{
    const char* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003FB084_30_24
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class H3dCommandList
{
public:
    u32* mCommands; // 0
    s32 mNum; // 4
};

// 0x4 bytes, as far as is known
struct S_003FC784
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class WorkBuffer
{
public:
    s32 mPosition; // 0
    s32 mEnd; // 4
};

// Makes the commands that select a vertex shader, and a geometry shader if there is one. mGeometryProgram is -1 without one.
// 0x104 bytes, as far as is known
class H3dShaderProgram
{
public:
    void init(ShaderBinaryHeader* binary, s32 vertexProgram, s32 geometryProgram, void* buffer); // 003CA380
    void assignBuffer(void* buffer); // 003CA554
    u32* writeOutputCommands(u32* commands, s32 vertexProgram, s32 geometryProgram); // 003CA75C
    void calcCommandOffsets(); // 003CB134
    void writeConstantCommands(); // 003CB3DC
    void clear(); // 003CB558
    u32* writeFullCommands(u32* commands); // 005613D4
    u32* writeDataCommands(u32* commands, s32 reg, u32* data, s32 num); // 00561600
    u32* writeCommands(u32* commands, bool isWithPrologue); // 00561808
    s32 calcBufferSize(ShaderBinaryHeader* binary); // 00561964

    s32 mVertexProgram; // 0
    s32 mGeometryProgram; // 4
    s32 mOutputIndex; // 8
    u8 mProgramNum; // C
    u8 unkD[0x3];
    ShaderProgramHeader* mPrograms[32]; // 10
    u32* mCode; // 90
    s32 mCodeNum; // 94
    u32* mSwizzles; // 98
    s32 mSwizzleNum; // 9C
    u8 mPrimitiveMode; // A0
    u8 unkA1[0x3];
    u32 mVertexBools; // A4
    u32 mGeometryBools; // A8
    u32* mOutputCommands; // AC
    s32* mOutputCommandNums; // B0
    u32* mConstantCommands; // B4
    s32* mConstantCommandNums; // B8
    s32 mGeometryProgramNum; // BC
    s32* mConstantCommandOffsets; // C0
    s32* mOutputIndices; // C4
    s32* mOutputCommandOffsets; // C8
    nn::gr::BindSymbol mTextureMatrix0; // CC
    nn::gr::BindSymbol mTextureMatrix1; // D4
    nn::gr::BindSymbol mTextureMatrix2; // DC
    nn::gr::BindSymbol mTextureTranslation; // E4
    nn::gr::BindSymbol mTexCoordMap; // EC
    nn::gr::BindSymbol mMaterialAmbient; // F4
    nn::gr::BindSymbol mMaterialDiffuse; // FC
};

// 0x4 bytes, as far as is known
struct S_003FCE5C_
{
    s32 unk0; // 0
};

// 0x8 bytes, as far as is known
class H3dRelocateResult
{
public:
    s32* mSavedAddresses; // 0
    s32 mResult; // 4
};

// 0x4 bytes, as far as is known
struct S_003CA380_B8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003CA380_C0
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003CA380_C8
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003CA380_B0
{
    s32 unk0; // 0
};

// One program of a compiled shader ("DVLE").
// 0x40 bytes, as far as is known
class ShaderProgramHeader
{
public:
    u8 unk0[0x6];
    bool mIsGeometry; // 6
    bool mMergesOutputs; // 7
    s32 mStart; // 8
    u8 unkC[0x8];
    u8 mGeometryMode; // 14
    u8 mFirstConstant; // 15
    u8 mFullVertexNum; // 16
    u8 mVertexNum; // 17
    s32 mConstantOffset; // 18
    s32 mConstantNum; // 1C
    u8 unk20[0x8];
    s32 mOutputOffset; // 28
    s32 mOutputNum; // 2C
    s32 mUniformOffset; // 30
    s32 mUniformNum; // 34
    s32 mSymbolOffset; // 38
    u8 unk3C[0x4];
};

// 0x4 bytes, as far as is known
struct S_0056613C_
{
    s32 unk0; // 0
};

// How much memory the state of a model takes: first the sum for each buffer, then number and size of each part.
// 0x60 bytes, as far as is known
class H3dModelBufferSizes
{
public:
    s32 mMaterialBufferSize; // 0
    s32 mCommandBufferSize; // 4
    s32 mSkeletonBufferSize; // 8
    s32 mMeshBufferSize; // C
    s32 mBoundsBufferSize; // 10
    s32 mRunsBufferSize; // 14
    s32 mMaterialStateNum; // 18
    s32 mMaterialStateSize; // 1C
    s32 mCommandNum; // 20
    s32 mCommandSize; // 24
    s32 mParentNum; // 28
    s32 mParentSize; // 2C
    s32 mTransformNum; // 30
    s32 mTransformSize; // 34
    s32 mMatrixNum; // 38
    s32 mMatrixSize; // 3C
    s32 mScaleNum; // 40
    s32 mScaleSize; // 44
    s32 mMeshBitNum; // 48
    s32 mMeshBitSize; // 4C
    s32 mCullingNum; // 50
    s32 mCullingSize; // 54
    s32 mVisibleRunsNum; // 58
    s32 mVisibleRunsSize; // 5C
};

// 0x40 bytes, as far as is known
struct S_0056613C_8
{
    u8 unk0[0x40];
};

// 0x8 bytes, as far as is known
struct S_0056613C_10
{
    u8 unk0[0x8];
};

// 0x48 bytes, as far as is known
struct S_00566350_
{
    u8 unk0[0x8];
    s32 unk8; // 8
    u8 unkC[0x20];
    s32 unk2C; // 2C
    u8 unk30[0x4];
    s32 unk34; // 34
    u8 unk38[0x4];
    s32 unk3C; // 3C
    u8 unk40[0x4];
    s32 unk44; // 44
};

// 0x4 bytes, as far as is known
struct S_003FB084__0
{
    H3dTexture* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00133600__C
{
    H3dAnimElement* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_00133600_FC
{
    S_00133600_FC_0* unk0; // 0
};

// 0xc bytes, as far as is known
struct S_0016E354_C8
{
    u8 unk0[0x4];
    S_0016E354_C8* unk4; // 4
    s32 unk8; // 8
};

// 0x8 bytes, as far as is known
struct S_003CA380_C4
{
    u8 unk0[0x4];
    s32 unk4; // 4
};

// 0x4 bytes, as far as is known
struct S_003FC784__28
{
    s32 unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003FC784__30_0
{
    H3dModel* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_003FC784__30_3C
{
    Light* unk0; // 0
};

// Where the parts of a bch file are, and the buffers it needs besides.
// 0x28 bytes, as far as is known
class H3dSections
{
public:
    H3dContents* mContents; // 0
    const char* mStrings; // 4
    void* mCommands; // 8
    void* mRawData; // C
    void* mRawExt; // 10
    u32* mRelocation; // 14
    void* mWork; // 18
    void* mWorkCommands; // 1C
    void* mCommandSource; // 20
    void* mWorkCommandSource; // 24
};

u32* writeShaderPrologue(u32* commands, bool isGeometryUsed, s32 mode); // 003CB2EC
void writeTextureCommands(s32 a0, H3dCommandList* list, nn::gr::TextureUnit* unit, s32 a3, s32 a4, s32 a5, s32 commandSource, s32 commands); // 003FC354
void relocateH3d(H3dRelocateResult* out, H3dResource* resource, u32* relocation, s32 num, H3dSections* sections, H3dHeader* header, WorkBuffer* work); // 003FCE5C
bool findBindSymbol(H3dShaderProgram* shader, nn::gr::BindSymbol* symbol, const char* name); // 005616A0
void calcModelBufferSizes(H3dModel* model, H3dModelBufferSizes* sizes, s32* textureUnitNum); // 0056613C
void initSkeletonState(H3dBuildResult* out, H3dModel* model, H3dSkeletonState* skeleton, s32 buffer, H3dModelBufferSizes* sizes); // 00566350
void resetMaterialTextures(H3dModel* model, u16 material, H3dMaterialState* state); // 00566C34

extern bool sLoadsToVram;
extern bool sCleansUpOnDelete;
extern ModelResource* sTextureResource;
extern const char* sLoadingName;
