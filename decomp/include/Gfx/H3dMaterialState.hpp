#pragma once

#include "Gfx/MeshDrawable.hpp"
#include "Math/Vector.hpp"
#include "Types.hpp"

class CommandWriter;
class H3dMaterialState;
struct S_0038789C_0_0;

// Bits of the flags: 1 lit, 0x10 fog, 0x20 polygon offset, 0x80 commands were rebuilt, 0x100 dirty, 0x200 colors, 0x400 combiner constants, 0x800 blend color, 0x1000 to 0x4000 texture coordinates and 0x8000 border colors changed.
// 0x154 bytes, as far as is known
class H3dMaterialState
{
public:
    u16 mFlags; // 0
    u8 mEtc1Textures; // 2
    u8 unk3[0x1];
    s32 mCommandNumMax; // 4
    u32 mConstantAssignment; // 8
    u32* mCurrentCommands; // C
    s32 mCurrentCommandNum; // 10
    u32* mCommands[2]; // 14
    s32 mCommandIndex; // 1C
    u16 mLightSetIndex; // 20
    u16 mFogIndex; // 22
    u32 mConstantColors[6]; // 24
    u32 mEmissionColor; // 3C
    u32 mAmbientColor; // 40
    u32 mDiffuseColor; // 44
    u32 mSpecular0Color; // 48
    u32 mSpecular1Color; // 4C
    u32 mBlendColor; // 50
    H3dTextureMatrices mTextureMatrices; // 54
    u8 unkE8[0x4];
    sead::Vector2f mTexCoordScale0; // EC
    f32 mTexCoordRotation0; // F4
    sead::Vector2f mTexCoordTranslation0; // F8
    u8 unk100[0x4];
    sead::Vector2f mTexCoordScale1; // 104
    f32 mTexCoordRotation1; // 10C
    sead::Vector2f mTexCoordTranslation1; // 110
    u8 unk118[0x4];
    sead::Vector2f mTexCoordScale2; // 11C
    f32 mTexCoordRotation2; // 124
    sead::Vector2f mTexCoordTranslation2; // 128
    u32 mBorderColors[3]; // 130
    u32* mTexture0Commands; // 13C
    s32 mTexture0CommandNum; // 140
    u32* mTexture1Commands; // 144
    s32 mTexture1CommandNum; // 148
    u32* mTexture2Commands; // 14C
    s32 mTexture2CommandNum; // 150
};

// Where the next GPU commands go; the first part of a CommandList. A call ends the current block, so its size is written afterward.
// 0x14 bytes, as far as is known
class CommandWriter
{
public:
    void call(u32* commands, s32 size); // 003CC090

    u32* mCurrent; // 0
    u32* mStart; // 4
    u32* mBlockStart; // 8
    u32* mBlockSizeAddress; // C
    s32 mFirstBlockSize; // 10
};

// 0x8 bytes, as far as is known
struct S_0038789C_0_0
{
    s32 unk0; // 0
    s32 unk4; // 4
};
