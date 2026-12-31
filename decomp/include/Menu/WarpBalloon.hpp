#pragma once

#include "Layout/InOutWidgetTypes.hpp"
#include "Math/Vector.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/SafeString.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }
namespace nw { namespace lyt { class TextBox; } }

// The balloon with the name of a warp point.
// 0x6c bytes
class WarpBalloon : public InOutWidget
{
public:
    SEAD_RTTI_OVERRIDE(WarpBalloon, InOutWidget);
    WarpBalloon(); // 0047D690
    virtual void startIn(); // 0047D460 v14
    virtual void startWait(); // 0047D440 v24
    void setPoint(const sead::SafeString& file, const sead::SafeString& label, f32 x, f32 y); // 0047D480

    LayoutAnim mPositionAnim; // 38
    LayoutAnim mWaitAnim; // 44
    LayoutAnim mDecideAnim; // 50
    sead::Vector2f mPosition; // 5C
    nw::lyt::TextBox* mText; // 64
    nw::lyt::Pane* mWindowPane; // 68
};
