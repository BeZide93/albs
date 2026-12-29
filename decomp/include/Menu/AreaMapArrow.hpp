#pragma once

#include "Layout/LayoutWindow.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// Arrow at the edge of the map on the lower screen: 0 top, 1 bottom, 2 left, 3 right.
// 0x74 bytes
class AreaMapArrow : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(AreaMapArrow, LayoutWindow);
    AreaMapArrow(s32 direction); // 0048155C
    void setPosition(nw::lyt::Pane* pane); // 00481500

};
