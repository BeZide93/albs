#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace nw { namespace lyt { class Pane; } }

// The frame around the button or panel that is chosen while one uses the pad.
// 0x80 bytes
class SelectFrame : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(SelectFrame, LayoutWindow);
    SelectFrame(); // 0045020C
    virtual void startWait(); // 00450158 v24
    void setPane(nw::lyt::Pane* pane); // 00450180

    LayoutAnim mWaitAnim; // 74
};
