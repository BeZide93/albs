#pragma once

#include "Field/StrTreeMap.hpp"
#include "Library/LayoutResourceAccessor.hpp"
#include "Raw.hpp"

namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class TextureInfo; } }

// Finds a layout's files in its archive, and keeps the textures in a tree by their names.
// 0x90 bytes, as far as is known
class LayoutResourceAccessor : public nw::lyt::ArcResourceAccessor
{
public:
    virtual nw::lyt::TextureInfo* getTexture(const char* name); // 0026EA80 v14
    bool attach(void* data, const char* rootDirectory); // 003FF1AC
    void registerFont(const char* name, nw::font::ResFont* font); // 003FDE0C
    void registerTexture(const char* name); // 0026E810

    sead::StrTreeMap mTextureMap; // 7C
};
