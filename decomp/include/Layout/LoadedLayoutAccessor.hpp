#pragma once

#include "Layout/AnimShareGroupBind.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class LayoutResourceAccessor;
class LoadedLayoutAccessor;
struct S_C_006E36D4_4;
namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class TextureInfo; } }

// 0x4 bytes, as far as is known
struct S_C_006E36D4_4
{
    s32 unk0; // 0
};

// Looks for a file, font or texture in every layout archive that is loaded.
// 0x9c bytes, as far as is known
class LoadedLayoutAccessor : public nw::lyt::ResourceAccessor
{
public:
    virtual s32 vf00() { return 0; } // never called: not in the game, v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual void* getResource(u32 type, const char* name, s32* outSize); // 00359344 v0C
    virtual nw::font::ResFont* getFont(const char* name); // 003593D4 v10
    virtual nw::lyt::TextureInfo* getTexture(const char* name); // 003592C4 v14

    s32* mLoadedIndices; // 4
    s32 mLoadedMax; // 8
    s32 mLoadedHead; // C
    s32 mLoadedNum; // 10
    s32 mLoadedBuffer[17]; // 14
    LayoutResourceAccessor* mAccessors[17]; // 58
};
