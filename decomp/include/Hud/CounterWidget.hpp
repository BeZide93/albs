#pragma once

#include "Layout/CounterWidgetType.hpp"
#include "Types.hpp"

class AnimLayout;
class CounterWidget;
class LayoutWindow;
struct S_C_006E3210_38;
namespace nw { namespace lyt { class Pane; } }

// 0x45 bytes, as far as is known
struct S_C_006E3210_38
{
    u8 unk0[0x44];
    u8 unk44; // 44
};

// A counter that comes in when its number changes and goes out again after a while.
// 0x3c bytes, as far as is known
class CounterWidget : public CounterWidgetType
{
public:
    CounterWidget() : CounterWidgetType(), mPane(NULL) {}
    virtual void startIn(); // 0034B724 v14
    virtual void onHidden(); // 0034B8F4 v34
    virtual void initialize(AnimLayout* layout, LayoutWindow* window) = 0; // v3C
    virtual void reset(); // 0034B798 v40
    virtual s32 isChanged() = 0; // v44
    virtual void forgetNumber(); // 0034B79C v48
    virtual void setShown(s32 isShown); // 0034B74C v4C

    nw::lyt::Pane* mPane; // 38
};
