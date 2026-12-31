#pragma once

#include "Types.hpp"

struct S_003FF5D8_C_0;
struct S_003FF630_C_0;
struct S_003FF688_C_0;
namespace nngx { class Command; }
namespace nw { namespace lyt { class Bounding; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class DrawVisitor; } }
namespace nw { namespace lyt { class Drawer; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class Parts; } }
namespace nw { namespace lyt { class Picture; } }
namespace nw { namespace lyt { class TextBox; } }
namespace nw { namespace lyt { class Window; } }

// Draws each pane it is called for.
// 0x10 bytes, as far as is known
class nw::lyt::DrawVisitor
{
public:
    bool visitPane(nw::lyt::Pane* pane); // 003FF700
    bool visitBounding(nw::lyt::Bounding* bounding); // 003FF6E0
    bool visitPicture(nw::lyt::Picture* picture); // 003FF630
    bool visitTextBox(nw::lyt::TextBox* textBox); // 003FF688
    bool visitWindow(nw::lyt::Window* window); // 003FF5D8
    bool visitParts(nw::lyt::Parts* parts); // 003FF5B8

    void* mVTable; // 0
    nngx::Command* mCommand; // 4
    nw::lyt::DrawInfo* mDrawInfo; // 8
    nw::lyt::Drawer* mDrawer; // C
};

// 0x34 bytes, as far as is known
struct S_003FF5D8_C_0
{
    u8 unk0[0x30];
    s32 unk30; // 30
};

// 0x30 bytes, as far as is known
struct S_003FF630_C_0
{
    u8 unk0[0x2c];
    s32 unk2C; // 2C
};

// 0x2c bytes, as far as is known
struct S_003FF688_C_0
{
    u8 unk0[0x28];
    s32 unk28; // 28
};
