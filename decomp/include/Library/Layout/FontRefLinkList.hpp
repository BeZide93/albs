#pragma once

#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

namespace nw { namespace font { class ResFont; } }
namespace nw { namespace lyt { class FontRefLinkList; } }

// The fonts that a resource accessor knows, by name. It deletes those that it loaded itself.
// 0xc bytes, as far as is known
class nw::lyt::FontRefLinkList
{
public:
    ~FontRefLinkList(); // 003FDF0C
    nw::ut::internal::LinkListNode* add(const char* name, nw::font::ResFont* font, bool isOwned); // 003FDE18
    nw::font::ResFont* find(const char* name); // 003FDEA8

    s32 mNum; // 0
    nw::ut::internal::LinkListNode mNode; // 4
};
