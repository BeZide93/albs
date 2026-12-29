#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// A mark that keeps its place on the map of the lower screen while the map moves and grows.
// 0x94 bytes, as far as is known
class MapMarker : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(MapMarker, LayoutWindow);
    MapMarker(); // 004747B8
    virtual void updateLayout(); // 00474510 v08
    virtual void startIn(); // 004745A8 v14
    virtual void startOut(); // 004745C8 v2C
    virtual void onHidden(); // 004747B4 v34
    virtual void updatePosition(); // 004745E0 v4C
    void show(sead::Vector2f* position, s32 index, bool isAnimated); // 00474728
    void hide(bool isAnimated); // 00474780

    LayoutAnim mWaitAnim; // 74
    sead::Vector2f mPosition; // 80
    s32 mIndex; // 88
    bool mIsShown; // 8C
    u8 unk8D[0x3];
    nw::lyt::Pane* mAreaMapPane; // 90
};
