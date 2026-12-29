#pragma once

#include "Layout/Material.hpp"
#include "Types.hpp"

class GameLayout;
struct S_00569578_44;
struct S_00569578_44_0;
struct S_00569578__0;
namespace nw { namespace lyt { class AnimPaneTree; } }
namespace nw { namespace lyt { class AnimTransformBasic; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class ResourceAccessor; } }

// 0xc bytes, as far as is known
struct S_00569578_44_0
{
    u8 unk0[0x8];
    s32 unk8; // 8
};

// 0x2c bytes, as far as is known
struct S_00569578__0
{
    u8 unk0[0x24];
    s32 unk24; // 24
    s32 unk28; // 28
};

// What an animation does with one pane, so that other panes can be moved the same way.
// 0x48 bytes, as far as is known
class nw::lyt::AnimPaneTree
{
public:
    void initialize(); // 00407788
    void set(nw::lyt::Pane* pane, nw::lyt::AnimResource* resource); // 00407538
    nw::lyt::AnimTransformBasic* bind(GameLayout* layout, nw::lyt::Pane* pane, nw::lyt::ResourceAccessor* accessor); // 00569578

    nw::lyt::AnimResource mResource; // 0
    void* mPaneContent; // 10
    void* mMaterialContents[9]; // 14
    u16 mLinkNum; // 38
    u8 mMaterialNum; // 3A
    u8 unk3B[0x1];
    s32 unk3C; // 3C
    s32 unk40; // 40
    nw::lyt::Pane* mPane; // 44
};

// 0x4 bytes, as far as is known
struct S_00569578_44
{
    S_00569578_44_0* unk0; // 0
};
