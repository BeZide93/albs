#pragma once

#include "Library/LinkListConstructors.hpp"
#include "Math/Vector.hpp"
#include "Raw.hpp"
#include "Types.hpp"

class GameLayout;
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class DrawInfo; } }
namespace nw { namespace lyt { class GroupContainer; } }
namespace nw { namespace lyt { class Layout; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PartsBuildDataSet; } }
namespace nw { namespace lyt { class ResBlock; } }
namespace nw { namespace lyt { class ResourceAccessor; } }
namespace nw { namespace ut { class BinaryFileHeader; } }

// A tree of panes with the groups and animations that belong to it.
// 0x34 bytes
class nw::lyt::Layout
{
public:
    Layout(); // 00404C78
    virtual s32 getRuntimeTypeInfo(); // 005691C8 v00
    virtual s32 vf04() { return 0; } // never called: not in the game, v04
    virtual s32 vf08() { return 0; } // never called: not in the game, v08
    virtual s32 vf0C() { return 0; } // never called: not in the game, v0C
    virtual s32 vf10() { return 0; } // never called: not in the game, v10
    virtual s32 vf14() { return 0; } // never called: not in the game, v14
    virtual s32 vf18() { return 0; } // never called: not in the game, v18
    virtual s32 vf1C() { return 0; } // never called: not in the game, v1C
    virtual s32 vf20() { return 0; } // never called: not in the game, v20
    virtual void animate(); // 00404600 v24
    virtual s32 vf28() { return 0; } // never called: not in the game, v28
    virtual s32 vf2C() { return 0; } // never called: not in the game, v2C
    virtual void calculate(nw::lyt::DrawInfo* drawInfo, bool isForced); // 0040430C v30
    virtual s32 vf34() { return 0; } // never called: not in the game, v34
    virtual bool buildImpl(nw::ut::BinaryFileHeader* resource, nw::lyt::ResourceAccessor* resourceAccessor, nw::lyt::BuildArgSet* args, nw::lyt::PartsBuildDataSet* partsData); // 00404664 v38
    virtual nw::lyt::Pane* buildPane(s32 kind, nw::lyt::ResBlock* block, nw::lyt::ResBlock* overrideBlock, nw::lyt::BuildArgSet* args); // 0040415C v3C
    virtual GameLayout* buildPartsLayout(const char* name, nw::lyt::PartsBuildDataSet* partsData, nw::lyt::BuildArgSet* args); // 00404360 v40

    nw::ut::internal::LinkListImpl mAnimTransforms; // 4
    nw::lyt::Pane* mRootPane; // 10
    nw::lyt::GroupContainer* mGroupContainer; // 14
    sead::Vector2f mSize; // 18
    const char* mName; // 20
    nw::lyt::ResourceAccessor* mResourceAccessor; // 24
    nw::ut::internal::LinkListImpl mPartsLayouts; // 28
};
