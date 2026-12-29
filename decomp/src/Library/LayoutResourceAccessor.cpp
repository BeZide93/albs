#include "Library/LayoutResourceAccessor.hpp"

#include "Layout/AnimShareGroupBind.hpp"
#include "Library/Layout/TextureLinkList.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Library/LinkListConstructors.hpp"
#include "Library/PaneVisitor.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

extern u8 data_006EFE98[];

nw::lyt::ResourceAccessor::ResourceAccessor()
{
    field<s32>(this, 0x0) = (s32)data_006EFE98;
}

nw::lyt::TextureInfo* nw::lyt::TextureLinkList::add(const char* name)
{
    char character;
    const char* source = name;
    void* p2 = nw::lyt::allocateMemory(0x9C, 4);
    if (p2) {
        field<s32>(p2, 0x0) = 0;
        void* link = p2;
        field<s32>(p2, 0x4) = 0;
        field<s32>(p2, 0x88) = 0;
        field<u16>(p2, 0x8C) = 0;
        field<u16>(p2, 0x8E) = 0;
        field<u16>(p2, 0x94) = 0;
        field<u16>(p2, 0x96) = 0;
        field<s32>(p2, 0x98) = 0;
        s32 destination = (s32)((u8*)link + 0x8);
        s32 length = 0;
        field<u8>(link, 0x8) = 0;
        do {
            length++;
            field<u8>(destination, 0x0) = *source;
            destination++;
            character = source[1];
            source = &source[1];
        } while (character != 0 && 0x7F > (u32)length);
        field<u8>(destination, 0x0) = 0;
        ((nw::ut::internal::LinkListImpl*)this)->insert(&mNode, (nw::ut::internal::LinkListNode*)link);
        p2 = (u8*)link + 0x88;
    }
    return (nw::lyt::TextureInfo*)p2;
}

nw::lyt::TextureInfo* nw::lyt::ArcResourceAccessor::getTexture(const char* name)
{
    nw::lyt::TextureInfo* textureInfo = mTextures.find(name);
    if (!textureInfo) {
        nw::lyt::TextureInfo* textureInfo2 = mTextures.add(name);
        if (textureInfo2) loadTexture(textureInfo2, name);
        textureInfo = textureInfo2;
    }
    return textureInfo;
}

nw::lyt::ArcResourceAccessor::ArcResourceAccessor()
{
    mData = NULL;
    mFonts.mNum = 0;
    mFonts.mNode.mNext = &mFonts.mNode;
    mFonts.mNode.mPrev = &mFonts.mNode;
    mTextures.mNum = 0;
    mTextures.mNode.mNext = &mTextures.mNode;
    mTextures.mNode.mPrev = &mTextures.mNode;
    mRootDirectory[0] = 0;
}

nw::lyt::TextureInfo* nw::lyt::TextureLinkList::find(const char* name)
{
    nw::ut::internal::LinkListNode* next = mNode.mNext;
    if (next != &mNode) {
    L5:;
        for (;;) {
            s32 textureName = (s32)((u8*)next + 0x8);
            for (s32 i = 0; i < 128; i++) {
                s32 character = (s8)name[i];
                if (character != field<s8>(textureName, i)) {
                    next = next->mNext;
                    if (next != &mNode) goto L5;
                    return NULL;
                }
                if (character == 0) break;
            }
            return (nw::lyt::TextureInfo*)((u8*)next + 0x88);
        }
        return (nw::lyt::TextureInfo*)((u8*)next + 0x88);
    }
    return NULL;
}
