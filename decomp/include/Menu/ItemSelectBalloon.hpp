#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Math/Vector.hpp"
#include "Menu/ItemSelectText.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace nw { namespace lyt { class Pane; } }

// Balloon at the button that an item was just put on.
// 0xd4 bytes
class ItemSelectBalloon : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(ItemSelectBalloon, LayoutWindow);
    ItemSelectBalloon(); // 00472C94
    virtual void startIn(); // 00472B60 v14
    virtual void startInCancel(); // 00472BC0 v1C
    virtual void startOut(); // 00472B9C v2C
    virtual bool isOutDone(); // 00472B78 v30
    virtual void onHidden(); // 00472C6C v34
    bool isTouched(); // 00578DAC
    void setPlace(sead::Vector2f* position, bool isButtonY); // 00472BE4

    ItemSelectText mText; // 74
    LayoutAnim mDecideAnim; // B8
    LayoutAnim mButtonAnim; // C4
    nw::lyt::Pane* mDecidePane; // D0
};
