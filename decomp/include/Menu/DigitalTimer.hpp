#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

class MessageWriter;
namespace nw { namespace lyt { class Pane; } }

// The time shown during a minigame, either gone by or left.
// 0x98 bytes
class DigitalTimer : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(DigitalTimer, LayoutWindow);
    DigitalTimer(); // 00481858
    virtual void updateWait(); // 004815F4 v28
    virtual void leave(); // 004B9980 v44
    void updateText(); // 004816B4
    void open(bool countsUp); // 00481810

    LayoutAnim mCountAnim; // 74
    nw::lyt::Pane* mTimerPane; // 80
    MessageWriter* mWriter; // 84
    s32 mGetTime[2]; // 88
    s32 mFrames; // 90
    s32 mOutTimer; // 94
};

extern sead::SafeString sDigitalTimerLayoutName;
