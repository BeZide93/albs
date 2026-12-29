#pragma once

#include "Layout/GameDrawVisitor.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class CommandBuffer;
class CtpkFile;
class CtpkResource;
class CtpkTexture;
struct S_0011E668;
struct S_C_006D3C04_B8;
namespace nn { namespace gr { class TextureUnit; } }
namespace sead { class Heap; }

// 0x8 bytes, as far as is known
struct S_0011E668
{
    u8 unk0[0x6];
    u16 unk6; // 6
};

// 0xc bytes, as far as is known
struct S_C_006D3C04_B8
{
    s32 unk0; // 0
    s32 unk4; // 4
    s32 unk8; // 8
};

// 0x20 bytes, as far as is known
class CtpkTexture
{
public:
    s32 mPathOffset; // 0
    s32 mDataSize; // 4
    s32 mDataOffset; // 8
    s32 mFormat; // C
    u16 mWidth; // 10
    u16 mHeight; // 12
    u8 mMipLevelNum; // 14
    u8 mType; // 15
    u16 mCubeDirection; // 16
    s32 mMipSizesOffset; // 18
    s32 mTimeStamp; // 1C
};

// A package of textures (.ctpk), with a finished texture unit and its commands for each of them.
// 0xc4 bytes, as far as is known
class CtpkResource : public GameResource
{
public:
    SEAD_RTTI_OVERRIDE(CtpkResource, GameResource);
    virtual void doCreate(u8* buffer, u32 size, sead::Heap* heap); // 0023480C v18

    s32 mCommandBufferNum; // B4
    CommandBuffer* mCommandBuffers; // B8
    s32 mTextureUnitNum; // BC
    nn::gr::TextureUnit* mTextureUnits; // C0
};

void* getCtpkTextureData(s32* mipLevelNum, s32* mipSizes, CtpkFile* file, s32 index); // 0011E4B4
bool getCtpkTexture(CtpkTexture* texture, CtpkFile* file, s32 index); // 0011E5E0
s32 getCtpkTextureNum(CtpkFile* file); // 0011E668
