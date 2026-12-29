#pragma once

#include "Hud/KeyIconKind.hpp"
#include "Layout/LayoutWidget.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// 0x44 bytes, as far as is known
class KeyIcon : public LayoutWidget
{
public:
    SEAD_RTTI_OVERRIDE(KeyIcon, LayoutWidget);
    virtual void updateWait(); // 002D12B0 v28

    nw::lyt::Pane* mPane; // 20
    nw::lyt::Pane* mParentPane; // 24
    LayoutAnim mInOutAnim; // 28
    LayoutAnim mSwitchAnim; // 34
    KeyIconKind mKind; // 40
    u8 unk41[0x3];
};
