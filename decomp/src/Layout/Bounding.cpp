#include "Layout/Bounding.hpp"
#include "Layout/MatrixContext.hpp"
#include "Library/Layout/ResPane.hpp"
#include "Library/LayoutPane.hpp"
#include "Library/PaneVisitor.hpp"

bool nw::lyt::Bounding::accept(nw::lyt::PaneVisitor* visitor)
{
    return visitor->visitBounding(this);
}

nw::lyt::Bounding::Bounding(nw::lyt::ResPane* block, nw::lyt::ResPane* overrideBlock, nw::lyt::BuildArgSet* args)
    : nw::lyt::Pane(block, args)
{

}
