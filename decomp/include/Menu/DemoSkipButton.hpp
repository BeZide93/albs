#pragma once

#include "Layout/LayoutWindow.hpp"
#include "Menu/LayoutAnim.hpp"
#include "System/RuntimeTypeInfo.hpp"
#include "System/StateMachine.hpp"
#include "Types.hpp"

namespace nw { namespace lyt { class Pane; } }

// The button on the lower screen that skips a cutscene; Start makes it come in.
// 0xb8 bytes
class DemoSkipButton : public LayoutWindow
{
public:
    enum State {
        cState_Wait = 0,
        cState_BtnIn = 1,
        cState_BtnWait = 2,
        cState_BtnOut = 3,
    };

    SEAD_RTTI_OVERRIDE(DemoSkipButton, LayoutWindow);
    DemoSkipButton(); // 00485A0C
    virtual void startWait(); // 004855EC v24
    virtual void updateWait(); // 00485574 v28
    virtual void onHidden(); // 00485888 v34
    void enterWait(); // 004857A8
    void executeWait(); // 004858B8
    void enterBtnIn(); // 004857CC
    void executeBtnIn(); // 0048554C
    void enterBtnWait(); // 0048586C
    void executeBtnWait(); // 00485648
    void enterBtnOut(); // 004857EC
    void executeBtnOut(); // 00485628
    void updateVisibility(); // 00485748

    LayoutAnim mInOutAnim; // 74
    LayoutAnim mTouchAnim; // 80
    StateMachine<DemoSkipButton> mStateMachine; // 8C
    nw::lyt::Pane* mButtonPane; // B0
    bool mIsTouched; // B4
    u8 unkB5[0x3];
};
