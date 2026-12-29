#pragma once

#include "Math/Vector.hpp"
#include "System/Container.hpp"
#include "Types.hpp"

class PaneBatch;
class PartsPane;
struct S_0023256C_C;
struct S_002325F8_0;
struct S_002325F8_10;
struct S_002325F8_C;
struct S_002325F8_C_0;
namespace nw { namespace lyt { class Pane; } }

// 0x4 bytes, as far as is known
struct S_0023256C_C
{
    PartsPane* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002325F8_C
{
    S_002325F8_C_0* unk0; // 0
};

// 0x4 bytes, as far as is known
struct S_002325F8_10
{
    u8 unk0[0x4];
};

// 0x78 bytes, as far as is known
struct S_002325F8_C_0
{
    u8 unk0[0x54];
    s32 unk54; // 54
    u8 unk58[0xc];
    s32 unk64; // 64
    u8 unk68[0xc];
    s32 unk74; // 74
};

// Draws parts panes that look the same in one go: the leader's contents once for each member, shifted to where the member is.
// 0xb8 bytes, as far as is known
class PaneBatch
{
public:
    PaneBatch(s32 num); // 00232818
    void addMember(nw::lyt::Pane* pane); // 002326C0
    void setLeader(nw::lyt::Pane* pane); // 002327BC
    void clear(); // 00232750
    void updateOffsets(); // 002325F8
    bool shiftToMember(sead::Matrix34f* matrix, s32 member, s32 paneIndex); // 0023256C

    PartsPane* mLeader; // 0
    sead::PtrArray<nw::lyt::Pane> mMembers; // 4
    s32 mOffsetNum; // 10
    s32 mOffsetNumMax; // 14
    sead::Vector3f* mOffsets; // 18
    u8 unk1C[0x9c];
};

// 0x48 bytes, as far as is known
struct S_002325F8_0
{
    u8 unk0[0x10];
    s32 unk10; // 10
    s32 unk14; // 14
    u8 unk18[0x2c];
    u8 unk44; // 44
    u8 unk45[0x3];
};
