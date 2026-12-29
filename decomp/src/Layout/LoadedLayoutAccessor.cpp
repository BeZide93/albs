#include "Layout/LoadedLayoutAccessor.hpp"

#include "Layout/LayoutResourceAccessor.hpp"
#include "Library/FontResFont.hpp"
#include "Library/LayoutResourceAccessor.hpp"
#include "Library/LayoutTexMap.hpp"
#include "Raw.hpp"
#include "Types.hpp"

nw::lyt::TextureInfo* LoadedLayoutAccessor::getTexture(const char* name)
{
    s32* loadedIndex;
    nw::lyt::TextureInfo* texture;
    for (s32 i = 0; mLoadedNum > i; i++) {
        if ((u32)mLoadedNum <= (u32)i) {
            loadedIndex = mLoadedIndices;
        } else {
            s32 loadedMax = mLoadedMax;
            s32 slot = mLoadedHead + i;
            if (loadedMax <= slot) slot -= loadedMax;
            loadedIndex = &mLoadedIndices[slot];
        }
        LayoutResourceAccessor* accessor = mAccessors[*loadedIndex];
        texture = accessor->getTexture(name);
        if (texture) return texture;
    }
    texture = NULL;
    return texture;
}

void* LoadedLayoutAccessor::getResource(u32 type, const char* name, s32* outSize)
{
    for (s32 i = 0; i < mLoadedNum; i++) {
        s32 slot = 0;
        if ((u32)i < (u32)mLoadedNum) {
            slot = mLoadedHead + i;
            if (slot >= mLoadedMax) slot -= mLoadedMax;
        }
        nw::lyt::ArcResourceAccessor* accessor = (nw::lyt::ArcResourceAccessor*)mAccessors[mLoadedIndices[slot]];
        void* resource = accessor->getResource(type, name, outSize);
        if (resource != NULL) return resource;
    }
    return NULL;
}

nw::font::ResFont* LoadedLayoutAccessor::getFont(const char* name)
{
    s32* loadedIndex;
    nw::font::ResFont* font;
    for (s32 i = 0; mLoadedNum > i; i++) {
        if ((u32)mLoadedNum <= (u32)i) {
            loadedIndex = mLoadedIndices;
        } else {
            s32 loadedMax = mLoadedMax;
            s32 slot = mLoadedHead + i;
            if (loadedMax <= slot) slot -= loadedMax;
            loadedIndex = &mLoadedIndices[slot];
        }
        LayoutResourceAccessor* accessor = mAccessors[*loadedIndex];
        font = accessor->getFont(name);
        if (font) return font;
    }
    font = NULL;
    return font;
}
