#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Types.hpp"

struct S_00166C20_10;
namespace nw { namespace lyt { class Group; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResBlock; } }

// Panes that belong together, by a name.
// 0x34 bytes, as far as is known
class nw::lyt::Group
{
public:
    nw::lyt::Group* construct(nw::lyt::ResBlock* block, nw::lyt::Pane* rootPane); // 00400540

    s32 unk0; // 0
    nw::ut::internal::LinkListNode mLink; // 4
    nw::ut::internal::LinkListImpl mPanes; // C
    char mName[25]; // 18
    u8 unk31[0x3];
};

// 0xc bytes, as far as is known
struct S_00166C20_10
{
    S_00166C20_10* unk0; // 0
    u8 unk4[0x4];
    nw::lyt::Pane* unk8; // 8
};

void setWindowFocusEnabled(void* windowFocusMgr, bool isEnabled); // 00166C00
