#pragma once

#include "Layout/ToggleButton.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

class AnimLayout;
namespace nw { namespace lyt { class Pane; } }

// The button with the magnifying glass on the map of the lower screen.
// 0xa0 bytes
class MapScopeButton : public ToggleButton
{
public:
    SEAD_RTTI_OVERRIDE(MapScopeButton, ToggleButton);
    MapScopeButton(AnimLayout* a1); // 004729B8
    virtual void startWait(); // 0023243C v24
    virtual void updateWait(); // 002BF830 v28
    virtual void startOut(); // 002BF908 v2C
    virtual void showOff(); // 00472710 v40
    virtual void playPushOff(); // 00472938 v44
    virtual void playReleaseOff(); // 004728B8 v48
    virtual void playTurnOn(); // 004728FC v4C
    virtual void showOn(); // 004726DC v50
    virtual void playPushOn(); // 00472874 v54
    virtual void playReleaseOn(); // 00472830 v58
    virtual void playTurnOff(); // 0047297C v5C
    virtual bool isAnimPlaying(); // 00472744 v64
    void setTouchable(bool isTouchable); // 004727B8

    LayoutAnim mTouchAnim; // 60
    LayoutAnim mTouchExtendAnim; // 6C
    LayoutAnim mTouchShrinkAnim; // 78
    LayoutAnim mExtendAnim; // 84
    LayoutAnim mShrinkAnim; // 90
    nw::lyt::Pane* mTouchPane; // 9C
};
