#include "Layout/MaterialMemory.hpp"

#include "Library/GxCommands.hpp"
#include "Library/PaneVisitor.hpp"
#include "Raw.hpp"
#include "Types.hpp"

bool nw::lyt::Material::reserveMemory(s32 texMapNum, s32 texMtxNum, s32 texCoordGenNum, s32 tevStageNum, s32 alphaTestNum, s32 blendModeNum, s32 indirectNum, s32 projectionNum, s32 fontShadowNum)
{
    u32 contentFlags = mContentFlags;
    void* isSucceeded = (void*)1;
    if ((u32)texMapNum > (contentFlags & 3) || (u32)texMtxNum > contentFlags << 0x1C >> 0x1E || (u32)texCoordGenNum > contentFlags << 0x1A >> 0x1E || (u32)tevStageNum > contentFlags << 0x17 >> 0x1D || (u32)alphaTestNum > contentFlags << 0x16 >> 0x1F || (u32)blendModeNum > contentFlags << 0x14 >> 0x1E || (u32)indirectNum > contentFlags << 0x13 >> 0x1F || (u32)projectionNum > contentFlags << 16 >> 0x1D || (u32)fontShadowNum > contentFlags << 0xF >> 0x1F) {
        u8* memory = mMemory;
        if (memory) {
            nw::lyt::freeMemory(memory);
            mMemory = NULL;
            clearContentFlags(&mContentFlags);
            clearContentFlags(&mUsedFlags);
        }
        void* newMemory = nw::lyt::allocateMemory((texMapNum << 5) + texMtxNum * 0x14 + (texCoordGenNum << 3) + (alphaTestNum << 3) + (blendModeNum << 2) + indirectNum * 0xC + (tevStageNum << 2) + projectionNum * 0x14 + (fontShadowNum << 3), 4);
        mMemory = (u8*)newMemory;
        if (!newMemory) {
            isSucceeded = newMemory;
        } else {
            s32 newContentFlags = ((((((0x30 & texCoordGenNum << 4 | (0xC & texMtxNum << 2 | (texMapNum & 3 | mContentFlags & ~3) & ~0xC) & ~0x30) & ~0x1C0 | 0x1C0 & tevStageNum << 6) & ~0x200 | 0x200 & alphaTestNum << 9) & ~0xC00 | 0xC00 & blendModeNum << 0xA) & ~0x1000 | 0x1000 & indirectNum << 0xC) & ~0xE000 | 0xE000 & projectionNum << 0xD) & ~0x10000 | 0x10000 & fontShadowNum << 16;
            s32 newUsedFlags = mUsedFlags & ~0xC | newContentFlags & 0xC;
            mContentFlags = newContentFlags;
            mUsedFlags = newUsedFlags;
            s32 usedTexMtxNum = (u32)(newUsedFlags << 0x1C) >> 0x1E;
            s32 i = 0;
            if (usedTexMtxNum != 0) {
                do {
                    s32 v9 = i * 5;
                    i++;
                    s32 texMtx = (s32)((u8*)newMemory + ((u32)(newContentFlags << 0x1E) >> 0x19) + v9 * 4);
                    field<f32>(texMtx, 0x8) = 0.0f;
                    field<f32>(texMtx, 0x0) = 0.0f;
                    field<f32>(texMtx, 0x4) = 0.0f;
                    field<f32>(texMtx, 0xC) = 1.0f;
                    field<f32>(texMtx, 0x10) = 1.0f;
                } while ((u32)usedTexMtxNum > (u32)i);
            }
            u32 contentFlags2 = mContentFlags;
            s32 v11 = mUsedFlags & ~0x200 | contentFlags2 & 0x200;
            mUsedFlags = v11;
            if ((v11 & 0x200) != 0) {
                s32 v12 = contentFlags2 << 0x1C >> 0x1E;
                u8* alphaCompare = &mMemory[(0x18 & contentFlags2 >> 1) + (contentFlags2 << 0x1E >> 0x19) + v12 * 20];
                field<s32>(alphaCompare, 0x0) = v11 & 0x200 | 7;
                field<f32>(alphaCompare, 0x4) = 0.0f;
            }
            u32 contentFlags3 = mContentFlags;
            s32 v13 = contentFlags3 & 0xC00 | mUsedFlags & ~0xC00;
            mUsedFlags = v13;
            if ((v13 & 0xC00) != 0) {
                s32 v14 = contentFlags3 << 0x1C >> 0x1E;
                field<s32>(mMemory, (8 & contentFlags3 >> 6) + (contentFlags3 << 0x1E >> 0x19) + v14 * 20 + (0x18 & contentFlags3 >> 1)) = ((v13 & 0 | 0x400 & 0xFF00) & ~0xFF0000 | 0x50000 & 0xFF0000) & 0xFFFFFF | 0;
                if (2 == (s32)(mUsedFlags << 0x14 >> 0x1E)) {
                    u32 contentFlags4 = mContentFlags;
                    s32 v15 = contentFlags4 << 0x1C >> 0x1E;
                    field<s32>(mMemory, (8 & contentFlags4 >> 6) + (contentFlags4 << 0x1E >> 0x19) + v15 * 20 + (0x18 & contentFlags4 >> 1) + 0x4) = ((0x50000 & 0xFF0000 | 0x400 & 0xFF00) & ~0xFF0000 | 0x50000 & 0xFF0000) & 0xFFFFFF | 0;
                }
            }
            u32 contentFlags5 = mContentFlags;
            s32 v16 = mUsedFlags & ~0x1000 | contentFlags5 & 0x1000;
            mUsedFlags = v16;
            if ((v16 & 0x1000) != 0) {
                s32 v17 = contentFlags5 << 0x1C >> 0x1E;
                u8* indirect = &mMemory[(0xC & contentFlags5 >> 8) + (contentFlags5 << 0x1E >> 0x19) + v17 * 20 + (0x18 & contentFlags5 >> 1) + (8 & contentFlags5 >> 6)];
                field<f32>(indirect, 0x0) = 0.0f;
                field<f32>(indirect, 0x4) = 1.0f;
                field<f32>(indirect, 0x8) = 1.0f;
            }
            u32 contentFlags6 = mContentFlags;
            s32 v18 = mUsedFlags & ~0x10000 | contentFlags6 & 0x10000;
            mUsedFlags = v18;
            if ((v18 & 0x10000) != 0) {
                u8* memory2 = mMemory;
                s32 v19 = contentFlags6 << 0x1C >> 0x1E;
                s32 v20 = contentFlags6 << 0x13 >> 0x1F;
                s32 v21 = contentFlags6 << 16 >> 0x1D;
                s32 fontShadowOffset = (0xC & contentFlags6 >> 8) + ((0x18 & contentFlags6 >> 1) + ((contentFlags6 << 0x1E >> 0x19) + v19 * 0x14) + (8 & contentFlags6 >> 6)) + v20 * 0xC + (0x1C & contentFlags6 >> 4) + v21 * 0x14;
                if (&memory2[fontShadowOffset]) {
                    field<u16>(memory2, fontShadowOffset) = 0;
                    memory2[fontShadowOffset + 2] = 0;
                    fillWord((u32*)&memory2[fontShadowOffset + 3], 0xFF);
                }
            }
        }
    }
    return (s32)isSucceeded;
}
