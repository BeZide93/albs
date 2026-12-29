#pragma once

#include "Library/LayoutLayout.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class LayoutTextSearcher;
namespace nw { namespace lyt { class AnimTransformBasic; } }
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class ControlCreator; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PartsBuildDataSet; } }
namespace nw { namespace lyt { class ResBlock; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// The game's nw::lyt::Layout, which makes the game's own pictures and text boxes.
// 0x34 bytes, as far as is known
class GameLayout : public nw::lyt::Layout
{
public:
    GameLayout() : nw::lyt::Layout() {}
    virtual void animate(); // 0050393C v24
    virtual nw::lyt::Pane* buildPane(s32 kind, nw::lyt::ResBlock* block, nw::lyt::ResBlock* overrideBlock, nw::lyt::BuildArgSet* args); // 005037FC v3C
    virtual GameLayout* buildPartsLayout(const char* name, nw::lyt::PartsBuildDataSet* partsData, nw::lyt::BuildArgSet* args); // 0050389C v40
    nw::ut::BinaryFileHeader* getLayoutResource(const char* name); // 00404500
    nw::lyt::Pane* findPartsPane(const char* name); // 0040449C
    nw::lyt::AnimTransformBasic* createAnimTransform(); // 00404550
    void build(void* resource, nw::lyt::ResourceAccessor* accessor, nw::lyt::ControlCreator* controlCreator, LayoutTextSearcher* textSearcher); // 004045A8

};
