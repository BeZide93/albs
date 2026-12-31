#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class TextBox; } }

// Shows the floor for two seconds when the player comes to another one. Basements are below 0; there is no floor 0.
// 0x90 bytes
class FloorNumber : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(FloorNumber, LayoutWindow);
    FloorNumber(); // 00474334
    virtual void update(); // 00474220 v0C
    virtual void startIn(); // 004740B4 v14
    virtual void updateWait(); // 0047409C v28
    virtual void onHidden(); // 0047431C v34
    void updateText(); // 00474138
    void reset(); // 0047412C

    LayoutAnim mWaitAnim; // 74
    nw::lyt::TextBox* mText; // 80
    s32 mShowFrames; // 84
    s32 mTimer; // 88
    s16 mFloor; // 8C
    u8 unk8E[0x2];
};
