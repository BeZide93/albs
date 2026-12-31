#include "Layout/BinaryBlockHeader.hpp"

#include "Actor/EventPlayerFunctions.hpp"
#include "Effect/Emitter.hpp"
#include "Layout/AnimResourceGroups.hpp"
#include "Layout/AnimShareGroupBind.hpp"
#include "Layout/LayoutResourceAccessor.hpp"
#include "Layout/Material.hpp"
#include "Library/FontResFont.hpp"
#include "Library/Gfx/IndexStream.hpp"
#include "Library/GxLowRequests.hpp"
#include "Library/Layout/FontRefLinkList.hpp"
#include "Library/LayoutAnimTransformBasic.hpp"
#include "Library/LayoutResourceAccessor.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/LinkListErase.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Scene/StrTreeMapDelegate.hpp"
#include "System/Heap.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

extern s32 data_006A8870[];

nw::lyt::TextureInfo* LayoutResourceAccessor::getTexture(const char* name)
{
    LayoutResourceAccessor* self = this;
    s32 key[3];
    s8 wantedCharacter;
    S_00687F18__18* value = NULL;
    new (((sead::SafeString*)key)) sead::SafeString(name);
    sead::StrTreeMapNode* node = self->mTextureMap.mRoot;
    if (node) {
    LA:;
        for (;;) {
            ((sead::SafeString*)key)->assureTermination();
            const char* wantedName = ((sead::SafeString*)key)->cstr();
            self = (LayoutResourceAccessor*)vcall<s32>((&node->mKey), 0x8);
            const char* nodeName = node->mKey.mStringTop;
            if (wantedName == nodeName) break;
            const char* wantedText = ((sead::SafeString*)key)->mStringTop;
            self = NULL;
            for (;;) {
                wantedCharacter = field<s8>(wantedText, (s32)self);
                if (wantedCharacter == 0 && field<u8>(nodeName, (s32)self) == 0) goto L2E;
                if (wantedCharacter != 0) {
                    s8 nodeCharacter = field<s8>(nodeName, (s32)self);
                    if (nodeCharacter == 0) break;
                    if (wantedCharacter >= nodeCharacter) {
                        if (wantedCharacter > nodeCharacter) break;
                        self = (LayoutResourceAccessor*)((u8*)self + 0x1);
                        if (0x40000 > (s32)self) continue;
                        goto L2E;
                    }
                }
                node = node->mLeft;
            L39:;
                if (node) goto LA;
                goto L30;
            }
            node = node->mRight;
            goto L39;
        }
    L2E:;
        if (node) value = &node->unk18;
    }
L30:;
    S_00687F18__18* foundValue = value;
    if (foundValue) self = (LayoutResourceAccessor*)value->unk0;
    if (!foundValue || !self) self = NULL;
    return (nw::lyt::TextureInfo*)self;
}

bool nw::ut::isValidBinaryFile(nw::ut::BinaryFileHeader* header, u32 signature, u32 version, s32 minBlockNum)
{
    s32 isValid;
    if ((s32)header->mSignature == (s32)signature && header->mByteOrder - 0xFE00 == 0xFF) {
        s32 fileVersion = header->mVersion;
        if ((s32)(version >> 0x18) == (s32)((u32)fileVersion >> 0x18) && version << 8 >> 0x18 >= (u32)(fileVersion << 8) >> 0x18 && version << 0x18 <= (u32)(fileVersion << 0x18) && (u32)header->mFileSize >= (u32)((minBlockNum << 3) + 0x14) && header->mBlockCount >= (u32)minBlockNum) {
            isValid = 1;
            return isValid;
        }
    }
    isValid = 0;
    return isValid;
}

nw::ut::BinaryBlockHeader* nw::ut::getNextBinaryBlock(nw::ut::BinaryFileHeader* header, nw::ut::BinaryBlockHeader* block)
{
    s32 nextBlock;
    if (header->mByteOrder - 0xFE00 != 0xFF) {
        if (!block) {
            if (header->mBlockCount == 0) return NULL;
            u16 headerSize = header->mHeaderSize;
            nextBlock = (s32)((u8*)header + (headerSize >> 8 | (u8)headerSize << 8));
        } else {
            u32 size = block->mSize;
            nextBlock = (s32)((u8*)block + (size << 0x18 | size << 16 >> 0x18 << 16 | size << 8 >> 0x18 << 8 | size >> 0x18));
        }
        s32 fileSize = header->mFileSize;
        if ((s32)((u8*)header + (fileSize << 0x18 | (u32)(fileSize << 16) >> 0x18 << 16 | (u32)(fileSize << 8) >> 0x18 << 8 | (u32)fileSize >> 0x18)) <= (u32)nextBlock) return NULL;
    } else {
        if (block) {
            nextBlock = (s32)((u8*)block + block->mSize);
        } else {
            if (header->mBlockCount == 0) return NULL;
            nextBlock = (s32)((u8*)header + header->mHeaderSize);
        }
        if ((u32)(s32)((u8*)header + header->mFileSize) <= (u32)nextBlock) return NULL;
    }
    return (nw::ut::BinaryBlockHeader*)nextBlock;
}

bool nw::lyt::TextureInfo::load(void* data, u32 size)
{
    u16 blockCount;
    s32 imageSize = field<s32>(data, size - 0x4);
    nw::ut::BinaryFileHeader* header = (nw::ut::BinaryFileHeader*)((u8*)data + (imageSize + 3 & ~3));
    bool isValid = nw::ut::isValidBinaryFile(header, 0x4D494C46, 0x3000000, 1);
    if (isValid) {
        nw::ut::BinaryBlockHeader* imageBlock = NULL;
        nw::ut::BinaryBlockHeader* block = imageBlock;
        s32 blockIndex = (s32)imageBlock;
        if (header->mBlockCount > 0) {
            do {
                nw::ut::BinaryBlockHeader* nextBlock = nw::ut::getNextBinaryBlock(header, block);
                block = nextBlock;
                blockIndex++;
                blockCount = header->mBlockCount;
                if ((s32)(nextBlock->mKind + (s32)(s32)0x989E9297) == 0) imageBlock = block;
            } while (blockCount > blockIndex);
            if (imageBlock) {
                u8 format = imageBlock->mFormat;
                u16 width = imageBlock->mWidth;
                u16 height = imageBlock->mHeight;
                s32 minSize = data_006A8870[format * 5];
                s32 textureWidth = (u16)minSize;
                while (textureWidth != 0 && width > (u32)textureWidth) {
                    textureWidth = 0xFFFF & textureWidth << 1;
                }
                s32 textureHeight = (u16)minSize;
                while (textureHeight != 0 && height > (u32)textureHeight) {
                    textureHeight = 0xFFFF & textureHeight << 1;
                }
                flushDataCache(data, imageSize);
                s32 address = nngxGetPhysicalAddr(data);
                s32 v13 = (u32)(imageBlock->mTextureFlags << 0x1C) >> 0x1E;
                mAddress = address;
                mTexture = 0;
                field<s32>(this, 0x4) = (u16)width | height << 16;
                field<s32>(this, 0xC) = (u16)textureWidth | textureHeight << 16;
                mFormat = format;
                unk9 = v13;
                isValid = true;
                return isValid;
            }
        }
        return false;
    }
    return isValid;
}

void nw::lyt::AnimResource::set(nw::ut::BinaryFileHeader* file)
{
    mFile = NULL;
    mInfo = NULL;
    mTag = NULL;
    mShare = NULL;
    s32 block = nw::ut::isValidBinaryFile(file, 0x4E414C46, 0x3000000, 1);
    if (block != 0) {
        mFile = file;
        s32 i = 0;
        block = (s32)((u8*)file + file->mHeaderSize);
        if (file->mBlockCount > 0) {
            do {
                s32 kind = field<s32>(block, 0x0);
                if (kind + (s32)(s32)0xCE979E90 == 0) {
                    mShare = (nw::lyt::ResAnimationShare*)block;
                } else if (kind + (s32)(s32)0xCE979E90 == 0x10000) {
                    mInfo = (nw::lyt::ResAnimationInfo*)block;
                } else if (kind + (s32)(s32)0xCE979E90 == 0xC0000) {
                    mTag = (nw::lyt::ResAnimationTag*)block;
                }
                i++;
                block += field<s32>(block, 0x4);
            } while (file->mBlockCount > i);
        }
    }
}

void nw::lyt::AnimResource::initialize()
{
    mFile = NULL;
    mInfo = NULL;
    mTag = NULL;
    mShare = NULL;
}

void* SarcReader::getFile(s32 index, SarcFileInfo* outInfo)
{
    if (index >= 0) {
        s32 nodeNum = mNodeNum;
        if (nodeNum > index) {
            s32 start = ((u32)nodeNum > (u32)index ? &mNodes[index] : mNodes)->mStart;
            if (outInfo) {
                s32 end = ((u32)nodeNum > (u32)index ? &mNodes[index] : mNodes)->mEnd;
                if ((u32)start > (u32)end) return NULL;
                outInfo->mSize = end - start;
                outInfo->mOffset = start;
            }
            return (void*)(mFileData + start);
        }
    }
    return NULL;
}

s32 SarcReader::findFile(const char* path)
{
    s32 index;
    s32 hash = 0;
    s32 multiplier = field<s32>(mFileTable, 0x8);
    s32 position = hash;
    if (*path != 0) {
        do {
            s32 character = (s8)path[position];
            position++;
            hash = hash * multiplier + character;
        } while (path[position] != 0);
    }
    s32 nodeNum = mNodeNum;
    SarcFileNode* nodes = mNodes;
    s32 first = 0;
    s32 last = nodeNum;
    for (;;) {
        index = (s32)(first + last + ((u32)(first + last) >> 0x1F)) >> 1;
        u32 nodeHash = nodes[index].mHash;
        s32 wantedHash = hash;
        if ((s32)nodeHash == wantedHash) break;
        if (nodeHash >= (u32)wantedHash) {
            if (last != index) {
                last = index;
                continue;
            }
        } else if (first != index) {
            first = index;
            continue;
        }
        return -1;
    }
    if (index == -1) return -1;
    if ((u32)nodeNum > (u32)index) nodes = &nodes[index];
    s32 nameOffset = nodes->mNameOffset;
    if (nameOffset != 0) {
        index = (s32)(index - ((u32)nameOffset >> 0x18)) + 1;
        while (nodeNum > index) {
            SarcFileNode* node = (u32)mNodeNum > (u32)index ? &mNodes[index] : NULL;
            if ((s32)node->mHash != hash) return -1;
            const char* names = mNames;
            s32 nameIndex = node->mNameOffset & 0xFFFFFF;
            if ((u32)(s32)&names[nameIndex] > (u32)mFileData) return -1;
            s32 difference = func_0010FBAC(path, &names[nameIndex * 4]);
            if (difference == 0) break;
            index++;
        }
    }
    return index;
}

nw::ut::internal::LinkListNode* nw::lyt::FontRefLinkList::add(const char* name, nw::font::ResFont* font, bool isOwned)
{
    char nextCharacter;
    const char* source = name;
    void* p2 = nw::lyt::allocateMemory(0x90, 4);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x88) = 0;
        void* p3 = p2;
        field<u8>(p2, 0x8C) = 0;
        s32 destination = (s32)((u8*)p2 + 0x8);
        s32 length = 0;
        do {
            length++;
            field<u8>(destination, 0x0) = *source;
            destination++;
            nextCharacter = source[1];
            source = &source[1];
        } while (nextCharacter != 0 && 0x7F > (u32)length);
        field<u8>(destination, 0x0) = 0;
        field<s32>(p3, 0x88) = (s32)font;
        field<u8>(p3, 0x8C) = isOwned;
        ((nw::ut::internal::LinkListImpl*)this)->insert(&mNode, (nw::ut::internal::LinkListNode*)p3);
        p2 = p3;
    }
    return (nw::ut::internal::LinkListNode*)p2;
}

nw::font::ResFont* nw::lyt::FontRefLinkList::find(const char* name)
{
    nw::ut::internal::LinkListNode* next = mNode.mNext;
    if (next != &mNode) {
    L5:;
        for (;;) {
            s32 linkName = (s32)((u8*)next + 0x8);
            for (s32 i = 0; i < 128; i++) {
                s32 character = (s8)name[i];
                if (character != field<s8>(linkName, i)) {
                    next = next->mNext;
                    if (next != &mNode) goto L5;
                    return NULL;
                }
                if (character == 0) break;
            }
            return (nw::font::ResFont*)field<s32>(next, 0x88);
        }
        return (nw::font::ResFont*)field<s32>(next, 0x88);
    }
    return NULL;
}

bool nw::lyt::ResourceAccessor::loadTexture(nw::lyt::TextureInfo* texture, const char* name)
{
    s32 size = 0;
    void* data = getResource('timg', name, &size);
    return data != NULL && size != 0 && texture->load(data, size);
}

nw::font::ResFont* nw::lyt::ResourceAccessor::loadFont(const char* name)
{
    s32 size = 0;
    void* data = getResource('font', name, &size);
    if (data == NULL || size == 0) return NULL;

    void* memory = nw::lyt::allocateMemory(sizeof(nw::font::ResFont), 4);
    if (memory == NULL) return NULL;
    nw::font::ResFont* font = new (memory) nw::font::ResFont();
    if (font->setResource(data)) return font;
    font->~ResFont();
    nw::lyt::freeMemory(font);
    return NULL;
}

void* nw::lyt::ArcResourceAccessor::getResource(u32 type, const char* name, s32* outSize)
{
    SarcFileInfo info;
    s32 path[64];
    s32 typeName[3];
    void* file;
    field<u8>(typeName, 0x0) = (s32)type >> 0x18;
    field<u8>(typeName, 0x1) = (s32)type >> 16;
    field<u8>(typeName, 0x2) = (s32)type >> 8;
    field<u8>(typeName, 0x3) = type;
    field<u8>(typeName, 0x4) = 0;
    if (mRootDirectory[0] == 0x2E && mRootDirectory[1] == 0) {
        nw::ut::snprintf((const char*)path, 0x100, 0xFF, "%s/%s", (s32)typeName, name);
    } else {
        nw::ut::snprintf((const char*)path, 0x100, 0xFF, "%s/%s/%s", &mRootDirectory[0], (s32)typeName, name);
    }
    s32 index = mReader.findFile((const char*)path);
    if (index == -1) {
        file = NULL;
    } else {
        info.mOffset = 0;
        info.mSize = 0;
        file = mReader.getFile(index, &info);
        if (outSize) *outSize = info.mSize;
    }
    return file;
}

nw::font::ResFont* nw::lyt::ArcResourceAccessor::getFont(const char* name)
{
    nw::font::ResFont* font = mFonts.find(name);
    if (!font) {
        nw::font::ResFont* loadedFont = loadFont(name);
        font = loadedFont;
        if (font) mFonts.add(name, loadedFont, true);
    }
    return font;
}
