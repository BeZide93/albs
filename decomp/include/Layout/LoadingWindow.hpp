#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Layout/LoadingPicture.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"

namespace nw { namespace lyt { class Pane; } }

// The picture on the loading screen: Hyrule's, Lorule's or both.
// 0x8c bytes
class LoadingWindow : public LayoutWindow
{
public:
    SEAD_RTTI_OVERRIDE(LoadingWindow, LayoutWindow);
    LoadingWindow(); // 0043BDF4
    virtual void startIn(); // 0043BC1C v14
    virtual void onHidden(); // 0043BDAC v34
    void setPicture(LoadingPicture picture); // 0043BD0C

    LayoutAnim mLoopAnim; // 74
    nw::lyt::Pane* mLightPane; // 80
    nw::lyt::Pane* mDarkPane; // 84
    nw::lyt::Pane* mBothPane; // 88
};
