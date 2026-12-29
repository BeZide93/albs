#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

class MapIcon;
class WarpBalloon;

// A warp point on the map after a new one was found; the new one has a balloon with its name.
// 0x4c bytes, as far as is known
class WarpIcon : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(WarpIcon, InOutWidget);
    virtual void startWait(); // 00451BC0 v24
    virtual void updateWait(); // 00451B84 v28
    virtual void startOut(); // 00451C20 v2C
    virtual void onHidden(); // 00451FA0 v34
    void setPoint(MapIcon* icon, WarpBalloon* balloon); // 00451C5C

    LayoutAnim mWaitAnim; // 38
    WarpBalloon* mBalloon; // 44
    s32 mWaitFrames; // 48
};
