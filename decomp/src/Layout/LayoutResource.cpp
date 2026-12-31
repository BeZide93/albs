#include "Layout/LayoutResource.hpp"

#include "Actor/Object/MapLoruleCastle.hpp"
#include "Gfx/LayoutArchiveMgr.hpp"
#include "Heap/Heap.hpp"
#include "Heap/HeapMgrCurrent.hpp"
#include "Layout/BinaryBlockHeader.hpp"
#include "Layout/LayoutResourceAccessor.hpp"
#include "Library/FontResFont.hpp"
#include "Library/Layout/FontRefLinkList.hpp"
#include "Library/Layout/TextureLinkList.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/LinkListErase.hpp"
#include "Library/LongDivision.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Menu/SharedWindowCreate.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "Sound/SoundLink.hpp"
#include "System/FramebufferState.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "System/TreeMapNodeColor.hpp"
#include "Types.hpp"

extern u8 data_006F4F84[];

void LayoutResource::doCreate(u8* buffer, u32 size, sead::Heap* heap)
{
    SarcFileName fileName;
    s32 b68[2];
    s32 string[2];
    s32 reader[8];
    s32 b28;
    s32 j;
    s32 isFound;
    const char* textureName;
    if (!heap) {
        field<s32>(reader, 0x1C) = 1;
    } else {
        field<s32>(reader, 0x1C) = (s32)sHeapMgr->setCurrentHeap(heap);
    }
    mAccessor.attach(buffer, ".");
    nw::font::ResFont* fonts = sFontMgr->mFonts[0];
    mAccessor.registerFont(((sead::SafeString*)((u8*)fonts + 0x48))->cstr(), fonts);
    nw::font::ResFont* fonts2 = sFontMgr->mFonts[1];
    mAccessor.registerFont(((sead::SafeString*)((u8*)fonts2 + 0x48))->cstr(), fonts2);
    new (reader) SarcReader();
    ((SarcReader*)reader)->attach(buffer);
    b28 = 0;
    fileName.mName[0] = 0;
L31:;
    while (((SarcReader*)reader)->readFileNames(&b28, &fileName, 1) != 0) {
        field<s32>(b68, 0x4) = (s32)&fileName;
        s32 nameLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)&fileName))->calcLength();
        s32 prefixLength = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("timg"))->calcLength();
        s32 i = 0;
        if (nameLength - prefixLength < 0) {
            if ((0 ^ 1) != 0) continue;
        } else {
            for (;;) {
                new (((sead::SafeString*)string)) sead::SafeString((const char*)(field<s32>(b68, 0x4) + i));
                s32 v14 = prefixLength;
                ((void (*)(s32))data_006F5990)((s32)((sead::SafeString*)string));
                const char* p = ((sead::SafeString*)string)->cstr();
                const char* p2 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString("timg"))->cstr();
                if (p != p2) {
                    if (v14 > 0x40000) {
                        v14 = 0x40000;
                        j = 0;
                    } else {
                        j = 0;
                        if (v14 <= 0) goto L8D;
                    }
                    const char* stringTop = ((sead::SafeString*)string)->mStringTop;
                    for (;;) {
                        s32 stringTop2 = (s8)stringTop[j];
                        if (stringTop2 == 0 && p2[j] == 0) goto L8D;
                        if (stringTop2 == 0) break;
                        s32 p22 = (s8)p2[j];
                        if (p22 == 0 || stringTop2 != p22) break;
                        j++;
                        if (j >= v14) goto L8D;
                    }
                    isFound = 0;
                    goto L90;
                }
            L8D:;
                isFound = 1;
            L90:;
                if (isFound != 0) break;
                i++;
                if (nameLength - prefixLength < i) {
                    if ((0 ^ 1) != 0) goto L31;
                    goto L9C;
                }
            }
            if (i != -1) {
                if ((1 ^ 1) != 0) continue;
            } else if ((0 ^ 1) != 0) {
                continue;
            }
        }
    L9C:;
        const char* p3 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString((const char*)&fileName))->cstr();
        s32 k = 0;
        while (p3[k] != 0) {
            k++;
            if (k <= 0x40000) continue;
        LAF:;
            textureName = (const char*)data_006C57E0;
        LB0:;
            mAccessor.registerTexture(((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(textureName))->cstr());
            goto L31;
        }
        if (k > 0x40000 || k < 5) goto LAF;
        textureName = &p3[5];
        goto LB0;
    }
    (((SarcReader*)(SarcReader*)reader))->~SarcReader();
    sead::Heap* heap2 = (sead::Heap*)field<s32>(reader, 0x1C);
    if ((u32)(s32)heap2 != (u32)1) sHeapMgr->setCurrentHeap(heap2);
}

LayoutResource::~LayoutResource()
{
}

void LayoutResourceAccessor::registerTexture(const char* name)
{
    s32 string[2];
    s32 stringTop2;
    sead::StrTreeMapNode* strTreeMapNode;
    void* p = operator new(4);
    S_00687F18__18* s_00687F18__18 = NULL;
    if (p) {
        field<s32>(p, 0x0) = (s32)s_00687F18__18;
    } else {
        p = NULL;
    }
    void* textureInfoHolder = p;
    void* textureInfo = operator new(0x14);
    if (textureInfo) {
        field<s32>(textureInfo, 0x0) = (s32)s_00687F18__18;
        field<u16>(textureInfo, 0x4) = (s32)s_00687F18__18;
        field<u16>(textureInfo, 0x6) = (s32)s_00687F18__18;
        field<u16>(textureInfo, 0xC) = (s32)s_00687F18__18;
        field<u16>(textureInfo, 0xE) = (s32)s_00687F18__18;
        field<s32>(textureInfo, 0x10) = (s32)s_00687F18__18;
    }
    field<s32>(textureInfoHolder, 0x0) = (s32)textureInfo;
    vcall<void>(this, 0x18, (s32)textureInfo, (s32)name);
    new (((sead::SafeString*)string)) sead::SafeString(name);
    if (mTextureMap.mCapacity <= mTextureMap.mSize) {
        sead::StrTreeMapNode* root = mTextureMap.mRoot;
        if (root) {
        L67:;
            for (;;) {
                ((sead::SafeString*)string)->assureTermination();
                const char* p4 = ((sead::SafeString*)string)->cstr();
                const char* p5 = root->mKey.cstr();
                if (p4 == p5) break;
                const char* stringTop = ((sead::SafeString*)string)->mStringTop;
                s32 i = 0;
                for (;;) {
                    stringTop2 = (s8)stringTop[i];
                    if (stringTop2 == 0 && p5[i] == 0) goto L8B;
                    if (stringTop2 != 0) {
                        s32 p52 = (s8)p5[i];
                        if (p52 == 0) break;
                        if (stringTop2 >= p52) {
                            if (stringTop2 > p52) break;
                            i++;
                            if (0x40000 > i) continue;
                            goto L8B;
                        }
                    }
                    root = root->mLeft;
                L96:;
                    if (root) goto L67;
                    goto L8E;
                }
                root = root->mRight;
                goto L96;
            }
        L8B:;
            if (!root) return;
            s_00687F18__18 = &root->unk18;
        }
    L8E:;
        if (s_00687F18__18) s_00687F18__18->unk0 = (S_00687F18__18*)field<s32>(textureInfoHolder, 0x0);
        return;
    }
    sead::StrTreeMapNode* freeNodes = mTextureMap.mFreeNodes;
    if (freeNodes) {
        mTextureMap.mFreeNodes = (sead::StrTreeMapNode*)freeNodes->unk0;
        new (&freeNodes->mKey) sead::SafeString((const char*)data_006C57E0);
        freeNodes->mLeft = (sead::StrTreeMapNode*)s_00687F18__18;
        freeNodes->mRight = (sead::StrTreeMapNode*)s_00687F18__18;
        freeNodes->mColor = cTreeMapNodeColor_Red;
        freeNodes->unk0 = (S_00687F18__0*)data_006F4F84;
        freeNodes->unk18.unk0 = (S_00687F18__18*)field<s32>(textureInfoHolder, 0x0);
        field<s32>(freeNodes, 0x1C) = (s32)&mTextureMap;
        freeNodes->unk60 = (s32)s_00687F18__18;
        const char* p6 = ((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name))->cstr();
        s32 j = 0;
        while (p6[j] != 0) {
            j++;
            if (j <= 0x40000) continue;
        L4B:;
            j = (s32)s_00687F18__18;
        L4C:;
            if (0x41 <= j) j = 64;
            memcpy((u8*)freeNodes + 0x20, (void*)((sead::SafeString*)&(const sead::SafeString&)sead::SafeString(name))->cstr(), j);
            field<u8>(freeNodes, j + 0x20) = (s32)s_00687F18__18;
            strTreeMapNode = freeNodes;
            freeNodes->mKey.mStringTop = (const char*)((u8*)freeNodes + 0x20);
            goto L5A;
        }
        if (j <= 0x40000) goto L4C;
        goto L4B;
    }
    strTreeMapNode = NULL;
L5A:;
    mTextureMap.mSize++;
    sead::StrTreeMapNode* strTreeMapNode2 = mTextureMap.insert(mTextureMap.mRoot, strTreeMapNode);
    mTextureMap.mRoot = strTreeMapNode2;
    strTreeMapNode2->mColor = (TreeMapNodeColor)(s32)s_00687F18__18;
}

bool SarcReader::attach(void* data)
{
    if (data) {
        mData = data;
        if (compareStrings((const char*)data, "SARC", 4) == 0) {
            void* data2 = mData;
            s32 v2 = 1;
            u16 v3 = field<u16>(data2, 0x6);
            if ((u8)v3 != 0xFF && (u8)v3 == 0xFE && (s32)((u32)(v3 << 16) >> 0x18) == 0xFF) v2 = 0;
            mIsNativeEndian = v2;
            if (v2 == 1 && field<u16>(data2, 0x10) == 0x100 && field<u16>(data2, 0x4) == 0x14) {
                mFileTable = (u8*)data + 0x14;
                if (compareStrings((const char*)((u8*)data + 0x14), "SFAT", 4) == 0) {
                    void* fileTable = mFileTable;
                    if (field<u16>(fileTable, 0x4) == 0xC) {
                        u16 v5 = field<u16>(fileTable, 0x6);
                        if (v5 < 0x4000) {
                            void* data3 = mData;
                            s32 v6 = (s32)((u8*)data + field<u16>(data3, 0x4) + 0xC);
                            if (v5 > 0 && v6 != 0) {
                                mNodeNum = v5;
                                mNodes = (SarcFileNode*)v6;
                            }
                            const char* p = (const char*)((u8*)data + field<u16>(data3, 0x4) + field<u16>(fileTable, 0x4) + field<u16>(fileTable, 0x6) * 16);
                            if (compareStrings(p, "SFNT", 4) == 0 && field<u16>(p, 0x4) == 8) {
                                mNames = &p[8];
                                void* data4 = mData;
                                s32 v8 = field<s32>(data4, 0xC);
                                if ((s32)&p[(s32)data4 * -1 + 8] <= v8) {
                                    mFileData = (s32)((u8*)data + v8);
                                    return true;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}

s32 SarcReader::readFileNames(s32* index, SarcFileName* names, s32 num)
{
    s32 readNum = 0;
    for (;;) {
        s32 nodeIndex = *index + readNum;
        if ((u32)nodeIndex >= field<u16>(mFileTable, 0x6) || (u32)readNum >= (u32)num) break;
        s32 nodeNum = mNodeNum;
        s32 nameOffset = ((u32)nodeNum > (u32)nodeIndex ? &mNodes[nodeIndex] : mNodes)->mNameOffset;
        if (nameOffset == 0) {
            nw::ut::snprintf(&names[readNum].mName[0], 0x100, 0xFF, "%08x", ((u32)nodeNum > (u32)nodeIndex ? &mNodes[nodeIndex] : mNodes)->mHash);
        } else {
            const char* names2 = mNames;
            if ((u32)(s32)&names2[(nameOffset & 0xFFFFFF)] > (u32)mFileData) {
                names[readNum].mName[0] = 0;
            } else {
                const char* source = &names2[(nameOffset & 0xFFFFFF) * 4];
                s32 i = 0;
                s32 destination = (s32)&names[readNum];
                while (0xFF > (u32)i) {
                    i++;
                    field<u8>(destination, 0x0) = *source;
                    destination++;
                    char p2 = source[1];
                    source = &source[1];
                    if (p2 == 0) break;
                }
                field<u8>(destination, 0x0) = 0;
            }
        }
        readNum++;
    }
    *index += readNum;
    return readNum;
}

SarcReader::SarcReader()
{
    mData = NULL;
    mFileTable = NULL;
    mNames = NULL;
    mNodeNum = 0;
    mNodes = NULL;
    mFileData = 0;
    mIsNativeEndian = true;
}

SarcReader::~SarcReader()
{
    mNodeNum = 0;
    mNodes = NULL;
}

void nw::lyt::TextureInfo::freeTexture()
{
    void* deallocator;
    u32 texture = mTexture;
    if ((s32)texture != 0) {
        deallocator = NULL;
        nngxGetAllocator(NULL, &deallocator);
        s32 deallocate = (s32)deallocator;
        if (deallocate != 0) ((void (*)(s32, s32, s32, s32))deallocate)(texture << 0x1E >> 0xE, 0x101, 0, texture & ~3);
    }
}

void LayoutResourceAccessor::registerFont(const char* name, nw::font::ResFont* font)
{
    mFonts.add(name, font, false);
}

nw::lyt::FontRefLinkList::~FontRefLinkList()
{
    while (mNum != 0) {
        nw::ut::internal::LinkListNode* next = mNode.mNext;
        ((nw::ut::internal::LinkListImpl*)this)->erase(next);
        if (next) {
            if (field<u8>(next, 0x8C) != 0) {
                void* p = (void*)field<s32>(next, 0x88);
                if (p) {
                    vcall<void>(p, 0x4);
                    nw::lyt::freeMemory(p);
                }
                field<s32>(next, 0x88) = 0;
            }
            nw::lyt::freeMemory(next);
        }
    }
}

nw::lyt::TextureLinkList::~TextureLinkList()
{
    while (mNum != 0) {
        nw::ut::internal::LinkListNode* next = mNode.mNext;
        ((nw::ut::internal::LinkListImpl*)this)->erase(next);
        if (next) {
            if (field<s32>(next, 0x98) != 0) ((nw::lyt::TextureInfo*)((u8*)next + 0x88))->freeTexture();
            nw::lyt::freeMemory(next);
        }
    }
}

bool LayoutResourceAccessor::attach(void* data, const char* rootDirectory)
{
    char character;
    const char* source = rootDirectory;
    bool isAttached = mReader.attach(data);
    if (isAttached) {
        s32 i = 0;
        const char* destination = &mRootDirectory[0];
        s32 v3 = i;
        mData = data;
        do {
            i++;
            *((char*)destination) = *source;
            destination = &destination[1];
            character = source[1];
            source = &source[1];
        } while (character != 0 && 0x3F > (u32)i);
        *((char*)destination) = v3;
        isAttached = true;
    }
    return isAttached;
}
