#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemGuideMode.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// The hand that shows in the first use of the item screen what to touch or drag.
// 0x9c bytes
class ItemGuide : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(ItemGuide, LayoutWindow);
    ItemGuide(); // 0044F7D0
    virtual void update(); // 0044F6AC v0C
    virtual void startWait(); // 0044F448 v24
    virtual void onHidden(); // 0044F7B0 v34
    void showMode(); // 0044F4B0
    void setMode(ItemGuideMode mode, sead::Vector2f* position); // 0044F498

    LayoutAnim mLoopAnim; // 74
    LayoutAnim mPrevInOutAnim; // 80
    sead::Vector2f mPosition; // 8C
    nw::lyt::Pane* mDragPane; // 94
    ItemGuideMode mMode; // 98
    ItemGuideMode mShownMode; // 99
    u8 unk9A; // 9A
    u8 unk9B[0x1];
};
