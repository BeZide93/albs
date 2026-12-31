#include "Layout/Material.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/MatrixContext.hpp"
#include "Layout/ResControl.hpp"
#include "Library/Layout/ResWindow.hpp"
#include "Library/Layout/TexCoordQuad.hpp"
#include "Library/Layout/WindowFrame.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutWindow.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Library/WindowKind.hpp"
#include "Raw.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

bool nw::lyt::Window::accept(nw::lyt::PaneVisitor* visitor)
{
    return visitor->visitWindow(this);
}

nw::lyt::Material* nw::lyt::Window::findMaterialByName(const char* name, bool isRecursive)
{
    nw::lyt::Material* material;
    nw::lyt::Material* contentMaterial = mContentMaterial;
    if (contentMaterial) {
        for (s32 i = 0; i < 0x1C; i++) {
            s32 character = (s8)contentMaterial->mName[i];
            if (character != (s8)name[i]) goto L13;
            if (character == 0) break;
        }
        material = contentMaterial;
        return material;
    }
L13:;
    u8 frameNum = mFrameNum;
    s32 j = 0;
    if (frameNum > 0) {
        nw::lyt::WindowFrame* frames = mFrames;
    L19:;
        for (;;) {
            const char* materialName = &frames[j].mMaterial->mName[0];
            for (s32 k = 0; k < 0x1C; k++) {
                s32 character2 = (s8)materialName[k];
                if (character2 != (s8)name[k]) {
                    j++;
                    if (frameNum > j) goto L19;
                    goto L24;
                }
                if (character2 == 0) break;
            }
            return frames[j].mMaterial;
        }
        return frames[j].mMaterial;
    }
L24:;
    if (isRecursive) {
        nw::ut::internal::LinkListNode* next = mChildren.mNode.mNext;
        while (next != &mChildren.mNode) {
            material = (nw::lyt::Material*)vcall<s32>(((u8*)next + -0x4), 0x30, (s32)name, isRecursive);
            if (material) return material;
            next = next->mNext;
        }
    }
    return NULL;
}

void nw::lyt::Window::setVtxColorElement(s32 index, u8 value)
{
    field<u8>(this, (index & ~3) + (index & 3) + 0xB4) = value;
}

nw::lyt::Window::Window(nw::lyt::ResWindow* block, nw::lyt::ResWindow* overrideBlock, nw::lyt::BuildArgSet* args)
    : nw::lyt::Pane(block, args)
{
    s32 colorByte;
    f32 x;
    nw::lyt::ResWindow* source = overrideBlock;
    mTexCoords.initialize();
    nw::lyt::ResWindow* override = source;
    if (!override) source = block;
    mKind = cWindowKind_Around;
    mWindowFlags = 0;
    nw::lyt::BuildResSet* buildResSet = override ? args->mOverrideResSet : args->mResSet;
    mKind = (WindowKind)((u32)(source->mWindowFlags << 0x1C) >> 0x1E);
    if ((source->mWindowFlags & 2) != 0) mWindowFlags = 1;
    if ((source->mWindowFlags & 1) != 0) mWindowFlags |= 2;
    if ((source->mWindowFlags & 16) != 0) mWindowFlags |= 4;
    s32 content = (s32)((u8*)source + source->mContentOffset);
    s32 texCoordNum = field<u8>(content, 0x12);
    s32 v6 = texCoordNum;
    if ((u32)v6 > 3) texCoordNum = 3;
    s32 v7 = texCoordNum;
    if (v7 != 0) mTexCoords.reserve(v7);
    mInflation[0] = (u16)source->mInflation[0];
    mInflation[1] = (u16)source->mInflation[1];
    mInflation[2] = (u16)source->mInflation[2];
    s16 inflation = source->mInflation[3];
    mInflation[3] = inflation;
    if ((u16)mInflation[0] != 0 || (u16)mInflation[1] != 0 || (u16)mInflation[2] != 0 || inflation != 0) mWindowFlags |= 8;
    WindowKind kind = mKind;
    if (kind == cWindowKind_Horizontal) {
        mFrameSize[0] = source->mFrameSize[0];
        mFrameSize[1] = source->mFrameSize[1];
        mFrameSize[2] = 0;
        mFrameSize[3] = 0;
        mSize.y = (f32)(u32)source->mFrameSize[2];
        mFlags = mFlags & 0xEF | 16;
    } else if (kind == cWindowKind_HorizontalNoContent) {
        mFrameSize[0] = toUInt(mSize.x) - source->mFrameSize[1];
        mFrameSize[1] = source->mFrameSize[1];
        mFrameSize[2] = 0;
        mFrameSize[3] = 0;
        mSize.y = (f32)(u32)source->mFrameSize[2];
        mFlags = mFlags & 0xEF | 16;
    } else {
        mFrameSize[0] = source->mFrameSize[0];
        mFrameSize[1] = source->mFrameSize[1];
        mFrameSize[2] = source->mFrameSize[2];
        mFrameSize[3] = source->mFrameSize[3];
    }
    s32* materialOffsets = &buildResSet->mMaterialList->unkC;
    s32 i = 0;
    do {
        s32 resColor = content + (i << 2);
        s32 colorValue = (field<u8>(resColor, 0x0) | colorByte & ~0xFF) & ~0xFF00 | field<u8>(resColor, 0x1) << 8 & 0xFF00;
        colorByte = field<u8>(resColor, 0x2) << 16;
        s32 color = (s32)((u8*)this + i * 4);
        i++;
        field<s32>(color, 0xB4) = (colorValue & ~0xFF0000 | colorByte & 0xFF0000) & 0xFFFFFF | field<u8>(resColor, 0x3) << 0x18;
    } while (i < 4);
    if (texCoordNum != 0 && mTexCoords.mCapacity != 0) mTexCoords.copy((nw::lyt::TexCoordQuad*)(content + 0x14), texCoordNum);
    nw::lyt::ResMaterial* resMaterial = (nw::lyt::ResMaterial*)((u8*)buildResSet->mMaterialList + materialOffsets[field<u16>(content, 0x10)]);
    void* contentMaterial = nw::lyt::allocateMemory(0xA0, 4);
    if (contentMaterial) new (contentMaterial) nw::lyt::Material(resMaterial, buildResSet);
    mContentMaterial = (nw::lyt::Material*)contentMaterial;
    mFrameNum = 0;
    mFrames = NULL;
    u8 frameNum = source->mFrameNum;
    if (frameNum != 0) {
        void* frames = nw::lyt::allocateMemory(frameNum << 3, 4);
        if (!frames) {
            frames = NULL;
        } else {
            s32 j = 0;
            if (frameNum != 0) {
                do {
                    s32 frame = (s32)((u8*)frames + j * 8);
                    s32 offset = j << 3;
                    j++;
                    if ((s32)((u8*)frames + offset) != 0) {
                        field<u8>(frame, 0x0) = 0;
                        field<s32>(frame, 0x4) = 0;
                    }
                } while ((u32)j < frameNum);
            }
        }
        mFrames = (nw::lyt::WindowFrame*)frames;
        if (frames) mFrameNum = frameNum;
        s32 k = 0;
        s32 frameTable = (s32)((u8*)source + source->mFrameTableOffset);
        if (mFrameNum > 0) {
            do {
                s32 resFrame = (s32)((u8*)source + field<s32>(frameTable, k * 4));
                mFrames[k].mTextureFlip = field<u8>(resFrame, 0x2);
                nw::lyt::ResMaterial* resMaterial2 = (nw::lyt::ResMaterial*)((u8*)buildResSet->mMaterialList + materialOffsets[field<u16>(resFrame, 0x0)]);
                void* frameMaterial = nw::lyt::allocateMemory(0xA0, 4);
                if (frameMaterial) new (frameMaterial) nw::lyt::Material(resMaterial2, buildResSet);
                s32 frameOffset = (k << 3) + 4;
                k++;
                field<s32>(mFrames, frameOffset) = (s32)frameMaterial;
            } while (mFrameNum > k);
        }
    }
}

nw::lyt::Material* nw::lyt::Window::getMaterial(s32 index)
{
    nw::lyt::Material* material;
    if (index == 0) {
        material = mContentMaterial;
    } else {
        s32 frameIndex = (u8)(index - 1);
        material = mFrameNum > (u32)frameIndex ? mFrames[frameIndex].mMaterial : NULL;
    }
    return material;
}

u8 nw::lyt::Window::getMaterialNum()
{
    return (u8)(mFrameNum + 1);
}
