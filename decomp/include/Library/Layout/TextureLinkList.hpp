#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class TextureInfo; } }
namespace nw { namespace lyt { class TextureLinkList; } }

// The textures that a resource accessor has loaded, by name.
// 0xc bytes, as far as is known
class nw::lyt::TextureLinkList
{
public:
    ~TextureLinkList(); // 003FE238
    nw::lyt::TextureInfo* add(const char* name); // 003FE1A4
    nw::lyt::TextureInfo* find(const char* name); // 005689FC

    s32 mNum; // 0
    nw::ut::internal::LinkListNode mNode; // 4
};
