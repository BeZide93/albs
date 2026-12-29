#pragma once

#include "Library/LayoutPane.hpp"
#include "Library/Util/LinkListNode.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class GameLayout;
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class Material; } }
namespace nw { namespace lyt { class PaneVisitor; } }
namespace nw { namespace lyt { class Parts; } }
namespace nw { namespace lyt { class ResPane; } }

// A pane that holds another layout, a part shared by several layouts.
// 0xb0 bytes, as far as is known
class nw::lyt::Parts : public nw::lyt::Pane
{
public:
    Parts(nw::lyt::ResPane* block, nw::lyt::ResPane* overrideBlock, nw::lyt::BuildArgSet* args); // 0040071C
    virtual s32 getRuntimeTypeInfo(); // 00568BCC v08
    virtual bool accept(nw::lyt::PaneVisitor* visitor); // 00400634 v44
    virtual nw::lyt::Pane* findPaneByNameRecursive(const char* name); // 0040064C v4C
    virtual nw::lyt::Material* findMaterialByNameRecursive(const char* name); // 00400690 v50

    nw::ut::internal::LinkListNode mPartsLink; // A4
    GameLayout* mLayout; // AC
};
