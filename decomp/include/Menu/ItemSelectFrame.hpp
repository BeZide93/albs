#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// The frame around the chosen item on the lower screen, with a balloon that names the buttons to put it on.
// 0x7c bytes, as far as is known
class ItemSelectFrame : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(ItemSelectFrame, InOutWidget);
    ItemSelectFrame(); // 00481A18
    virtual void startWait(); // 004819F8 v24

    LayoutAnim mBalloonAnim; // 38
    LayoutAnim mPatternAnim; // 44
    LayoutAnim mLoopAnim; // 50
    LayoutAnim mLoopButtonYAnim; // 5C
    LayoutAnim mDecideAnim; // 68
    nw::lyt::Pane* mAttentionPane; // 74
    u8 mPattern; // 78
    bool mShowsAttention; // 79
    u8 unk7A[0x2];
};
