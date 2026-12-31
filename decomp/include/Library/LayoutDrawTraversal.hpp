#pragma once

#include "Library/LayoutDrawVisitor.hpp"

namespace nw { namespace lyt { class DrawTraversal; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PaneVisitor; } }

// Goes through the visible panes below a pane with a visitor that draws them.
// 0x14 bytes, as far as is known
class nw::lyt::DrawTraversal
{
public:
    void visitPanes(nw::lyt::Pane* root); // 0067F490

    nw::lyt::PaneVisitor* mVisitor; // 0
    nw::lyt::DrawVisitor mDrawVisitor; // 4
};
