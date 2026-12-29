#pragma once

#include "Library/LayoutPane.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Bounding; } }
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class ResPane; } }

// A pane that draws nothing: it only marks an area.
// 0xa4 bytes, as far as is known
class nw::lyt::Bounding : public nw::lyt::Pane
{
public:
    Bounding(nw::lyt::ResPane* block, nw::lyt::ResPane* overrideBlock, nw::lyt::BuildArgSet* args); // 00405F04
    virtual s32 getRuntimeTypeInfo(); // 0056956C v08
    virtual bool accept(nw::lyt::PaneVisitor* visitor); // 00405EEC v44

};
