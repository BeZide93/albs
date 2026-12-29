#include "Library/LayoutAnimTransformBasic.hpp"

#include "Layout/AnimLayoutAddTrack.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/MaterialMemory.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

void nw::lyt::AnimTransformBasic::setEnabled(bool isEnabled)
{
    mIsEnabled = isEnabled;
}

void nw::lyt::AnimTransformBasic::setResource(nw::lyt::ResAnimationInfo* info, nw::lyt::ResourceAccessor* accessor)
{
    setResource(info, accessor, info->mContentNum);
}

void nw::lyt::AnimTransformBasic::setResource(nw::lyt::ResAnimationInfo* info, nw::lyt::ResourceAccessor* accessor, u16 linkNum)
{
    mResource = info;
    mTextures = NULL;
    u16 textureNum = info->mTextureNum;
    if (textureNum != 0) {
        void* textures = nw::lyt::allocateMemory(textureNum << 2, 4);
        if (!textures) {
            textures = NULL;
        } else {
            s32 i = 0;
            if (textureNum != 0) {
                do {
                    s32 v3 = (s32)((u8*)textures + i * 4);
                    s32 v2 = i << 2;
                    i++;
                    if ((s32)((u8*)textures + v2) != 0) field<s32>(v3, 0x0) = 0;
                } while ((u32)i < textureNum);
            }
        }
        mTextures = (void**)textures;
        if (textures) {
            for (s32 j = 0; info->mTextureNum > j; j++) {
                mTextures[j] = accessor->getTexture((const char*)((u8*)info + field<s32>(info, j * 4 + 0x14) + 0x14));
            }
        }
    }
    void* links = nw::lyt::allocateMemory(linkNum << 3, 4);
    if (!links) {
        links = NULL;
    } else {
        s32 k = 0;
        if (linkNum != 0) {
            do {
                s32 link = (s32)((u8*)links + k * 8);
                s32 v5 = k << 3;
                k++;
                if ((s32)((u8*)links + v5) != 0) {
                    field<s32>(link, 0x0) = 0;
                    field<s32>(link, 0x4) = 0;
                }
            } while ((u32)k < linkNum);
        }
    }
    mLinks = links;
    if (links) mLinkNumMax = linkNum;
}

void nw::lyt::AnimTransformBasic::animatePane(nw::lyt::Pane* pane, nw::lyt::ResAnimationContent* content)
{
    s32 isVisible;
    for (s32 i = 0; content->mBlockNum > i; i++) {
        const char* block = &content->mName[content->mBlockOffsets[i]];
        s32 kind = field<s32>(block, 0x0);
        if (kind + (s32)(s32)0xBEAFB3BA == 0) {
            s32 j = 0;
            f32 frame = mFrame;
            if (block[4] > 0) {
                do {
                    const char* curve = &block[field<s32>(block, j * 4 + 0x8)];
                    char target = curve[1];
                    j++;
                    field<f32>(pane, target * 4 + 0x1C) = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve[field<s32>(curve, 0x8)], field<u16>(curve, 0x4), frame);
                    pane->mFlags = pane->mFlags & 0xEF | 16;
                } while (block[4] > j);
            }
        } else if (kind + (s32)(s32)0xBCAFB3BA == 0x60000) {
            f32 frame2 = mFrame;
            for (s32 k = 0; block[4] > k; k++) {
                const char* curve2 = &block[field<s32>(block, k * 4 + 0x8)];
                f32 value = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve2[field<s32>(curve2, 0x8)], field<u16>(curve2, 0x4), frame2) + 0.5f;
                if (value < 0.0f) {
                    value = 0.0f;
                } else if (value > 255.0f) {
                    value = 255.0f;
                }
                pane->setColorElement(curve2[1], (u8)toUInt(value));
            }
        } else if (kind + (s32)(s32)0xBCA9B3BA == 0x6000000) {
            s32 m = 0;
            f32 frame3 = mFrame;
            if (block[4] > 0) {
                do {
                    const char* curve3 = &block[field<s32>(block, m * 4 + 0x8)];
                    u16 keyNum = field<u16>(curve3, 0x4);
                    const char* keys = &curve3[field<s32>(curve3, 0x8)];
                    if (keyNum != 1 && !(frame3 <= field<f32>(keys, 0x0))) {
                        const char* keysEnd = &keys[keyNum * 8];
                        if (field<f32>(keysEnd, -0x8) <= frame3) {
                            isVisible = field<u16>(keysEnd, -0x4);
                        } else {
                            s32 low = 0;
                            s32 high = keyNum - 1;
                            while (low != high - 1 && low != high) {
                                s32 middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
                                if (field<f32>(keys, middle * 8) > frame3) {
                                    high = middle;
                                } else {
                                    low = middle;
                                }
                            }
                            const char* nextKey = &keys[high * 8];
                            f32 distance = frame3 - field<f32>(nextKey, 0x0);
                            isVisible = !(-0.001f < distance) || !(distance < 0.001f) ? field<u16>(keys, low * 8 + 0x4) : field<u16>(nextKey, 0x4);
                        }
                    } else {
                        isVisible = field<u16>(keys, 0x4);
                    }
                    m++;
                    pane->mFlags = (isVisible != 0 ? 1 : 0) | pane->mFlags & 0xFE;
                } while (block[4] > m);
            }
        }
    }
}

// Leaves out a content if one of its curves does not fit this material. False if there is no more room.
bool nw::lyt::AnimTransformBasic::bindMaterial(nw::lyt::Material* material, nw::lyt::ResAnimationContent* content)
{
    s32 link;
    s32 isBound;
    u16 linkNum = mLinkNum;
    if (linkNum >= mLinkNumMax) {
        isBound = 0;
    } else {
        s32 isValid = 1;
        if (content) {
            s32 i = 0;
            u8 blockNum = content->mBlockNum;
            if (blockNum > 0) {
                do {
                    s32 j = 0;
                    const char* block = &content->mName[content->mBlockOffsets[i]];
                    char curveNum = block[4];
                    if (curveNum > 0) {
                        s32 kind = field<s32>(block, 0x0);
                        do {
                            const char* curve = &block[field<s32>(block, j * 4 + 0x8)];
                            if (kind == 0x50544C46) {
                                void** textures = mTextures;
                                u32 usedFlags = material->mUsedFlags;
                                char mapIndex = *curve;
                                if (!textures) isValid = 0;
                                char p33 = curve[2];
                                char p34 = curve[1];
                                if ((usedFlags & 3) <= mapIndex) isValid = 0;
                                if (p33 != 1) isValid = 0;
                                nw::lyt::ResAnimationInfo* resource = mResource;
                                if (p34 != 0) isValid = 0;
                                u16 textureNum = resource->mTextureNum;
                                s32 k = 0;
                                if (textureNum <= 0) goto L83;
                                while (field<s32>(textures[k], 0x10) != 0) {
                                    k++;
                                    if (textureNum <= k) goto L83;
                                }
                            } else if (kind >= 0x50544C46) {
                                if (kind + (s32)(s32)0xADABB3BA == 0xF20000) {
                                    char p35 = curve[1];
                                    char p36 = curve[2];
                                    if ((s32)(material->mContentFlags & 0x10000) == 0) isValid = 0;
                                    if (p35 >= 7) isValid = 0;
                                    if (p36 == 2) goto L83;
                                } else {
                                    if (kind + (s32)(s32)0xACB9B3BA != 0xE0000) goto L83;
                                    char p37 = *curve;
                                    s32 v4 = material->mContentFlags << 0x1C;
                                    if (p37 >= 3) isValid = 0;
                                    char p38 = curve[1];
                                    char p39 = curve[2];
                                    if (p37 >= (u32)v4 >> 0x1E) isValid = 0;
                                    if (p38 >= 5) isValid = 0;
                                    if (p39 == 2) goto L83;
                                }
                            } else if (kind + (s32)(s32)0xBCBEB3BA == 0) {
                                char p310 = curve[1];
                                char p311 = curve[2];
                                if ((s32)(material->mContentFlags & 0x200) == 0) isValid = 0;
                                if (p310 != 0) isValid = 0;
                                if (p311 == 2) goto L83;
                            } else if (kind + (s32)(s32)0xBCBEB3BA == 0xC0000) {
                                char p312 = curve[2];
                                if (curve[1] >= 8) isValid = 0;
                                if (p312 == 2) goto L83;
                            } else {
                                if (kind + (s32)(s32)0xB4BEB3BA != 0x2080000) goto L83;
                                char p313 = curve[1];
                                char p314 = curve[2];
                                if ((s32)(material->mContentFlags & 0x1000) == 0) isValid = 0;
                                if (p313 >= 3) isValid = 0;
                                if (p314 == 2) goto L83;
                            }
                            isValid = 0;
                        L83:;
                            j++;
                        } while (curveNum > j);
                    }
                    i++;
                } while (blockNum > i);
                if (isValid == 0) goto L94;
            }
        }
        link = (s32)((u8*)mLinks + linkNum * 8);
        mLinkNum = linkNum + 1;
        field<s32>(link, 0x0) = (s32)material;
        field<s32>(link, 0x4) = (s32)content;
    L94:;
        isBound = 1;
    }
    return isBound;
}

void nw::lyt::AnimTransformBasic::animateMaterial(nw::lyt::Material* material, nw::lyt::ResAnimationContent* content)
{
    s32 r8;
    u16 textureIndex;
    s32 v23;
    s32 blockIndex = 0;
    if (content->mBlockNum > 0) {
        do {
            const char* block = &content->mName[content->mBlockOffsets[blockIndex]];
            s32 kind = field<s32>(block, 0x0);
            if (kind == 0x50544C46) {
                r8 = (s32)mTextures;
                f32 frame = mFrame;
                for (s32 i = 0; block[4] > i; i++) {
                    const char* curve = &block[field<s32>(block, i * 4 + 0x8)];
                    const char* keys = &curve[field<s32>(curve, 0x8)];
                    u16 keyNum = field<u16>(curve, 0x4);
                    if (keyNum != 1 && !(frame <= field<f32>(keys, 0x0))) {
                        const char* keysEnd = &keys[keyNum * 8];
                        if (field<f32>(keysEnd, -0x8) <= frame) {
                            textureIndex = field<u16>(keysEnd, -0x4);
                        } else {
                            s32 low = 0;
                            s32 high = keyNum - 1;
                            while (low != high - 1 && low != high) {
                                s32 middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
                                if (field<f32>(keys, middle * 8) > frame) {
                                    high = middle;
                                } else {
                                    low = middle;
                                }
                            }
                            const char* key = &keys[high * 8];
                            f32 distance = frame - field<f32>(key, 0x0);
                            if (!(-0.001f < distance) || !(distance < 0.001f)) key = &keys[low * 8];
                            textureIndex = field<u16>(key, 0x4);
                        }
                    } else {
                        textureIndex = field<u16>(keys, 0x4);
                    }
                    nw::lyt::TextureInfo* textureInfo = (nw::lyt::TextureInfo*)field<s32>(r8, textureIndex * 4);
                    if ((s32)textureInfo->mAddress != 0) {
                        ((nw::lyt::TexMap*)&material->mMemory[*curve * 32])->set(textureInfo);
                        material->mFlags &= 0xFB;
                    }
                }
            } else if (kind >= 0x50544C46) {
                if (kind + (s32)(s32)0xADABB3BA == 0xF20000) {
                    s32 j = 0;
                    f32 frame2 = mFrame;
                    if (block[4] > 0) {
                        r8 = 0xC;
                        do {
                            const char* curve2 = &block[field<s32>(block, j * 4 + 0x8)];
                            f32 value = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve2[field<s32>(curve2, 0x8)], field<u16>(curve2, 0x4), frame2) + 0.5f;
                            if (value < 0.0f) {
                                value = 0.0f;
                            } else if (value > 255.0f) {
                                value = 255.0f;
                            }
                            u32 contentFlags = material->mContentFlags;
                            s32 v10 = contentFlags << 0x1C >> 0x1E;
                            s32 v11 = contentFlags << 0x13 >> 0x1F;
                            s32 v12 = contentFlags << 16 >> 0x1D;
                            j++;
                            material->mMemory[(0x1C & contentFlags >> 4) + (0x18 & contentFlags >> 1) + (contentFlags << 0x1E >> 0x19) + v10 * 20 + (8 & contentFlags >> 6) + (r8 & contentFlags >> 8) + v11 * 12 + v12 * 20 + ((char*)curve2)[1]] = toUInt(value);
                        } while (block[4] > j);
                    }
                } else if (kind + (s32)(s32)0xACB9B3BA == 0xE0000) {
                    s32 k = 0;
                    f32 frame3 = mFrame;
                    if (block[4] > 0) {
                        do {
                            const char* curve3 = &block[field<s32>(block, k * 4 + 0x8)];
                            r8 = *curve3;
                            char matrixTarget = curve3[1];
                            k++;
                            field<f32>(material->mMemory, (material->mContentFlags << 0x1E >> 0x19) + r8 * 20 + matrixTarget * 4) = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve3[field<s32>(curve3, 0x8)], field<u16>(curve3, 0x4), frame3);
                            material->mFlags &= 0xFB;
                        } while (block[4] > k);
                    }
                }
            } else if (kind + (s32)(s32)0xBCBEB3BA == 0) {
                s32 m = 0;
                f32 frame4 = mFrame;
                if (block[4] > 0) {
                    do {
                        const char* curve4 = &block[field<s32>(block, m * 4 + 0x8)];
                        f32 reference = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve4[field<s32>(curve4, 0x8)], field<u16>(curve4, 0x4), frame4);
                        if (reference < 0.0f) {
                            reference = 0.0f;
                        } else if (reference > 1.0f) {
                            reference = 1.0f;
                        }
                        u32 contentFlags2 = material->mContentFlags;
                        m++;
                        s32 v15 = contentFlags2 << 0x1C >> 0x1E;
                        u32 contentFlags3 = material->mContentFlags;
                        s32 v16 = r8 & ~0xFF;
                        s32 v17 = contentFlags3 << 0x1C >> 0x1E;
                        r8 = v17 * 5;
                        u8* alphaTest = &material->mMemory[(0x18 & contentFlags3 >> 1) + (contentFlags3 << 0x1E >> 0x19) + r8 * 4];
                        field<s32>(alphaTest, 0x0) = material->mMemory[(0x18 & contentFlags2 >> 1) + (contentFlags2 << 0x1E >> 0x19) + v15 * 20] | v16;
                        field<f32>(alphaTest, 0x4) = reference;
                    } while (block[4] > m);
                }
            } else if (kind + (s32)(s32)0xBCBEB3BA == 0xC0000) {
                s32 n = 0;
                f32 frame5 = mFrame;
                if (block[4] > 0) {
                    r8 = 0x437F0000;
                    do {
                        const char* curve5 = &block[field<s32>(block, n * 4 + 0x8)];
                        f32 colorValue = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve5[field<s32>(curve5, 0x8)], field<u16>(curve5, 0x4), frame5) + 0.5f;
                        if (colorValue < 0.0f) {
                            colorValue = 0.0f;
                        } else if (bits(colorValue) > r8) {
                            colorValue = 255.0f;
                        }
                        char colorTarget = curve5[1];
                        s32 colorByte = (u8)toUInt(colorValue);
                        if (colorTarget < 8) {
                            if ((colorTarget & 3) == 0) {
                                material->mColors[(colorTarget >> 2)].r = colorByte;
                            } else if ((colorTarget & 3) == 1) {
                                material->mColors[(colorTarget >> 2)].g = colorByte;
                            } else if ((colorTarget & 3) == 2) {
                                material->mColors[(colorTarget >> 2)].b = colorByte;
                            } else if ((colorTarget & 3) == 3) {
                                material->mColors[(colorTarget >> 2)].a = colorByte;
                            }
                        }
                        n++;
                    } while (block[4] > n);
                }
            } else if (kind + (s32)(s32)0xB4BEB3BA == 0x2080000) {
                s32 curveIndex = 0;
                f32 frame6 = mFrame;
                if (block[4] > 0) {
                    r8 = 0x18;
                    do {
                        const char* curve6 = &block[field<s32>(block, curveIndex * 4 + 0x8)];
                        char indirectTarget = curve6[1];
                        f32 indirectValue = nw::lyt::calcHermiteCurve((nw::lyt::HermiteKey*)&curve6[field<s32>(curve6, 0x8)], field<u16>(curve6, 0x4), frame6);
                        u32 contentFlags4 = material->mContentFlags;
                        curveIndex++;
                        s32 v22 = contentFlags4 << 0x1C >> 0x1E;
                        field<f32>(material->mMemory, (0xC & contentFlags4 >> 8) + (contentFlags4 << 0x1E >> 0x19) + v22 * 20 + (r8 & contentFlags4 >> 1) + (8 & contentFlags4 >> 6) + indirectTarget * 4) = indirectValue;
                    } while (block[4] > curveIndex);
                }
            }
            v23 = blockIndex + 1;
            blockIndex++;
        } while (content->mBlockNum > v23);
    }
}

void nw::lyt::AnimTransformBasic::animate()
{
    if (mIsEnabled) {
        u16 linkNum = mLinkNum;
        for (s32 i = 0; i < linkNum; i++) {
            s32 link = (s32)((u8*)mLinks + i * 8);
            nw::lyt::ResAnimationContent* resAnimationContent = (nw::lyt::ResAnimationContent*)field<s32>(link, 0x4);
            if (!resAnimationContent->mIsMaterial) {
                animatePane((nw::lyt::Pane*)field<s32>(link, 0x0), resAnimationContent);
            } else {
                animateMaterial((nw::lyt::Material*)field<s32>(link, 0x0), resAnimationContent);
            }
        }
    }
}

void nw::lyt::AnimTransformBasic::bindGroup(nw::lyt::Group* group)
{
    nw::lyt::Material* material;
    s32 contentIndex = 0;
    nw::lyt::ResAnimationInfo* resource = mResource;
    s32 contentOffsets = (s32)((u8*)resource + resource->mContentsOffset);
    if (resource->mContentNum != 0) {
        do {
            nw::lyt::ResAnimationContent* resAnimationContent = (nw::lyt::ResAnimationContent*)((u8*)resource + field<s32>(contentOffsets, contentIndex * 4));
            if (!resAnimationContent->mIsMaterial) {
                nw::ut::internal::LinkListNode* next = group->mPanes.mNode.mNext;
                s32 pane = 0;
                if (next != &group->mPanes.mNode) {
                L2D:;
                    for (;;) {
                        s32 paneName = field<s32>(next, 0x8) + 128;
                        for (s32 i = 0; i < 0x18; i++) {
                            s32 name = (s8)resAnimationContent->mName[i];
                            if (name != field<s8>(paneName, i)) {
                                next = next->mNext;
                                if (next != &group->mPanes.mNode) goto L2D;
                                goto L3E;
                            }
                            if (name == 0) break;
                        }
                        pane = field<s32>(next, 0x8);
                        break;
                    }
                L3E:;
                    if (pane != 0) {
                        u16 linkNum = mLinkNum;
                        if (linkNum >= mLinkNumMax) break;
                        void* links = mLinks;
                        mLinkNum = linkNum + 1;
                        s32 link = (s32)((u8*)links + linkNum * 8);
                        field<s32>(link, 0x0) = pane;
                        field<s32>(link, 0x4) = (s32)resAnimationContent;
                    }
                }
            } else {
                nw::ut::internal::LinkListNode* next2 = group->mPanes.mNode.mNext;
                if (next2 != &group->mPanes.mNode) {
                    for (;;) {
                        s32 materialPane = field<s32>(next2, 0x8);
                        material = (nw::lyt::Material*)vcall<s32>(materialPane, 0x30, (s32)resAnimationContent, 0);
                        if (material) break;
                        next2 = next2->mNext;
                        if (next2 == &group->mPanes.mNode) goto L22;
                    }
                    if (!bindMaterial(material, resAnimationContent)) break;
                }
            }
        L22:;
            contentIndex = (u16)(contentIndex + 1);
        } while (resource->mContentNum > (u32)contentIndex);
    }
}

nw::lyt::AnimTransformBasic::AnimTransformBasic()
{
    unk4 = 0;
    unk8 = 0;
    mResource = NULL;
    mFrame = 0.0f;
    mIsEnabled = true;
    mTextures = NULL;
    mLinks = NULL;
    mLinkNum = 0;
    mLinkNumMax = 0;
}

// Between two keys the curve goes through both values with both slopes.
f32 nw::lyt::calcHermiteCurve(nw::lyt::HermiteKey* keys, s32 keyNum, f32 frame)
{
    if (keyNum == 1 || frame <= keys->mFrame) return keys->mValue;
    nw::lyt::HermiteKey* keysEnd = &keys[keyNum];
    if (field<f32>(keysEnd, -0xC) <= frame) return field<f32>(keysEnd, -0x8);
    s32 low = 0;
    s32 high = keyNum - 1;
    while (low != high - 1 && low != high) {
        s32 middle = (s32)(low + high + ((u32)(low + high) >> 0x1F)) >> 1;
        if (frame <= keys[middle].mFrame) {
            high = middle;
        } else {
            low = middle;
        }
    }
    nw::lyt::HermiteKey* nextKey = &keys[high];
    f32 nextFrame = nextKey->mFrame;
    nw::lyt::HermiteKey* key = &keys[low];
    if (-0.001f < frame - nextFrame && frame - nextFrame < 0.001f) return (u32)high < (u32)(keyNum - 1) && nextFrame == field<f32>(nextKey, 0xC) ? field<f32>(nextKey, 0x10) : nextKey->mValue;
    f32 keyFrame = key->mFrame;
    f32 inverseInterval = 1.0f / (nextFrame - keyFrame);
    f32 x2 = (frame - keyFrame) * (frame - keyFrame) * inverseInterval;
    f32 x3 = (frame - keyFrame) * (x2 * inverseInterval);
    return (x3 * inverseInterval * 2.0f - x2 * inverseInterval * 3.0f + 1.0f) * key->mValue + nextKey->mValue * (x3 * inverseInterval * -2.0f + x2 * inverseInterval * 3.0f) + key->mSlope * (x3 - x2 * 2.0f + (frame - keyFrame)) + nextKey->mSlope * (x3 - x2);
}
