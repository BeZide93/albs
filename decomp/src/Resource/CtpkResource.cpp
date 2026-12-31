#include "Resource/CtpkResource.hpp"

#include "Effect/Emitter.hpp"
#include "Gfx/PrimitiveRenderer.hpp"
#include "Gfx/TextureFilter.hpp"
#include "Gfx/TextureType.hpp"
#include "Heap/Heap.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/ThreadStart.hpp"
#include "Menu/CtpkFile.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void func_00103D1C();
void func_003CD3DC();

void* getCtpkTextureData(s32* mipLevelNum, s32* mipSizes, CtpkFile* file, s32 index)
{
    s32* p = mipLevelNum;
    s32 v = 0;
    if ((u32)(s32)p != (u32)v) {
        p = mipSizes;
        v = 0;
        if ((u32)(s32)p != (u32)v) {
            p = &file->unk0;
            v = 0;
        }
    }
    if ((u32)(s32)p != (u32)v && index >= 0 && file->mTextureNum > index) {
        CtpkFile* ctpkFile = &file[index];
        if ((s32)((u8*)ctpkFile + 0x20) != 0) {
            u8 mipNum = field<u8>(ctpkFile, 0x34);
            s32 sizes = (s32)((u8*)file + field<s32>(ctpkFile, 0x38) * 4);
            *mipLevelNum = mipNum;
            if (mipNum > 0) {
                s32 v4 = sizes - 4;
                s32* outSizes = &mipSizes[-1];
                if ((mipNum & 1) != 0) {
                    s32 v5 = field<s32>(v4, 0x4);
                    v4 += 4;
                    outSizes[1] = v5;
                    outSizes = &outSizes[1];
                }
                s32 mipLevelNum2 = *mipLevelNum;
                s32 pairNum = mipLevelNum2 >> 1;
                if (pairNum != 0) {
                    do {
                        pairNum--;
                        outSizes[1] = field<s32>(v4, 0x4);
                        s32 v7 = field<s32>(v4, 0x8);
                        v4 += 8;
                        outSizes[2] = v7;
                        outSizes = &outSizes[2];
                    } while (pairNum != 0);
                }
            }
            return (u8*)file + file->mDataOffset + field<s32>(ctpkFile, 0x28);
        }
    }
    return NULL;
}

bool getCtpkTexture(CtpkTexture* texture, CtpkFile* file, s32 index)
{
    if (!file || !texture || index < 0 || file->mTextureNum <= index) return false;
    CtpkFile* ctpkFile = &file[index];
    texture->mPathOffset = field<s32>(ctpkFile, 0x20);
    texture->mDataSize = field<s32>(ctpkFile, 0x24);
    texture->mDataOffset = field<s32>(ctpkFile, 0x28);
    texture->mFormat = field<s32>(ctpkFile, 0x2C);
    texture->mWidth = field<u16>(ctpkFile, 0x30);
    texture->mHeight = field<u16>(ctpkFile, 0x32);
    texture->mMipLevelNum = field<u8>(ctpkFile, 0x34);
    texture->mType = field<u8>(ctpkFile, 0x35);
    texture->mCubeDirection = field<u16>(ctpkFile, 0x36);
    texture->mMipSizesOffset = field<s32>(ctpkFile, 0x38);
    texture->mTimeStamp = field<s32>(ctpkFile, 0x3C);
    return true;
}

s32 getCtpkTextureNum(CtpkFile* file)
{
    if (file) file = (CtpkFile*)file->mTextureNum;
    return (s32)file;
}

void CtpkResource::doCreate(u8* buffer, u32 size, sead::Heap* heap)
{
    CtpkTexture texture;
    s32 mipSizes[20];
    s32 b40[3];
    s32 ctpkTextureNum = getCtpkTextureNum((CtpkFile*)buffer);
    if (ctpkTextureNum > 0) {
        void* p = operator new[](ctpkTextureNum * 0xC, heap, 4);
        if (p) __aeabi_vec_ctor_nocookie_nodtor(p, (void*)&func_00103D1C, 0xC, ctpkTextureNum);
        if (p) {
            mCommandBuffers = (CommandBuffer*)p;
            mCommandBufferNum = ctpkTextureNum;
        }
    }
    if (ctpkTextureNum > 0) {
        void* p3 = operator new[](ctpkTextureNum * 0xA8, heap, 4);
        if (p3) __aeabi_vec_ctor_nocookie_nodtor(p3, (void*)&func_003CD3DC, 0xA8, ctpkTextureNum);
        if (p3) {
            mTextureUnits = (nn::gr::TextureUnit*)p3;
            mTextureUnitNum = ctpkTextureNum;
        }
    }
    s32 i = 0;
    if (ctpkTextureNum > 0) {
        do {
            nn::gr::TextureUnit* textureUnit = (u32)mTextureUnitNum <= (u32)i ? mTextureUnits : &mTextureUnits[i];
            getCtpkTexture(&texture, (CtpkFile*)buffer, (s16)i);
            b40[1] = (s32)getCtpkTextureData((s32*)b40, (s32*)mipSizes, (CtpkFile*)buffer, (s16)i);
            CommandBuffer* commandBuffer = (u32)mCommandBufferNum <= (u32)i ? mCommandBuffers : &mCommandBuffers[i];
            void* p5 = operator new[](0x100, heap, 4);
            if (p5) {
                commandBuffer->mCommands = (s32*)p5;
                commandBuffer->mMax = 64;
                commandBuffer->mNum = 0;
            }
            textureUnit->mType = cTextureType_2D;
            textureUnit->mAddress = nngxGetPhysicalAddr((void*)b40[1]);
            textureUnit->mWidth = texture.mWidth;
            textureUnit->mHeight = texture.mHeight;
            s32 format = texture.mFormat;
            textureUnit->mWrapS = 0;
            textureUnit->mWrapT = 0;
            textureUnit->mFormat = format;
            s32 mipNum = b40[0];
            if (mipNum > 1) {
                textureUnit->mMinFilter = cTextureFilter_Linear;
                textureUnit->mMagFilter = 1;
                textureUnit->mMinLod = 0;
                textureUnit->mMaxLod = mipNum;
            }
            s32 textureUnitNum = mTextureUnitNum;
            CommandBuffer* commandBuffers = mCommandBuffers;
            if ((u32)mCommandBufferNum > (u32)i) commandBuffers = &commandBuffers[i];
            s32* commands = commandBuffers->mCommands;
            s32 commandSize = (s32)((u8*)((u32)textureUnitNum <= (u32)i ? mTextureUnits : &mTextureUnits[i])->makeFullCommand((u32*)commands, true) + -(s32)commands);
            CommandBuffer* commandBuffer2 = (u32)mCommandBufferNum > (u32)i ? &mCommandBuffers[i] : mCommandBuffers;
            i++;
            if ((u32)commandBuffer2->mMax >= (u32)(commandSize >> 2)) commandBuffer2->mNum = commandSize >> 2;
        } while (i < ctpkTextureNum);
    }
}
