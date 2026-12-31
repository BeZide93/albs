#pragma once

#include "Library/LayoutParts.hpp"
#include "Types.hpp"

class PaneBatch;
namespace nw { namespace lyt { class BuildArgSet; } }
namespace nw { namespace lyt { class MatrixContext; } }
namespace nw { namespace lyt { class ResPicture; } }

// A pane that holds another layout. In a batch, it only calculates what the others can't take from the leader.
// 0xc4 bytes
class PartsPane : public nw::lyt::Parts
{
public:
    PartsPane(nw::lyt::ResPicture* resource, s32 a2, nw::lyt::BuildArgSet* args); // 0026E7D4
    virtual s32 getRuntimeTypeInfo(); // 0053AB58 v08
    virtual void calculateMatrix(nw::lyt::MatrixContext* context, bool isParentDirty); // 0026E1B0 v40
    void createVisibleBuffer(); // 0026E6DC

    PaneBatch* mBatch; // B0
    s32 mVisibleNum; // B4
    s32 mVisibleNumMax; // B8
    bool* mVisibles; // BC
    bool mIsBatchMember; // C0
    bool mIsBatchLeader; // C1
    u8 unkC2[0x2];
};
