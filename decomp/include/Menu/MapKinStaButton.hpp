#pragma once

#include "Layout/ToggleButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

class AnimLayout;
namespace nw { namespace lyt { class Pane; } }

// The button that shows on the map how many Maiamais each area still has (KMap).
// 0x88 bytes
class MapKinStaButton : public ToggleButton
{
public:
    SEAD_RTTI_OVERRIDE(MapKinStaButton, ToggleButton);
    MapKinStaButton(AnimLayout* layout); // 0047EA88
    virtual void startWait(); // 0047E7C8 v24
    virtual void startOut(); // 0047E7E8 v2C
    virtual void showOff(); // 0047E82C v40
    virtual void playPushOff(); // 0047EA28 v44
    virtual void playReleaseOff(); // 0047E9C8 v48
    virtual void playTurnOn(); // 0047E9FC v4C
    virtual void showOn(); // 0047E808 v50
    virtual void playPushOn(); // 0047E994 v54
    virtual void playReleaseOn(); // 0047E960 v58
    virtual void playTurnOff(); // 0047EA5C v5C
    virtual bool isAnimPlaying(); // 0047E850 v64
    void setTouchable(bool isTouchable, bool isForced); // 0047E8C4

    LayoutAnim mTouchAnim; // 60
    LayoutAnim mOnAnim; // 6C
    LayoutAnim mOffAnim; // 78
    nw::lyt::Pane* mTouchPane; // 84
};
