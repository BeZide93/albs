#pragma once

#include "Math/Vector.hpp"
#include "Types.hpp"

struct S_C_006EE450_0;
struct S_C_006EE450_10_38;
struct S_C_006EE450_8;
namespace nw { namespace lyt { class BuildResSet; } }
namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class PartsBuildDataSet; } }

// 0x44 bytes, as far as is known
struct S_C_006EE450_0
{
    u8 unk0[0x3c];
    s32 unk3C; // 3C
    s32 unk40; // 40
};

// 0x4 bytes, as far as is known
struct S_C_006EE450_10_38
{
    u8 unk0[0x4];
};

// 0x4 bytes, as far as is known
struct S_C_006EE450_8
{
    S_C_006EE450_8* unk0; // 0
};

// What a parts pane changes in the layout that it shows.
// 0x1c bytes, as far as is known
class nw::lyt::PartsBuildDataSet
{
public:
    s32 mPropertyNum; // 0
    s32 mProperties; // 4
    nw::lyt::Pane* mPartsPane; // 8
    s32 mPartsBlock; // C
    nw::lyt::BuildResSet* mResSet; // 10
    sead::Vector2f mScale; // 14
};
