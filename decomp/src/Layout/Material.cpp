#include "Layout/Material.hpp"

#include "Gfx/LayoutArchiveMgr.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Layout/ResControl.hpp"
#include "Layout/TextDrawRect.hpp"
#include "Library/Layout/TexCoordQuad.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/PaneVisitor.hpp"
#include "Math/InvertMatrix34.hpp"
#include "Math/Vector.hpp"
#include "Net/BoxName.hpp"
#include "Raw.hpp"
#include "Sound/GameAudioPlayer.hpp"
#include "Sound/SndObjPoolPlaying.hpp"
#include "Sound/SoundActor.hpp"
#include "Sound/SoundArchiveBankInfo.hpp"
#include "Sound/SoundArchivePlayer.hpp"
#include "System/Heap.hpp"
#include "Types.hpp"

extern u8 data_006F0230[];

void nw::lyt::Material::clearContentFlags(u32* flags)
{
    *flags = *flags >> 0x11 << 0x11;
}

void nw::lyt::Material::initialize()
{
    field<s32>(this, 0x6C) = 0;
    field<s32>(this, 0x70) = -1;
    clearContentFlags(&mContentFlags);
    clearContentFlags(&mUsedFlags);
    mFlags = 0;
    mMemory = NULL;
    mCombinerKind = 0;
}

nw::lyt::Material::Material(nw::lyt::ResMaterial* resource, nw::lyt::BuildResSet* resSet)
{
    s32 blendModeNum;
    u8 v5;
    u8* projection;
    s32 combinerKind;
    s32 indirectCombinerKind;
    field<s32>(this, 0x0) = (s32)data_006F0230;
    initialize();
    s32 source = (s32)resource;
    const char* nameEnd = &mName[0];
    s32 i = 0;
    do {
        i++;
        *((char*)nameEnd) = field<u8>(source, 0x0);
        nameEnd = &nameEnd[1];
        v5 = field<u8>(source, 0x1);
        source++;
    } while (v5 != 0 && 0x1C > (u32)i);
    s32 j = 0;
    *((char*)nameEnd) = j;
    do {
        const char* p3 = &resource->mName[j * 4];
        s32 v6 = ((p3[28] | i & ~0xFF) & ~0xFF00 | p3[29] << 8 & 0xFF00) & ~0xFF0000 | p3[30] << 16 & 0xFF0000;
        i = (s32)((u8*)this + j * 4);
        j++;
        field<s32>(i, 0x6C) = v6 & 0xFFFFFF | p3[31] << 0x18;
    } while (j < 2);
    u32 contentFlags = resource->mContentFlags;
    s32 texMapNum = contentFlags & 3;
    s32 texMtxsOffset = (texMapNum << 2) + 0x28;
    s32 texMtxNum = contentFlags << 0x1C >> 0x1E;
    s32 texCoordGensOffset = texMtxsOffset + texMtxNum * 0x14;
    s32 texCoordGenNum = contentFlags << 0x1A >> 0x1E;
    s32 tevStagesOffset = texCoordGensOffset + (texCoordGenNum << 3);
    s32 tevStageNum = contentFlags << 0x17 >> 0x1D;
    s32 alphaCompareOffset = tevStagesOffset + (tevStageNum << 2);
    s32 alphaCompareSize = contentFlags & 0x200;
    if (alphaCompareSize != 0) alphaCompareSize = 8;
    s32 blendModeOffset = alphaCompareOffset + alphaCompareSize;
    s32 blendModeSize = contentFlags & 0x400;
    if (blendModeSize != 0) blendModeSize = 4;
    s32 blendModeAlphaOffset = blendModeOffset + blendModeSize;
    s32 blendModeAlphaSize = contentFlags & 0x1000;
    if (blendModeAlphaSize != 0) blendModeAlphaSize = 4;
    s32 indirectOffset = blendModeAlphaOffset + blendModeAlphaSize;
    s32 indirectSize = contentFlags & 0x4000;
    if (indirectSize != 0) indirectSize = 0xC;
    const char* resProjections = &resource->mName[indirectSize + indirectOffset];
    s32 projectionNum = contentFlags << 0xF >> 0x1E;
    const char* resFontShadow = &resource->mName[indirectSize + indirectOffset + projectionNum * 20];
    if ((u32)texMapNum > 3) texMapNum = 3;
    if ((u32)texMtxNum > 3) texMtxNum = 3;
    s32 usedTexMtxNum = texMtxNum;
    s32 usedTexCoordGenNum = (u32)texCoordGenNum <= 3 ? texCoordGenNum : 3;
    s32 usedTevStageNum = (u32)tevStageNum <= 6 ? tevStageNum : 6;
    if ((u32)projectionNum > 6) projectionNum = 6;
    s32 usedProjectionNum = projectionNum;
    s32 v27 = contentFlags & 0x200;
    if (v27 != 0) v27 = 1;
    s32 hasAlphaCompare = v27;
    s32 v29 = contentFlags & 0x400;
    if (v29 != 0) v29 = 1;
    s32 v30 = v29;
    s32 v31 = contentFlags & 0x1000;
    if (v31 != 0) v31 = 1;
    s32 hasBlendModeAlpha = v31;
    s32 v33 = contentFlags & 0x4000;
    if (v33 != 0) v33 = 1;
    s32 v34 = v33;
    s32 v35 = contentFlags & 0x20000;
    if (v35 != 0) v35 = 1;
    s32 hasFontShadow = v35;
    if (hasBlendModeAlpha != 0) {
        blendModeNum = 2;
    } else {
        blendModeNum = v30;
        if (blendModeNum != 0) blendModeNum = 1;
    }
    reserveMemory(texMapNum, usedTexMtxNum, usedTexCoordGenNum, usedTevStageNum, hasAlphaCompare, blendModeNum, v34, usedProjectionNum, hasFontShadow);
    u8* memory = mMemory;
    mFlags = mFlags & 0xFD | ((s32)(resource->mContentFlags & 0x800) != 0 ? 1 : 0) << 1;
    if (memory) {
        for (s32 k = 0; (mContentFlags & 3) > (u32)k; k++) {
            u8* memory2 = mMemory;
            u8* newTexMap = &memory2[k * 32];
            if (&memory2[k * 32]) new (newTexMap) nw::lyt::TexMap();
        }
        s32 v41 = texMapNum;
        mUsedFlags = texMapNum & 3 | mUsedFlags & ~3;
        mFlags &= 0xFB;
        if (v41 != 0) {
            s32 texMapIndex = 0;
            s32 resTexMapIndex = texMapIndex;
            s32* textureOffsets = &resSet->mTextureList->unkC;
            u8* texMaps = mMemory;
            if (v41 != 0) {
                do {
                    s32 resTexMap = (s32)((u8*)resource + resTexMapIndex * 4 + 0x28);
                    nw::lyt::ResourceAccessor* resourceAccessor = resSet->mResourceAccessor;
                    u8* texMap = &texMaps[texMapIndex * 32];
                    ((nw::lyt::TexMap*)texMap)->set(resourceAccessor->getTexture((const char*)((u8*)textureOffsets + textureOffsets[field<u16>(resTexMap, 0x0)])));
                    ((nw::lyt::TexMap*)texMap)->setWrapMode(field<u8>(resTexMap, 0x2) & 3, field<u8>(resTexMap, 0x3) & 3);
                    ((nw::lyt::TexMap*)texMap)->setFilter(3 & field<u8>(resTexMap, 0x2) >> 2, 3 & field<u8>(resTexMap, 0x3) >> 2);
                    texMapIndex = (u8)(texMapIndex + 1);
                    resTexMapIndex = (u8)(resTexMapIndex + 1);
                } while ((u32)texMapNum > (u32)resTexMapIndex);
            }
        }
        u32 contentFlags2 = mContentFlags;
        u8* texMtxs = &mMemory[(contentFlags2 << 0x1E >> 0x19)];
        s32 m = 0;
        if ((u32)m < contentFlags2 << 0x1C >> 0x1E) {
            do {
                s32 v49 = m * 5;
                u8* newTexMtx = &texMtxs[v49 * 4];
                if (&texMtxs[v49 * 4]) {
                    field<s32>(newTexMtx, 0x0) = 0;
                    field<s32>(newTexMtx, 0x4) = 0;
                    field<s32>(newTexMtx, 0x8) = 0;
                    field<s32>(newTexMtx, 0xC) = 0;
                    field<s32>(newTexMtx, 0x10) = 0;
                }
                m++;
            } while ((u32)m < mContentFlags << 0x1C >> 0x1E);
        }
        mUsedFlags = 0xC & usedTexMtxNum << 2 | mUsedFlags & ~0xC;
        mFlags &= 0xFB;
        s32 v50 = usedTexMtxNum;
        if (v50 != 0) {
            s32 n = 0;
            const char* p13 = &resource->mName[texMtxsOffset + 8];
            u8* p14 = &texMtxs[8];
            do {
                s32 v51 = n * 5;
                v50--;
                const char* p15 = &resource->mName[texMtxsOffset + v51 * 4];
                u8* p16 = &texMtxs[v51 * 4];
                n++;
                copy<2>(p16, (void*)p15);
                s32 v52 = field<s32>(p13, 0x0);
                p13 = &p13[20];
                field<s32>(p14, 0x0) = v52;
                p14 = &p14[20];
                copy<2>(&p16[12], (void*)&p15[12]);
            } while (v50 != 0);
        }
        u32 contentFlags3 = mContentFlags;
        s32 v53 = contentFlags3 << 0x1C >> 0x1E;
        u8* texCoordGens = &mMemory[(contentFlags3 << 0x1E >> 0x19) + v53 * 20];
        s32 texCoordGenIndex = 0;
        if ((u32)texCoordGenIndex < contentFlags3 << 0x1A >> 0x1E) {
            do {
                u8* newTexCoordGen = &texCoordGens[texCoordGenIndex * 8];
                if (&texCoordGens[texCoordGenIndex * 8]) {
                    *newTexCoordGen = 0;
                    newTexCoordGen[1] = 0;
                }
                texCoordGenIndex++;
            } while ((u32)texCoordGenIndex < mContentFlags << 0x1A >> 0x1E);
        }
        mUsedFlags = mUsedFlags & ~0x30 | 0x30 & usedTexCoordGenNum << 4;
        mFlags &= 0xFB;
        s32 projectionIndex = 0;
        for (s32 usedTexCoordGenIndex = 0; (u32)usedTexCoordGenIndex < mUsedFlags << 0x1A >> 0x1E; usedTexCoordGenIndex++) {
            u8* texCoordGen = &texCoordGens[usedTexCoordGenIndex * 8];
            copy<2>(texCoordGen, (void*)&resource->mName[texCoordGensOffset + usedTexCoordGenIndex * 8]);
            u32 contentFlags4 = mContentFlags;
            s32 v57 = contentFlags4 << 0x1C >> 0x1E;
            s32 v58 = contentFlags4 << 0x13 >> 0x1F;
            u8 p192 = texCoordGen[1];
            u8* p20 = mMemory;
            s32 v59 = p192;
            s32 v60 = 3;
            if (v59 != v60) {
                v59 = p192;
                v60 = 4;
            }
            if (v59 != v60 && p192 != 5) {
                projection = NULL;
            } else {
                s32 v61 = projectionIndex * 5;
                projectionIndex++;
                projection = &p20[(0x1C & contentFlags4 >> 4) + (0x18 & contentFlags4 >> 1) + (contentFlags4 << 0x1E >> 0x19) + v57 * 20 + (8 & contentFlags4 >> 6) + (0xC & contentFlags4 >> 8) + v58 * 12 + v61 * 4];
            }
            field<s32>(texCoordGen, 0x4) = (s32)projection;
        }
        if (usedTevStageNum != 0) {
            u32 contentFlags5 = mContentFlags;
            s32 v62 = contentFlags5 << 0x1C >> 0x1E;
            s32 v63 = contentFlags5 << 0x13 >> 0x1F;
            s32 tevStageIndex = 0;
            u8* tevStages = &mMemory[(0x18 & contentFlags5 >> 1) + (contentFlags5 << 0x1E >> 0x19) + v62 * 20 + (8 & contentFlags5 >> 6) + (0xC & contentFlags5 >> 8) + v63 * 12];
            if ((u32)tevStageIndex < contentFlags5 << 0x17 >> 0x1D) {
                do {
                    u8* newTevStage = &tevStages[tevStageIndex * 4];
                    if (&tevStages[tevStageIndex * 4]) {
                        *newTevStage = 0;
                        newTevStage[1] = 0;
                    }
                    tevStageIndex++;
                } while ((u32)tevStageIndex < mContentFlags << 0x17 >> 0x1D);
            }
            mUsedFlags = mUsedFlags & ~0x1C0 | 0x1C0 & usedTevStageNum << 6;
            if (usedTevStageNum != 0) {
                u8* p24 = &tevStages[-4];
                s32 v65 = (s32)((u8*)resource + tevStagesOffset - 0x4);
                if ((usedTevStageNum & 1) != 0) {
                    s32 v66 = field<s32>(v65, 0x4);
                    v65 += 4;
                    field<s32>(p24, 0x4) = v66;
                    p24 = &p24[4];
                }
                s32 v67 = (u32)usedTevStageNum >> 1;
                if (v67 != 0) {
                    do {
                        v67--;
                        field<s32>(p24, 0x4) = field<s32>(v65, 0x4);
                        s32 v68 = field<s32>(v65, 0x8);
                        v65 += 8;
                        field<s32>(p24, 0x8) = v68;
                        p24 = &p24[8];
                    } while (v67 != 0);
                }
            }
        }
        if (hasAlphaCompare != 0) {
            u32 contentFlags6 = mContentFlags;
            s32 v69 = contentFlags6 << 0x1C >> 0x1E;
            copy<2>(&mMemory[(0x18 & contentFlags6 >> 1) + (contentFlags6 << 0x1E >> 0x19) + v69 * 20], (void*)&resource->mName[alphaCompareOffset]);
        }
        if (v30 != 0) {
            u32 contentFlags7 = mContentFlags;
            s32 v70 = contentFlags7 << 0x1C >> 0x1E;
            field<s32>(mMemory, (0x18 & contentFlags7 >> 1) + (contentFlags7 << 0x1E >> 0x19) + v70 * 20 + (8 & contentFlags7 >> 6)) = field<s32>(resource, blendModeOffset);
        }
        if (hasBlendModeAlpha != 0) {
            u32 contentFlags8 = mContentFlags;
            s32 v71 = contentFlags8 << 0x1C >> 0x1E;
            field<s32>(mMemory, (8 & contentFlags8 >> 6) + (contentFlags8 << 0x1E >> 0x19) + v71 * 20 + (0x18 & contentFlags8 >> 1) + 0x4) = field<s32>(resource, blendModeAlphaOffset);
        }
        if (v34 != 0) {
            u32 contentFlags9 = mContentFlags;
            s32 v72 = contentFlags9 << 0x1C >> 0x1E;
            u8* indirect = &mMemory[(0xC & contentFlags9 >> 8) + (0x18 & contentFlags9 >> 1) + (contentFlags9 << 0x1E >> 0x19) + v72 * 20 + (8 & contentFlags9 >> 6)];
            s32 v73 = field<s32>(resource, indirectOffset);
            s32 v74 = field<s32>(resource, indirectOffset + 0x4);
            field<s32>(indirect, 0x8) = field<s32>(resource, indirectOffset + 0x8);
            field<s32>(indirect, 0x0) = v73;
            field<s32>(indirect, 0x4) = v74;
        }
        if (usedProjectionNum != 0) {
            u32 contentFlags10 = mContentFlags;
            s32 v75 = contentFlags10 << 0x1C >> 0x1E;
            s32 v76 = contentFlags10 << 0x13 >> 0x1F;
            u8* projections = &mMemory[(8 & contentFlags10 >> 6) + (contentFlags10 << 0x1E >> 0x19) + v75 * 20 + (0x18 & contentFlags10 >> 1) + (0xC & contentFlags10 >> 8) + v76 * 12 + (0x1C & contentFlags10 >> 4)];
            s32 newProjectionIndex = 0;
            if ((u32)newProjectionIndex < contentFlags10 << 16 >> 0x1D) {
                do {
                    s32 v78 = newProjectionIndex * 5;
                    u8* newProjection = &projections[v78 * 4];
                    if (&projections[v78 * 4]) {
                        field<s32>(newProjection, 0x0) = 0;
                        field<s32>(newProjection, 0x4) = 0;
                        field<s32>(newProjection, 0x8) = 0;
                        field<s32>(newProjection, 0xC) = 0;
                        field<s32>(newProjection, 0x10) = 0;
                    }
                    newProjectionIndex++;
                } while ((u32)newProjectionIndex < mContentFlags << 16 >> 0x1D);
            }
            mUsedFlags = 0xE000 & usedProjectionNum << 0xD | mUsedFlags & ~0xE000;
            if (usedProjectionNum != 0) {
                const char* p28 = &resProjections[-20];
                u8* p29 = &projections[-20];
                if ((usedProjectionNum & 1) != 0) {
                    p28 = &p28[20];
                    p29 = &p29[20];
                    copy<5>(p29, (void*)p28);
                }
                s32 v79 = (u32)usedProjectionNum >> 1;
                if (v79 != 0) {
                    do {
                        const char* p30 = &p28[20];
                        u8* p31 = &p29[20];
                        p28 = &p28[40];
                        p29 = &p29[40];
                        v79--;
                        copy<5>(p31, (void*)p30);
                        copy<5>(p29, (void*)p28);
                    } while (v79 != 0);
                }
            }
        }
        if (hasFontShadow != 0) {
            u32 contentFlags11 = mContentFlags;
            s32 v80 = contentFlags11 << 0x1C >> 0x1E;
            s32 v81 = contentFlags11 << 0x13 >> 0x1F;
            s32 v82 = contentFlags11 << 16 >> 0x1D;
            copyTwoWords((s32*)&mMemory[(0xC & contentFlags11 >> 8) + (contentFlags11 << 0x1E >> 0x19) + v80 * 20 + (0x18 & contentFlags11 >> 1) + (8 & contentFlags11 >> 6) + v81 * 12 + (0x1C & contentFlags11 >> 4) + v82 * 20], (s32*)resFontShadow);
        }
    }
    u32 usedFlags = mUsedFlags;
    s32 hasIndirectStage = 0;
    s32 checkedStageIndex = hasIndirectStage;
    if (hasIndirectStage < (s32)(usedFlags << 0x17 >> 0x1D)) {
        u32 contentFlags12 = mContentFlags;
        s32 v85 = contentFlags12 << 0x1C >> 0x1E;
        s32 v86 = contentFlags12 << 0x13 >> 0x1F;
        u8* checkedTevStages = &mMemory[(contentFlags12 << 0x1E >> 0x19) + v85 * 20 + (0x18 & contentFlags12 >> 1) + (8 & contentFlags12 >> 6) + (0xC & contentFlags12 >> 8) + v86 * 12];
        for (;;) {
            u8 p322 = checkedTevStages[checkedStageIndex * 4];
            if (p322 == 9 || p322 == 0xA || p322 == 0xB) break;
            checkedStageIndex++;
            if (checkedStageIndex >= (s32)(usedFlags << 0x17 >> 0x1D)) goto L29D;
        }
        hasIndirectStage = 1;
    }
L29D:;
    if ((s32)(usedFlags & 3) == 0) {
        mCombinerKind = 1;
    } else {
        if ((s32)(usedFlags & 3) == 1) {
            combinerKind = 2;
        } else {
            if (hasIndirectStage != 0) {
                if ((s32)(usedFlags & 3) == 2) {
                    indirectCombinerKind = 0xC;
                } else {
                    if ((s32)(usedFlags & 3) != 3) goto L2D2;
                    mCombinerKind = 0xD;
                    if ((s32)(usedFlags << 0x17 >> 0x1D) == 0) goto L2D2;
                    u32 contentFlags15 = mContentFlags;
                    s32 v94 = contentFlags15 << 0x1C >> 0x1E;
                    s32 v95 = contentFlags15 << 0x13 >> 0x1F;
                    if (mMemory[(contentFlags15 << 0x1E >> 0x19) + v94 * 20 + (0x18 & contentFlags15 >> 1) + (8 & contentFlags15 >> 6) + (0xC & contentFlags15 >> 8) + v95 * 12 + 4] != 0xB) goto L2D2;
                    indirectCombinerKind = 0xE;
                }
                mCombinerKind = indirectCombinerKind;
            L2D2:;
                s32 v96 = 0;
                if (v96 >= (s32)(usedFlags << 0x17 >> 0x1D)) return;
                for (;;) {
                    v96++;
                    if (v96 >= (s32)(usedFlags << 0x17 >> 0x1D)) return;
                }
            }
            if ((usedFlags & 3) <= 2) {
                u32 contentFlags13 = mContentFlags;
                s32 v88 = contentFlags13 << 0x1C >> 0x1E;
                s32 v89 = contentFlags13 << 0x13 >> 0x1F;
                combinerKind = 3;
                switch (mMemory[(contentFlags13 << 0x1E >> 0x19) + v88 * 20 + (0x18 & contentFlags13 >> 1) + (8 & contentFlags13 >> 6) + (0xC & contentFlags13 >> 8) + v89 * 12]) {
                case 1:
                    combinerKind = 4;
                    break;
                case 2:
                    combinerKind = 5;
                    break;
                case 3:
                    combinerKind = 7;
                    break;
                case 5:
                    combinerKind = 6;
                    break;
                case 6:
                    mCombinerKind = 8;
                    return;
                case 7:
                    combinerKind = 9;
                    break;
                case 8:
                    combinerKind = 0xA;
                    break;
                case 0: case 4: default:
                    break;
                }
            } else {
                u32 contentFlags14 = mContentFlags;
                s32 combinedStageIndex = 0;
                mCombinerKind = combinedStageIndex;
                if ((s32)(contentFlags14 & 0x1C0) == 0 || combinedStageIndex >= (s32)(usedFlags << 0x17 >> 0x1D)) return;
                s32 v91 = contentFlags14 << 0x1C >> 0x1E;
                s32 v92 = contentFlags14 << 0x13 >> 0x1F;
                u8* combinedTevStages = &mMemory[(0xC & contentFlags14 >> 8) + (8 & contentFlags14 >> 6) + (0x18 & contentFlags14 >> 1) + (contentFlags14 << 0x1E >> 0x19) + v91 * 20 + v92 * 12];
                for (;;) {
                    u8 p332 = combinedTevStages[combinedStageIndex * 4];
                    if (p332 != 0 && p332 != 1 && p332 != 2 && p332 != 4 && p332 != 5) break;
                    combinedStageIndex++;
                    if (combinedStageIndex >= (s32)(usedFlags << 0x17 >> 0x1D)) return;
                }
                combinerKind = 0xB;
            }
        }
        mCombinerKind = combinerKind;
    }
}

void nw::lyt::TexCoordAry::copy(nw::lyt::TexCoordQuad* source, s32 num)
{
    s32 num2 = mNum;
    if ((u32)num2 < (u32)num) num2 = num;
    mNum = num2;
    s32 i = 0;
    if (num <= 0) return;
    do {
        nw::lyt::TexCoordQuad* texCoordQuad = &source[i];
        f32 y = texCoordQuad->mVtx[0].y;
        nw::lyt::TexCoordQuad* texCoordQuad2 = &mQuads[i];
        texCoordQuad2->mVtx[0].x = texCoordQuad->mVtx[0].x;
        texCoordQuad2->mVtx[0].y = y;
        f32 y2 = texCoordQuad->mVtx[1].y;
        sead::Vector2f* vector2f = &mQuads[i].mVtx[1];
        vector2f->x = texCoordQuad->mVtx[1].x;
        vector2f->y = y2;
        f32 y3 = texCoordQuad->mVtx[2].y;
        sead::Vector2f* vector2f2 = &mQuads[i].mVtx[2];
        vector2f2->x = texCoordQuad->mVtx[2].x;
        vector2f2->y = y3;
        f32 y4 = texCoordQuad->mVtx[3].y;
        sead::Vector2f* vector2f3 = &mQuads[i].mVtx[3];
        i++;
        vector2f3->x = texCoordQuad->mVtx[3].x;
        vector2f3->y = y4;
    } while (i < num);
}

void nw::lyt::TexCoordAry::reserve(u8 num)
{
    void* i = (void*)mCapacity;
    if ((u32)(s32)i < (u32)num) {
        nw::lyt::TexCoordQuad* quads = mQuads;
        void* p = NULL;
        if (quads) {
            nw::lyt::freeMemory(quads);
            mQuads = (nw::lyt::TexCoordQuad*)p;
            mCapacity = (s32)p;
            mNum = (s32)p;
        }
        i = nw::lyt::allocateMemory(num * 32, 4);
        if (i) {
            p = i;
            i = NULL;
            if (num << 2 != 0) {
                do {
                    i = (u8*)i + 0x1;
                } while ((u32)(num << 2) > (u32)(s32)i);
            }
        }
        mQuads = (nw::lyt::TexCoordQuad*)p;
        if (p) mCapacity = num;
    }
}

void nw::lyt::TexCoordAry::initialize()
{
    mCapacity = 0;
    mNum = 0;
    mQuads = NULL;
}

void nw::lyt::AnimPaneTree::set(nw::lyt::Pane* pane, nw::lyt::AnimResource* resource)
{
    s32 found[12];
    s32 found3;
    s32 paneContent;
    s32 materialContent;
    s32 contentIndex = 0;
    nw::lyt::ResAnimationInfo* info = resource->mInfo;
    found[10] = 0;
    u16 contentNum = info->mContentNum;
    s32 contentOffsets = (s32)((u8*)info + info->mContentsOffset);
    if (contentNum != 0) {
        for (;;) {
            paneContent = (s32)((u8*)info + field<s32>(contentOffsets, contentIndex * 4));
            if (field<u8>(paneContent, 0x1D) == 0) {
                for (s32 i = 0; i < 0x1C; i++) {
                    s8 paneNameChar = field<s8>(paneContent, i);
                    if (paneNameChar != (s8)pane->mName[i]) goto L4F;
                    if (paneNameChar == 0) break;
                }
                found[11] = paneContent;
                if (paneContent == 0) goto L27;
            L23:;
                found[10] = (u16)(found[10] + 1);
                goto L27;
            }
        L4F:;
            contentIndex = (u16)(contentIndex + 1);
            if (contentNum <= (u32)contentIndex) goto L53;
        }
        found[11] = paneContent;
        if (paneContent == 0) goto L27;
        goto L23;
    }
L53:;
    found[11] = 0;
L27:;
    s32 materialNum = pane->getMaterialNum();
    s32 materialIndex = 0;
    found[9] = materialNum;
    if (materialNum != 0) {
        do {
            const char* materialName = &pane->getMaterial(materialIndex)->mName[0];
            u16 contentNum2 = info->mContentNum;
            s32 materialContentOffsets = (s32)((u8*)info + info->mContentsOffset);
            s32 materialContentIndex = 0;
            if (contentNum2 != 0) {
                do {
                    materialContent = (s32)((u8*)info + field<s32>(materialContentOffsets, materialContentIndex * 4));
                    if (field<u8>(materialContent, 0x1D) == 1) {
                        s32 j = 0;
                        for (;;) {
                            s8 materialNameChar = field<s8>(materialContent, j);
                            if (materialNameChar != (s8)materialName[j]) break;
                            if (materialNameChar == 0) goto L5A;
                            j++;
                            if (j >= 0x1C) goto L5A;
                        }
                    }
                    materialContentIndex = (u16)(materialContentIndex + 1);
                } while (contentNum2 > (u32)materialContentIndex);
            }
            materialContent = 0;
        L5A:;
            found[materialIndex] = materialContent;
            if (materialContent != 0) found[10] = (u16)(found[10] + 1);
            materialIndex = (u8)(materialIndex + 1);
        } while ((u32)materialIndex < (u32)found[9]);
    }
    if (found[10] != 0) {
        mResource = *resource;
        mPaneContent = (void*)found[11];
        mMaterialNum = found[9];
        s32 foundMaterialNum = found[9];
        if (foundMaterialNum != 0) {
            s32 copiedNum = foundMaterialNum & 1;
            s32 copiedIndex = 0;
            if (copiedNum == 1) {
                copiedIndex = 1;
                mMaterialContents[0] = (void*)found[0];
            }
            if (copiedNum < found[9]) {
                do {
                    copiedNum += 2;
                    found3 = found[9];
                    mMaterialContents[copiedIndex] = (void*)found[copiedIndex];
                    s32 found4 = found[copiedIndex + 1];
                    s32 v12 = (s32)((u8*)this + copiedIndex * 4 + 0x4);
                    copiedIndex += 2;
                    field<s32>(v12, 0x14) = found4;
                } while (copiedNum < found3);
            }
        }
        mLinkNum = found[10];
    }
}

void nw::lyt::AnimPaneTree::initialize()
{
    mResource.mFile = NULL;
    mResource.mInfo = NULL;
    mResource.mTag = NULL;
    mResource.mShare = NULL;
    mLinkNum = 0;
    mPaneContent = NULL;
    s32 v = 1;
    mMaterialNum = 0;
    s32 v2 = v;
    mMaterialContents[0] = NULL;
    do {
        v2 += 2;
        s32 v3 = (s32)((u8*)this + v * 4 + 0x4);
        mMaterialContents[v] = NULL;
        v += 2;
        field<s32>(v3, 0x14) = 0;
    } while (v2 < 9);
}

bool nw::lyt::Pane::isHit(sead::Vector2f* position)
{
    nw::ut::Rect rect;
    sead::Vector3f localPosition;
    sead::Vector3f globalPosition;
    sead::Matrix34f inverseMtx;
    f32 x;
    nn::math::MTX34Inverse(&inverseMtx, &mGlobalMtx);
    copy<2>(&globalPosition, position);
    globalPosition.z = 0.0f;
    nn::math::VEC3Transform(&localPosition, &inverseMtx, &globalPosition);
    rect = getPaneRect();
    f32 localX = localPosition.x;
    f32 y = localPosition.y;
    return rect.mLeft <= localX && localX <= rect.mRight && rect.mBottom <= y && y <= rect.mTop ? 1 : 0;
}

void SoundMgr::initializeSoundActor(nw::snd::SoundActor* actor)
{
    GameAudioPlayer* player = mPlayer;
    actor->initialize(player ? &((nw::snd::SoundArchivePlayer&)*player) : NULL);
}
