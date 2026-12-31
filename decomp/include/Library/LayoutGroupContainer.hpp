#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Raw.hpp"
#include "Types.hpp"

struct S_003FDF90_4;
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class GroupContainer; } }

// 0xc bytes, as far as is known
class nw::lyt::GroupContainer
{
public:
    void appendGroup(nw::lyt::Group* group); // 00112354
    nw::lyt::Group* findGroupByName(const char* name); // 003FDF90

    nw::ut::internal::LinkListImpl mGroups; // 0
};

// 0x14 bytes, as far as is known
struct S_003FDF90_4
{
    S_003FDF90_4* unk0; // 0
    u8 unk4[0x10];
};
